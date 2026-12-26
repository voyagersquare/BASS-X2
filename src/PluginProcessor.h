#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "Parameters.h"
#include "dsp/BassSynth.h"
#include "dsp/FxRack.h"
#include "presets/PresetData.h"
#include <array>
#include <atomic>

namespace BassX2
{
    class BassX2AudioProcessor final : public juce::AudioProcessor
    {
    public:
        static constexpr int kScopeSize = 512;

        BassX2AudioProcessor();
        ~BassX2AudioProcessor() override = default;

        void prepareToPlay(double sampleRate, int samplesPerBlock) override;
        void releaseResources() override;

        bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
        using juce::AudioProcessor::processBlock;
        void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

        juce::AudioProcessorEditor* createEditor() override;
        bool hasEditor() const override { return true; }

        const juce::String getName() const override { return "BASS-X2"; }
        bool acceptsMidi() const override  { return true; }
        bool producesMidi() const override { return false; }
        bool isMidiEffect() const override { return false; }
        double getTailLengthSeconds() const override { return 0.5; }

        int getNumPrograms() override;
        int getCurrentProgram() override;
        void setCurrentProgram(int index) override;
        const juce::String getProgramName(int index) override;
        void changeProgramName(int index, const juce::String& newName) override;

        void getStateInformation(juce::MemoryBlock& destData) override;
        void setStateInformation(const void* data, int sizeInBytes) override;

        juce::AudioProcessorValueTreeState& getAPVTS() noexcept { return apvts; }
        juce::MidiKeyboardState& getKeyboardState() noexcept { return keyboardState; }

        void loadFactoryPreset(int index);
        int  getCurrentPresetIndex() const noexcept { return currentPresetIndex.load(std::memory_order_relaxed); }

        // Real-time UI telemetry (lock-free)
        float getMeterLevelL() const noexcept { return meterL.load(std::memory_order_relaxed); }
        float getMeterLevelR() const noexcept { return meterR.load(std::memory_order_relaxed); }
        float getLimiterLed()  const noexcept { return limiterLed.load(std::memory_order_relaxed); }

        void copyScopeData(std::array<float, kScopeSize>& dest) const noexcept;

    private:
        struct RawParams
        {
            std::atomic<float>* playMode = nullptr;
            std::atomic<float>* glideMs = nullptr;
            std::atomic<float>* pitchBend = nullptr;
            std::atomic<float>* subMono = nullptr;
            std::atomic<float>* softLimit = nullptr;

            std::atomic<float>* osc1Wave = nullptr;
            std::atomic<float>* osc1Oct = nullptr;
            std::atomic<float>* osc1Semi = nullptr;
            std::atomic<float>* osc1Shape = nullptr;
            std::atomic<float>* osc1Level = nullptr;
            std::atomic<float>* analogDrift = nullptr;

            std::atomic<float>* osc2Wave = nullptr;
            std::atomic<float>* osc2Oct = nullptr;
            std::atomic<float>* osc2Detune = nullptr;
            std::atomic<float>* osc2Level = nullptr;
            std::atomic<float>* osc2Sync = nullptr;
            std::atomic<float>* thumpAmt = nullptr;

            std::atomic<float>* subLevel = nullptr;
            std::atomic<float>* subOct = nullptr;
            std::atomic<float>* subShape = nullptr;
            std::atomic<float>* punchAmt = nullptr;
            std::atomic<float>* punchDecay = nullptr;

            std::atomic<float>* fltType = nullptr;
            std::atomic<float>* fltBassComp = nullptr;
            std::atomic<float>* fltCutoff = nullptr;
            std::atomic<float>* fltReso = nullptr;
            std::atomic<float>* fltDrive = nullptr;
            std::atomic<float>* silkTone = nullptr;
            std::atomic<float>* fltEnvAmt = nullptr;
            std::atomic<float>* fltKeytrack = nullptr;
            std::atomic<float>* fltVel = nullptr;
            std::atomic<float>* lowBoost = nullptr;
            std::atomic<float>* midPunch = nullptr;

            std::atomic<float>* ampAttack = nullptr;
            std::atomic<float>* ampDecay = nullptr;
            std::atomic<float>* ampSustain = nullptr;
            std::atomic<float>* ampRelease = nullptr;
            std::atomic<float>* ampVel = nullptr;

            std::atomic<float>* fltAttack = nullptr;
            std::atomic<float>* fltDecay = nullptr;
            std::atomic<float>* fltSustain = nullptr;
            std::atomic<float>* fltRelease = nullptr;
            std::atomic<float>* envRetrig = nullptr;

            std::atomic<float>* lfoWave = nullptr;
            std::atomic<float>* lfoDest = nullptr;
            std::atomic<float>* lfoRate = nullptr;
            std::atomic<float>* lfoDepth = nullptr;
            std::atomic<float>* lfoSync = nullptr;

            std::atomic<float>* satOn = nullptr;
            std::atomic<float>* satMode = nullptr;
            std::atomic<float>* satDrive = nullptr;
            std::atomic<float>* satTone = nullptr;
            std::atomic<float>* satMix = nullptr;

            std::atomic<float>* distOn = nullptr;
            std::atomic<float>* distMode = nullptr;
            std::atomic<float>* distDrive = nullptr;
            std::atomic<float>* distTone = nullptr;
            std::atomic<float>* distMix = nullptr;

            std::atomic<float>* chorusOn = nullptr;
            std::atomic<float>* chorusRate = nullptr;
            std::atomic<float>* chorusDepth = nullptr;
            std::atomic<float>* chorusWarmth = nullptr;
            std::atomic<float>* chorusMix = nullptr;

            std::atomic<float>* phaserOn = nullptr;
            std::atomic<float>* phaserStages = nullptr;
            std::atomic<float>* phaserRate = nullptr;
            std::atomic<float>* phaserDepth = nullptr;
            std::atomic<float>* phaserFeedback = nullptr;
            std::atomic<float>* phaserCenter = nullptr;
            std::atomic<float>* phaserMix = nullptr;

            std::atomic<float>* rumbleHpf = nullptr;
            std::atomic<float>* outputGain = nullptr;
        };

        void bindRawParams();
        DSP::VoiceParams readVoiceParams() const noexcept;
        DSP::FxParams    readFxParams() const noexcept;

        juce::AudioProcessorValueTreeState apvts;
        RawParams raw;

        DSP::BassSynth synth;
        DSP::FxRack    fxRack;
        juce::MidiKeyboardState keyboardState;

        std::atomic<int> currentPresetIndex { 0 };
        std::atomic<float> meterL { 0.0f };
        std::atomic<float> meterR { 0.0f };
        std::atomic<float> limiterLed { 0.0f };

        std::array<std::atomic<float>, kScopeSize> scopeRing {};
        std::atomic<int> scopeWritePos { 0 };
        int scopeDecimator = 0;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BassX2AudioProcessor)
    };
}
