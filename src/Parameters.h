#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

namespace BassX2::ParamID
{
    // Performance / Header
    inline constexpr const char* playMode    = "play_mode";
    inline constexpr const char* glideMs     = "glide_ms";
    inline constexpr const char* pitchBend   = "pitch_bend";
    inline constexpr const char* subMono     = "sub_mono";
    inline constexpr const char* softLimit   = "soft_limit";

    // Bay 1: Oscillators & Sub
    inline constexpr const char* osc1Wave    = "osc1_wave";
    inline constexpr const char* osc1Oct     = "osc1_oct";
    inline constexpr const char* osc1Semi    = "osc1_semi";
    inline constexpr const char* osc1Shape   = "osc1_shape";
    inline constexpr const char* osc1Level   = "osc1_level";
    inline constexpr const char* analogDrift = "analog_drift";

    inline constexpr const char* osc2Wave    = "osc2_wave";
    inline constexpr const char* osc2Oct     = "osc2_oct";
    inline constexpr const char* osc2Detune  = "osc2_detune";
    inline constexpr const char* osc2Level   = "osc2_level";
    inline constexpr const char* osc2Sync    = "osc2_sync";
    inline constexpr const char* thumpAmt    = "thump_amt";

    inline constexpr const char* subLevel    = "sub_level";
    inline constexpr const char* subOct      = "sub_oct";
    inline constexpr const char* subShape    = "sub_shape";
    inline constexpr const char* punchAmt    = "punch_amt";
    inline constexpr const char* punchDecay  = "punch_decay";

    // Bay 2: Analog Ladder Filter & Warmth EQ
    inline constexpr const char* fltType     = "flt_type";
    inline constexpr const char* fltBassComp = "flt_bass_comp";
    inline constexpr const char* fltCutoff   = "flt_cutoff";
    inline constexpr const char* fltReso     = "flt_reso";
    inline constexpr const char* fltDrive    = "flt_drive";
    inline constexpr const char* silkTone    = "silk_tone";
    inline constexpr const char* fltEnvAmt   = "flt_env_amt";
    inline constexpr const char* fltKeytrack = "flt_keytrack";
    inline constexpr const char* fltVel      = "flt_vel";
    inline constexpr const char* lowBoost    = "low_boost";
    inline constexpr const char* midPunch    = "mid_punch";

    // Bay 3: Envelopes & Mod LFO
    inline constexpr const char* ampAttack   = "amp_attack";
    inline constexpr const char* ampDecay    = "amp_decay";
    inline constexpr const char* ampSustain  = "amp_sustain";
    inline constexpr const char* ampRelease  = "amp_release";
    inline constexpr const char* ampVel      = "amp_vel";

    inline constexpr const char* fltAttack   = "flt_attack";
    inline constexpr const char* fltDecay    = "flt_decay";
    inline constexpr const char* fltSustain  = "flt_sustain";
    inline constexpr const char* fltRelease  = "flt_release";
    inline constexpr const char* envRetrig   = "env_retrig";

    inline constexpr const char* lfoWave     = "lfo_wave";
    inline constexpr const char* lfoDest     = "lfo_dest";
    inline constexpr const char* lfoRate     = "lfo_rate";
    inline constexpr const char* lfoDepth    = "lfo_depth";
    inline constexpr const char* lfoSync     = "lfo_sync";

    // Bay 4: Saturation
    inline constexpr const char* satOn       = "sat_on";
    inline constexpr const char* satMode     = "sat_mode";
    inline constexpr const char* satDrive    = "sat_drive";
    inline constexpr const char* satTone     = "sat_tone";
    inline constexpr const char* satMix      = "sat_mix";

    // Bay 5: Distortion
    inline constexpr const char* distOn      = "dist_on";
    inline constexpr const char* distMode    = "dist_mode";
    inline constexpr const char* distDrive   = "dist_drive";
    inline constexpr const char* distTone    = "dist_tone";
    inline constexpr const char* distMix     = "dist_mix";

    // Bay 6: Chorus
    inline constexpr const char* chorusOn     = "chorus_on";
    inline constexpr const char* chorusRate   = "chorus_rate";
    inline constexpr const char* chorusDepth  = "chorus_depth";
    inline constexpr const char* chorusWarmth = "chorus_warmth";
    inline constexpr const char* chorusMix    = "chorus_mix";

    // Bay 7: Phaser
    inline constexpr const char* phaserOn       = "phaser_on";
    inline constexpr const char* phaserStages   = "phaser_stages";
    inline constexpr const char* phaserRate     = "phaser_rate";
    inline constexpr const char* phaserDepth    = "phaser_depth";
    inline constexpr const char* phaserFeedback = "phaser_feedback";
    inline constexpr const char* phaserCenter   = "phaser_center";
    inline constexpr const char* phaserMix      = "phaser_mix";

    // Bay 8: Master Output
    inline constexpr const char* rumbleHpf   = "rumble_hpf";
    inline constexpr const char* outputGain  = "output_gain";
}

namespace BassX2
{
    inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
    {
        using APF = juce::AudioParameterFloat;
        using API = juce::AudioParameterInt;
        using APB = juce::AudioParameterBool;
        using APC = juce::AudioParameterChoice;
        using NR  = juce::NormalisableRange<float>;

        std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
        p.reserve(76);

        // Header / Performance
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::playMode, 1 }, "Play Mode",
            juce::StringArray{ "MONO", "LEGATO", "POLY" }, 1));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::glideMs, 1 }, "Glide",
            NR(0.0f, 500.0f, 0.1f, 0.4f), 22.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::pitchBend, 1 }, "Pitch Bend",
            juce::StringArray{ "2 st", "5 st", "7 st", "12 st" }, 0));
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::subMono, 1 }, "Bass Mono", true));
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::softLimit, 1 }, "Soft Limit", true));

        // Oscillators & Sub
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::osc1Wave, 1 }, "OSC 1 Wave",
            juce::StringArray{ "Sine", "Triangle", "Sawtooth", "Square", "Warm Mix", "FM Wood" }, 4));
        p.push_back(std::make_unique<API>(juce::ParameterID{ ParamID::osc1Oct, 1 }, "OSC 1 Oct", -2, 2, 0));
        p.push_back(std::make_unique<API>(juce::ParameterID{ ParamID::osc1Semi, 1 }, "OSC 1 Semi", -12, 12, 0));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::osc1Shape, 1 }, "OSC 1 Shape",
            NR(0.0f, 1.0f, 0.001f), 0.35f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::osc1Level, 1 }, "OSC 1 Level",
            NR(0.0f, 1.0f, 0.001f), 0.85f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::analogDrift, 1 }, "Analog Drift",
            NR(0.0f, 1.0f, 0.001f), 0.18f));

        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::osc2Wave, 1 }, "OSC 2 Wave",
            juce::StringArray{ "Sine", "Triangle", "Sawtooth", "Square", "Warm Mix", "Organ" }, 1));
        p.push_back(std::make_unique<API>(juce::ParameterID{ ParamID::osc2Oct, 1 }, "OSC 2 Oct", -2, 2, 0));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::osc2Detune, 1 }, "OSC 2 Detune",
            NR(-35.0f, 35.0f, 0.1f), 5.0f, juce::AudioParameterFloatAttributes().withLabel("ct")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::osc2Level, 1 }, "OSC 2 Level",
            NR(0.0f, 1.0f, 0.001f), 0.35f));
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::osc2Sync, 1 }, "Phase Lock", true));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::thumpAmt, 1 }, "Thump Knock",
            NR(0.0f, 1.0f, 0.001f), 0.25f));

        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::subLevel, 1 }, "Sub Level",
            NR(0.0f, 1.0f, 0.001f), 0.72f));
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::subOct, 1 }, "Sub Octave",
            juce::StringArray{ "-1 Oct", "-2 Oct", "0 Oct" }, 0));
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::subShape, 1 }, "Sub Shape",
            juce::StringArray{ "Pure Sine", "Warm Tri", "Fat Sub" }, 0));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::punchAmt, 1 }, "Punch Env",
            NR(0.0f, 36.0f, 0.1f, 0.65f), 8.0f, juce::AudioParameterFloatAttributes().withLabel("st")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::punchDecay, 1 }, "Punch Decay",
            NR(5.0f, 260.0f, 0.5f, 0.45f), 32.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));

        // Analog Ladder Filter & Warmth EQ
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::fltType, 1 }, "Filter Type",
            juce::StringArray{ "24dB Ladder", "18dB Acid", "12dB Warm" }, 0));
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::fltBassComp, 1 }, "Bass Comp", true));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltCutoff, 1 }, "Cutoff",
            NR(25.0f, 14000.0f, 0.5f, 0.26f), 580.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltReso, 1 }, "Resonance",
            NR(0.0f, 0.90f, 0.001f), 0.16f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltDrive, 1 }, "Filter Drive",
            NR(0.0f, 1.0f, 0.001f), 0.30f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::silkTone, 1 }, "Silk Warmth",
            NR(0.0f, 1.0f, 0.001f), 0.45f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltEnvAmt, 1 }, "Filter Env Amt",
            NR(-1.0f, 1.0f, 0.001f), 0.42f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltKeytrack, 1 }, "Keytrack",
            NR(0.0f, 1.0f, 0.001f), 0.35f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltVel, 1 }, "Vel to Filter",
            NR(0.0f, 1.0f, 0.001f), 0.38f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::lowBoost, 1 }, "Low Weight",
            NR(0.0f, 1.0f, 0.001f), 0.35f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::midPunch, 1 }, "Mid Punch",
            NR(-1.0f, 1.0f, 0.001f), 0.25f));

        // Envelopes & LFO
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::ampAttack, 1 }, "Amp Attack",
            NR(0.5f, 600.0f, 0.1f, 0.35f), 2.5f, juce::AudioParameterFloatAttributes().withLabel("ms")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::ampDecay, 1 }, "Amp Decay",
            NR(15.0f, 3000.0f, 1.0f, 0.35f), 480.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::ampSustain, 1 }, "Amp Sustain",
            NR(0.0f, 1.0f, 0.001f), 0.78f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::ampRelease, 1 }, "Amp Release",
            NR(10.0f, 2500.0f, 1.0f, 0.35f), 115.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::ampVel, 1 }, "Amp Velocity",
            NR(0.0f, 1.0f, 0.001f), 0.42f));

        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltAttack, 1 }, "Filter Attack",
            NR(0.5f, 600.0f, 0.1f, 0.35f), 2.5f, juce::AudioParameterFloatAttributes().withLabel("ms")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltDecay, 1 }, "Filter Decay",
            NR(15.0f, 2500.0f, 1.0f, 0.35f), 240.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltSustain, 1 }, "Filter Sustain",
            NR(0.0f, 1.0f, 0.001f), 0.22f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::fltRelease, 1 }, "Filter Release",
            NR(10.0f, 2000.0f, 1.0f, 0.35f), 150.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::envRetrig, 1 }, "Env Retrig", false));

        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::lfoWave, 1 }, "LFO Wave",
            juce::StringArray{ "Sine", "Triangle", "Saw", "S&H" }, 0));
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::lfoDest, 1 }, "LFO Target",
            juce::StringArray{ "Filter", "Pitch", "Amp", "Shape" }, 0));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::lfoRate, 1 }, "LFO Rate",
            NR(0.08f, 16.0f, 0.01f, 0.35f), 1.2f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::lfoDepth, 1 }, "LFO Depth",
            NR(0.0f, 1.0f, 0.001f), 0.0f));
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::lfoSync, 1 }, "LFO Sync", false));

        // Saturation
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::satOn, 1 }, "Saturation On", true));
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::satMode, 1 }, "Sat Mode",
            juce::StringArray{ "Tape", "Tube", "MPC Console" }, 0));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::satDrive, 1 }, "Sat Drive",
            NR(0.0f, 1.0f, 0.001f), 0.36f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::satTone, 1 }, "Sat Tone",
            NR(0.0f, 1.0f, 0.001f), 0.52f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::satMix, 1 }, "Sat Mix",
            NR(0.0f, 1.0f, 0.001f), 0.60f));

        // Distortion
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::distOn, 1 }, "Distortion On", false));
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::distMode, 1 }, "Dist Mode",
            juce::StringArray{ "Overdrive", "Warm Fuzz", "Lo-Fi 12B", "Fat Clip" }, 0));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::distDrive, 1 }, "Dist Drive",
            NR(0.0f, 1.0f, 0.001f), 0.38f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::distTone, 1 }, "Dist Tone",
            NR(0.0f, 1.0f, 0.001f), 0.42f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::distMix, 1 }, "Dist Mix",
            NR(0.0f, 1.0f, 0.001f), 0.45f));

        // Chorus
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::chorusOn, 1 }, "Chorus On", false));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::chorusRate, 1 }, "Chorus Rate",
            NR(0.10f, 5.0f, 0.01f, 0.45f), 0.65f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::chorusDepth, 1 }, "Chorus Depth",
            NR(0.0f, 1.0f, 0.001f), 0.45f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::chorusWarmth, 1 }, "Chorus Warmth",
            NR(0.0f, 1.0f, 0.001f), 0.60f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::chorusMix, 1 }, "Chorus Mix",
            NR(0.0f, 1.0f, 0.001f), 0.38f));

        // Phaser
        p.push_back(std::make_unique<APB>(juce::ParameterID{ ParamID::phaserOn, 1 }, "Phaser On", false));
        p.push_back(std::make_unique<APC>(juce::ParameterID{ ParamID::phaserStages, 1 }, "Phaser Stages",
            juce::StringArray{ "4-Stage", "6-Stage" }, 0));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::phaserRate, 1 }, "Phaser Rate",
            NR(0.08f, 6.0f, 0.01f, 0.4f), 0.45f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::phaserDepth, 1 }, "Phaser Depth",
            NR(0.0f, 1.0f, 0.001f), 0.55f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::phaserFeedback, 1 }, "Phaser Feedback",
            NR(-0.80f, 0.80f, 0.001f), 0.40f));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::phaserCenter, 1 }, "Phaser Center",
            NR(180.0f, 2600.0f, 1.0f, 0.35f), 620.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::phaserMix, 1 }, "Phaser Mix",
            NR(0.0f, 1.0f, 0.001f), 0.42f));

        // Master Output
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::rumbleHpf, 1 }, "Rumble HPF",
            NR(18.0f, 60.0f, 0.5f, 0.5f), 26.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
        p.push_back(std::make_unique<APF>(juce::ParameterID{ ParamID::outputGain, 1 }, "Output Gain",
            NR(-18.0f, 12.0f, 0.1f), 0.0f, juce::AudioParameterFloatAttributes().withLabel("dB")));

        return { p.begin(), p.end() };
    }
}
