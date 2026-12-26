#pragma once

#include "BassVoice.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <vector>

namespace BassX2::DSP
{
    class BassSynth
    {
    public:
        static constexpr int kMaxVoices = 6;

        BassSynth()
        {
            for (int i = 0; i < kMaxVoices; ++i)
                voices[static_cast<size_t>(i)].setVoiceSeed(0xA341316Cu + static_cast<uint32_t>(i) * 0x9E3779B9u);
            noteStack.reserve(32);
        }

        void prepare(double sr) noexcept
        {
            sampleRate = static_cast<float>(std::max(8000.0, sr));
            for (auto& v : voices)
            {
                v.setSampleRate(sampleRate);
                v.reset();
            }
            lfoPhase = 0.0f;
            shValue = 0.0f;
            noteStack.clear();
            sustainPedal = false;
            pitchWheelNorm = 0.0f;
            modWheel = 0.0f;
        }

        void allNotesOff() noexcept
        {
            noteStack.clear();
            sustainPedal = false;
            for (auto& v : voices)
                v.stopNote();
        }

        void handleMidiMessage(const juce::MidiMessage& msg, int playMode, int pitchBendChoice, const VoiceParams& vp) noexcept
        {
            if (msg.isNoteOn())
            {
                handleNoteOn(msg.getNoteNumber(), msg.getFloatVelocity(), playMode, vp);
            }
            else if (msg.isNoteOff())
            {
                handleNoteOff(msg.getNoteNumber(), playMode, vp);
            }
            else if (msg.isPitchWheel())
            {
                // 0..16383, center 8192 -> -1.0 .. +1.0
                pitchWheelNorm = (static_cast<float>(msg.getPitchWheelValue()) - 8192.0f) / 8192.0f;
                updatePitchBendRange(pitchBendChoice);
            }
            else if (msg.isController())
            {
                const int cc = msg.getControllerNumber();
                const float val = static_cast<float>(msg.getControllerValue()) / 127.0f;
                if (cc == 1) // Mod wheel
                {
                    modWheel = val;
                }
                else if (cc == 64) // Sustain pedal
                {
                    const bool down = val >= 0.5f;
                    if (!down && sustainPedal)
                    {
                        sustainPedal = false;
                        releaseUnheldNotes(playMode);
                    }
                    else
                    {
                        sustainPedal = down;
                    }
                }
                else if (cc == 120 || cc == 123) // All sound / notes off
                {
                    allNotesOff();
                }
            }
        }

        float renderSample(VoiceParams vp, int playMode, int pitchBendChoice, bool lfoSync, double hostBpm) noexcept
        {
            updatePitchBendRange(pitchBendChoice);
            vp.pitchBendSt = pitchWheelNorm * pitchBendSemitones;

            // Mod wheel subtly boosts LFO depth when playing expressively on a MIDI keyboard
            vp.lfoDepth = std::clamp(vp.lfoDepth + modWheel * 0.35f, 0.0f, 1.0f);

            // Step global modulation LFO
            float lfoHz = vp.lfoRateHz;
            if (lfoSync)
            {
                const float bpm = static_cast<float>(std::clamp(hostBpm > 20.0 ? hostBpm : 90.0, 40.0, 240.0));
                // Map lfoRateHz [0.08..16] into musical Boom Bap rhythmic divisions (1/1 to 1/16)
                static constexpr float kDivs[] = { 0.25f, 0.5f, 0.75f, 1.0f, 1.5f, 2.0f, 3.0f, 4.0f };
                const float norm = std::clamp((std::log2(std::max(0.08f, vp.lfoRateHz) / 0.08f)) / 7.64f, 0.0f, 1.0f);
                const int idx = std::clamp(static_cast<int>(norm * 7.99f), 0, 7);
                lfoHz = (bpm / 60.0f) * kDivs[idx];
            }

            const float lfoVal = stepLfo(vp.lfoWave, lfoHz);

            float sum = 0.0f;
            if (playMode != 2) // MONO or LEGATO uses voice 0 primarily (fade out any poly leftovers cleanly)
            {
                for (int i = 0; i < kMaxVoices; ++i)
                {
                    if (voices[static_cast<size_t>(i)].isActive())
                        sum += voices[static_cast<size_t>(i)].renderSample(vp, lfoVal);
                }
            }
            else // POLY
            {
                for (auto& v : voices)
                {
                    if (v.isActive())
                        sum += v.renderSample(vp, lfoVal) * 0.72f;
                }
            }

            return sum;
        }

    private:
        struct HeldNote { int note; float velocity; };

        void updatePitchBendRange(int choice) noexcept
        {
            switch (choice)
            {
                case 0:  pitchBendSemitones = 2.0f;  break;
                case 1:  pitchBendSemitones = 5.0f;  break;
                case 2:  pitchBendSemitones = 7.0f;  break;
                default: pitchBendSemitones = 12.0f; break;
            }
        }

        void handleNoteOn(int note, float velocity, int playMode, const VoiceParams& vp) noexcept
        {
            if (playMode != 2) // MONO (0) or LEGATO (1)
            {
                const bool hadHeld = !noteStack.empty();
                // Push / move to top of last-note-priority stack
                noteStack.erase(std::remove_if(noteStack.begin(), noteStack.end(),
                                               [note](const HeldNote& h) { return h.note == note; }),
                                noteStack.end());
                noteStack.push_back({ note, velocity });

                // Stop any extra poly voices if user just switched from POLY to MONO
                for (int i = 1; i < kMaxVoices; ++i)
                    voices[static_cast<size_t>(i)].stopNote();

                const bool isLegato = (playMode == 1) && hadHeld;
                voices[0].startNote(note, velocity, vp, isLegato);
            }
            else // POLY (2)
            {
                // Reuse same note or free voice or oldest voice
                int pick = -1;
                for (int i = 0; i < kMaxVoices; ++i)
                {
                    if (voices[static_cast<size_t>(i)].isActive() && voices[static_cast<size_t>(i)].getMidiNote() == note)
                    {
                        pick = i;
                        break;
                    }
                }
                if (pick < 0)
                {
                    for (int i = 0; i < kMaxVoices; ++i)
                    {
                        if (!voices[static_cast<size_t>(i)].isActive())
                        {
                            pick = i;
                            break;
                        }
                    }
                }
                if (pick < 0)
                {
                    uint64_t oldestAge = 0;
                    pick = 0;
                    for (int i = 0; i < kMaxVoices; ++i)
                    {
                        if (voices[static_cast<size_t>(i)].getAge() > oldestAge)
                        {
                            oldestAge = voices[static_cast<size_t>(i)].getAge();
                            pick = i;
                        }
                    }
                }
                voices[static_cast<size_t>(pick)].startNote(note, velocity, vp, false);
            }
        }

        void handleNoteOff(int note, int playMode, const VoiceParams& vp) noexcept
        {
            if (playMode != 2) // MONO or LEGATO
            {
                noteStack.erase(std::remove_if(noteStack.begin(), noteStack.end(),
                                               [note](const HeldNote& h) { return h.note == note; }),
                                noteStack.end());
                if (!noteStack.empty())
                {
                    // Return smoothly to previously held bass note!
                    const auto prev = noteStack.back();
                    voices[0].startNote(prev.note, prev.velocity, vp, playMode == 1);
                }
                else if (!sustainPedal)
                {
                    voices[0].stopNote();
                }
            }
            else
            {
                if (!sustainPedal)
                {
                    for (auto& v : voices)
                    {
                        if (v.isHeld() && v.getMidiNote() == note)
                            v.stopNote();
                    }
                }
            }
        }

        void releaseUnheldNotes(int playMode) noexcept
        {
            if (playMode != 2)
            {
                if (noteStack.empty())
                    voices[0].stopNote();
            }
            else
            {
                for (auto& v : voices)
                    v.stopNote();
            }
        }

        float stepLfo(int wave, float hz) noexcept
        {
            const float prevPhase = lfoPhase;
            lfoPhase += std::clamp(hz, 0.05f, 25.0f) / sampleRate;
            if (lfoPhase >= 1.0f)
            {
                lfoPhase -= 1.0f;
                // Update Sample & Hold value on wrap
                lfoRng ^= lfoRng << 13;
                lfoRng ^= lfoRng >> 17;
                lfoRng ^= lfoRng << 5;
                shValue = static_cast<float>(static_cast<int32_t>(lfoRng)) * 4.65661287e-10f;
            }
            (void)prevPhase;

            switch (wave)
            {
                case 0: return std::sin(kTwoPi * lfoPhase);
                case 1: return 1.0f - 4.0f * std::abs(lfoPhase - 0.5f);
                case 2: return 2.0f * lfoPhase - 1.0f;
                default: return shValue;
            }
        }

        std::array<BassVoice, kMaxVoices> voices;
        std::vector<HeldNote> noteStack;

        float sampleRate = 44100.0f;
        float pitchWheelNorm = 0.0f;
        float pitchBendSemitones = 2.0f;
        float modWheel = 0.0f;
        bool  sustainPedal = false;

        float lfoPhase = 0.0f;
        float shValue = 0.0f;
        uint32_t lfoRng = 0x517CC1B7u;
    };
}
