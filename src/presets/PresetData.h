#pragma once

#include "../Parameters.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <vector>
#include <string>

namespace BassX2
{
    struct PresetValues
    {
        // Performance
        int   playMode    = 1;     // 0=MONO, 1=LEGATO, 2=POLY
        float glideMs     = 22.0f;
        int   pitchBend   = 0;     // 0=2st, 1=5st, 2=7st, 3=12st
        bool  subMono     = true;
        bool  softLimit   = true;

        // Oscillators & Sub
        int   osc1Wave    = 4;     // 0=Sine, 1=Tri, 2=Saw, 3=Square, 4=WarmMix, 5=FM Wood
        int   osc1Oct     = 0;
        int   osc1Semi    = 0;
        float osc1Shape   = 0.35f;
        float osc1Level   = 0.85f;
        float analogDrift = 0.18f;

        int   osc2Wave    = 1;     // 0=Sine, 1=Tri, 2=Saw, 3=Square, 4=WarmMix, 5=Organ
        int   osc2Oct     = 0;
        float osc2Detune  = 5.0f;
        float osc2Level   = 0.30f;
        bool  osc2Sync    = true;
        float thumpAmt    = 0.25f;

        float subLevel    = 0.72f;
        int   subOct      = 0;     // 0=-1 Oct, 1=-2 Oct, 2=0 Oct
        int   subShape    = 0;     // 0=Pure Sine, 1=Warm Tri, 2=Fat Sub
        float punchAmt    = 8.0f;
        float punchDecay  = 32.0f;

        // Analog Ladder Filter & Warmth EQ
        int   fltType     = 0;     // 0=24dB Ladder, 1=18dB Acid, 2=12dB Warm
        bool  fltBassComp = true;
        float fltCutoff   = 560.0f;
        float fltReso     = 0.16f;
        float fltDrive    = 0.30f;
        float silkTone    = 0.44f; // Anti-harshness HF warmth (keep <= 0.65 for thick Boom Bap!)
        float fltEnvAmt   = 0.42f;
        float fltKeytrack = 0.35f;
        float fltVel      = 0.38f;
        float lowBoost    = 0.38f;
        float midPunch    = 0.25f;

        // Envelopes & Mod LFO
        float ampAttack   = 2.2f;
        float ampDecay    = 480.0f;
        float ampSustain  = 0.78f;
        float ampRelease  = 115.0f;
        float ampVel      = 0.42f;

        float fltAttack   = 2.2f;
        float fltDecay    = 240.0f;
        float fltSustain  = 0.22f;
        float fltRelease  = 150.0f;
        bool  envRetrig   = false;

        int   lfoWave     = 0;
        int   lfoDest     = 0;
        float lfoRate     = 1.2f;
        float lfoDepth    = 0.0f;
        bool  lfoSync     = false;

        // Saturation
        bool  satOn       = true;
        int   satMode     = 0;     // 0=Tape, 1=Tube, 2=MPC Console
        float satDrive    = 0.36f;
        float satTone     = 0.50f;
        float satMix      = 0.58f;

        // Distortion
        bool  distOn      = false;
        int   distMode    = 0;     // 0=Overdrive, 1=Warm Fuzz, 2=Lo-Fi 12B, 3=Fat Clip
        float distDrive   = 0.38f;
        float distTone    = 0.40f;
        float distMix     = 0.45f;

        // Chorus
        bool  chorusOn     = false;
        float chorusRate   = 0.65f;
        float chorusDepth  = 0.45f;
        float chorusWarmth = 0.62f;
        float chorusMix    = 0.38f;

        // Phaser
        bool  phaserOn       = false;
        int   phaserStages   = 0;  // 0=4-Stage, 1=6-Stage
        float phaserRate     = 0.45f;
        float phaserDepth    = 0.55f;
        float phaserFeedback = 0.40f;
        float phaserCenter   = 620.0f;
        float phaserMix      = 0.42f;

        // Master Output
        float rumbleHpf   = 26.0f;
        float outputGain  = 0.0f;
    };

    struct FactoryPreset
    {
        juce::String name;
        juce::String category;
        juce::String description;
        PresetValues values;
    };

    const std::vector<FactoryPreset>& getFactoryPresets();
    void applyPresetToAPVTS(juce::AudioProcessorValueTreeState& apvts, const PresetValues& v);
}
