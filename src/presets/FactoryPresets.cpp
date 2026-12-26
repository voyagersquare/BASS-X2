#include "PresetData.h"
#include <functional>

namespace BassX2
{
    static void setParam(juce::AudioProcessorValueTreeState& apvts, const char* id, float plainVal)
    {
        if (auto* p = apvts.getParameter(id))
            p->setValueNotifyingHost(p->convertTo0to1(plainVal));
    }

    void applyPresetToAPVTS(juce::AudioProcessorValueTreeState& apvts, const PresetValues& v)
    {
        setParam(apvts, ParamID::playMode,       static_cast<float>(v.playMode));
        setParam(apvts, ParamID::glideMs,        v.glideMs);
        setParam(apvts, ParamID::pitchBend,      static_cast<float>(v.pitchBend));
        setParam(apvts, ParamID::subMono,        v.subMono ? 1.0f : 0.0f);
        setParam(apvts, ParamID::softLimit,      v.softLimit ? 1.0f : 0.0f);

        setParam(apvts, ParamID::osc1Wave,       static_cast<float>(v.osc1Wave));
        setParam(apvts, ParamID::osc1Oct,        static_cast<float>(v.osc1Oct));
        setParam(apvts, ParamID::osc1Semi,       static_cast<float>(v.osc1Semi));
        setParam(apvts, ParamID::osc1Shape,      v.osc1Shape);
        setParam(apvts, ParamID::osc1Level,      v.osc1Level);
        setParam(apvts, ParamID::analogDrift,    v.analogDrift);

        setParam(apvts, ParamID::osc2Wave,       static_cast<float>(v.osc2Wave));
        setParam(apvts, ParamID::osc2Oct,        static_cast<float>(v.osc2Oct));
        setParam(apvts, ParamID::osc2Detune,     v.osc2Detune);
        setParam(apvts, ParamID::osc2Level,      v.osc2Level);
        setParam(apvts, ParamID::osc2Sync,       v.osc2Sync ? 1.0f : 0.0f);
        setParam(apvts, ParamID::thumpAmt,       v.thumpAmt);

        setParam(apvts, ParamID::subLevel,       v.subLevel);
        setParam(apvts, ParamID::subOct,         static_cast<float>(v.subOct));
        setParam(apvts, ParamID::subShape,       static_cast<float>(v.subShape));
        setParam(apvts, ParamID::punchAmt,       v.punchAmt);
        setParam(apvts, ParamID::punchDecay,     v.punchDecay);

        setParam(apvts, ParamID::fltType,        static_cast<float>(v.fltType));
        setParam(apvts, ParamID::fltBassComp,    v.fltBassComp ? 1.0f : 0.0f);
        setParam(apvts, ParamID::fltCutoff,      v.fltCutoff);
        setParam(apvts, ParamID::fltReso,        v.fltReso);
        setParam(apvts, ParamID::fltDrive,       v.fltDrive);
        setParam(apvts, ParamID::silkTone,       v.silkTone);
        setParam(apvts, ParamID::fltEnvAmt,      v.fltEnvAmt);
        setParam(apvts, ParamID::fltKeytrack,    v.fltKeytrack);
        setParam(apvts, ParamID::fltVel,         v.fltVel);
        setParam(apvts, ParamID::lowBoost,       v.lowBoost);
        setParam(apvts, ParamID::midPunch,       v.midPunch);

        setParam(apvts, ParamID::ampAttack,      v.ampAttack);
        setParam(apvts, ParamID::ampDecay,       v.ampDecay);
        setParam(apvts, ParamID::ampSustain,     v.ampSustain);
        setParam(apvts, ParamID::ampRelease,     v.ampRelease);
        setParam(apvts, ParamID::ampVel,         v.ampVel);

        setParam(apvts, ParamID::fltAttack,      v.fltAttack);
        setParam(apvts, ParamID::fltDecay,       v.fltDecay);
        setParam(apvts, ParamID::fltSustain,     v.fltSustain);
        setParam(apvts, ParamID::fltRelease,     v.fltRelease);
        setParam(apvts, ParamID::envRetrig,      v.envRetrig ? 1.0f : 0.0f);

        setParam(apvts, ParamID::lfoWave,        static_cast<float>(v.lfoWave));
        setParam(apvts, ParamID::lfoDest,        static_cast<float>(v.lfoDest));
        setParam(apvts, ParamID::lfoRate,        v.lfoRate);
        setParam(apvts, ParamID::lfoDepth,       v.lfoDepth);
        setParam(apvts, ParamID::lfoSync,        v.lfoSync ? 1.0f : 0.0f);

        setParam(apvts, ParamID::satOn,          v.satOn ? 1.0f : 0.0f);
        setParam(apvts, ParamID::satMode,        static_cast<float>(v.satMode));
        setParam(apvts, ParamID::satDrive,       v.satDrive);
        setParam(apvts, ParamID::satTone,        v.satTone);
        setParam(apvts, ParamID::satMix,         v.satMix);

        setParam(apvts, ParamID::distOn,         v.distOn ? 1.0f : 0.0f);
        setParam(apvts, ParamID::distMode,       static_cast<float>(v.distMode));
        setParam(apvts, ParamID::distDrive,      v.distDrive);
        setParam(apvts, ParamID::distTone,       v.distTone);
        setParam(apvts, ParamID::distMix,        v.distMix);

        setParam(apvts, ParamID::chorusOn,       v.chorusOn ? 1.0f : 0.0f);
        setParam(apvts, ParamID::chorusRate,     v.chorusRate);
        setParam(apvts, ParamID::chorusDepth,    v.chorusDepth);
        setParam(apvts, ParamID::chorusWarmth,   v.chorusWarmth);
        setParam(apvts, ParamID::chorusMix,      v.chorusMix);

        setParam(apvts, ParamID::phaserOn,       v.phaserOn ? 1.0f : 0.0f);
        setParam(apvts, ParamID::phaserStages,   static_cast<float>(v.phaserStages));
        setParam(apvts, ParamID::phaserRate,     v.phaserRate);
        setParam(apvts, ParamID::phaserDepth,    v.phaserDepth);
        setParam(apvts, ParamID::phaserFeedback, v.phaserFeedback);
        setParam(apvts, ParamID::phaserCenter,   v.phaserCenter);
        setParam(apvts, ParamID::phaserMix,      v.phaserMix);

        setParam(apvts, ParamID::rumbleHpf,      v.rumbleHpf);
        setParam(apvts, ParamID::outputGain,     v.outputGain);
    }

    static FactoryPreset makePreset(const char* name, const char* cat, const char* desc,
                                    const std::function<void(PresetValues&)>& fn)
    {
        PresetValues v;
        fn(v);
        return { name, cat, desc, v };
    }

    const std::vector<FactoryPreset>& getFactoryPresets()
    {
        static const std::vector<FactoryPreset> presets = [] {
            std::vector<FactoryPreset> list;
            list.reserve(50);

            // ================================================================
            // CATEGORY 1: BOOM BAP CLASSICS (01 - 10)
            // ================================================================
            list.push_back(makePreset("01. NYC Boom Bap Sub", "BOOM BAP", "Warm classic East Coast triangle-sub weight", [](PresetValues& v) {
                v.osc1Wave = 1; v.osc1Shape = 0.25f; v.osc1Level = 0.88f;
                v.osc2Wave = 0; v.osc2Level = 0.35f; v.osc2Detune = 3.0f;
                v.subLevel = 0.85f; v.subOct = 0; v.subShape = 0;
                v.punchAmt = 7.0f; v.punchDecay = 28.0f; v.thumpAmt = 0.32f;
                v.fltCutoff = 260.0f; v.fltReso = 0.14f; v.fltDrive = 0.34f; v.fltEnvAmt = 0.38f;
                v.fltDecay = 190.0f; v.fltSustain = 0.18f; v.silkTone = 0.32f;
                v.lowBoost = 0.48f; v.midPunch = 0.30f;
                v.ampAttack = 2.0f; v.ampDecay = 520.0f; v.ampSustain = 0.80f; v.ampRelease = 120.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.38f; v.satTone = 0.42f; v.satMix = 0.65f;
            }));

            list.push_back(makePreset("02. 90s MPC Thump", "BOOM BAP", "Punchy Akai MPC console knock with round low-mids", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.28f; v.osc1Level = 0.90f;
                v.osc2Wave = 1; v.osc2Oct = 0; v.osc2Level = 0.45f; v.osc2Detune = 4.0f;
                v.subLevel = 0.78f; v.subShape = 2; v.punchAmt = 12.0f; v.punchDecay = 24.0f; v.thumpAmt = 0.55f;
                v.fltCutoff = 320.0f; v.fltReso = 0.18f; v.fltDrive = 0.42f; v.fltEnvAmt = 0.52f;
                v.fltDecay = 160.0f; v.fltSustain = 0.15f; v.silkTone = 0.36f;
                v.lowBoost = 0.45f; v.midPunch = 0.45f;
                v.ampAttack = 1.2f; v.ampDecay = 390.0f; v.ampSustain = 0.68f; v.ampRelease = 95.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.48f; v.satTone = 0.45f; v.satMix = 0.72f;
            }));

            list.push_back(makePreset("03. Dilla Sloppy Sub", "BOOM BAP", "Velvety warm sub with subtle analog drift and soft touch", [](PresetValues& v) {
                v.osc1Wave = 0; v.osc1Level = 0.85f; v.analogDrift = 0.48f;
                v.osc2Wave = 1; v.osc2Level = 0.48f; v.osc2Detune = 7.5f; v.osc2Sync = false;
                v.subLevel = 0.90f; v.subOct = 2; v.subShape = 1; v.punchAmt = 3.5f; v.punchDecay = 45.0f; v.thumpAmt = 0.20f;
                v.fltCutoff = 195.0f; v.fltReso = 0.10f; v.fltDrive = 0.28f; v.fltEnvAmt = 0.25f;
                v.silkTone = 0.25f; v.lowBoost = 0.55f; v.midPunch = 0.18f;
                v.glideMs = 42.0f; v.ampAttack = 9.0f; v.ampDecay = 650.0f; v.ampSustain = 0.82f; v.ampRelease = 190.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.42f; v.satTone = 0.35f; v.satMix = 0.70f;
            }));

            list.push_back(makePreset("04. Concrete Jungle", "BOOM BAP", "Hard dark 90s Mobb Deep saw-square punch under 24dB ladder", [](PresetValues& v) {
                v.osc1Wave = 2; v.osc1Level = 0.85f;
                v.osc2Wave = 3; v.osc2Oct = 0; v.osc2Detune = -8.0f; v.osc2Level = 0.55f;
                v.subLevel = 0.82f; v.subShape = 2; v.punchAmt = 9.0f; v.punchDecay = 30.0f; v.thumpAmt = 0.38f;
                v.fltCutoff = 280.0f; v.fltReso = 0.22f; v.fltDrive = 0.56f; v.fltEnvAmt = 0.55f;
                v.fltDecay = 210.0f; v.fltSustain = 0.20f; v.silkTone = 0.34f;
                v.lowBoost = 0.50f; v.midPunch = 0.48f;
                v.ampAttack = 1.5f; v.ampDecay = 460.0f; v.ampSustain = 0.76f; v.ampRelease = 105.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.52f; v.satTone = 0.42f; v.satMix = 0.75f;
            }));

            list.push_back(makePreset("05. Crate Digger Bass", "BOOM BAP", "Dusty 12-bit vinyl-sampled bass feel, zero harshness", [](PresetValues& v) {
                v.osc1Wave = 5; v.osc1Shape = 0.26f; v.osc1Level = 0.90f; v.analogDrift = 0.32f;
                v.osc2Wave = 1; v.osc2Level = 0.40f; v.osc2Detune = 5.0f;
                v.subLevel = 0.74f; v.subShape = 0; v.punchAmt = 6.0f; v.punchDecay = 25.0f; v.thumpAmt = 0.42f;
                v.fltCutoff = 250.0f; v.fltReso = 0.14f; v.fltDrive = 0.35f; v.fltEnvAmt = 0.34f;
                v.silkTone = 0.24f; v.lowBoost = 0.46f; v.midPunch = 0.32f;
                v.ampAttack = 3.0f; v.ampDecay = 420.0f; v.ampSustain = 0.62f; v.ampRelease = 110.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.44f; v.satTone = 0.36f; v.satMix = 0.68f;
                v.distOn = true; v.distMode = 2; v.distDrive = 0.28f; v.distTone = 0.24f; v.distMix = 0.36f;
            }));

            list.push_back(makePreset("06. Golden Era Pluck", "BOOM BAP", "Tight percussive boom bap chop bass with fast filter snap", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 8.0f;
                v.osc1Wave = 4; v.osc1Shape = 0.45f; v.osc1Level = 0.92f;
                v.osc2Wave = 3; v.osc2Level = 0.35f; v.osc2Detune = 6.0f;
                v.subLevel = 0.75f; v.subShape = 2; v.punchAmt = 14.0f; v.punchDecay = 18.0f; v.thumpAmt = 0.58f;
                v.fltCutoff = 180.0f; v.fltReso = 0.24f; v.fltDrive = 0.45f; v.fltEnvAmt = 0.68f;
                v.fltDecay = 135.0f; v.fltSustain = 0.08f; v.silkTone = 0.42f;
                v.lowBoost = 0.42f; v.midPunch = 0.50f;
                v.ampAttack = 1.0f; v.ampDecay = 310.0f; v.ampSustain = 0.38f; v.ampRelease = 75.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.45f; v.satTone = 0.48f; v.satMix = 0.62f;
            }));

            list.push_back(makePreset("07. Dusty Vinyl Low", "BOOM BAP", "Deep dark tape-glued bass sitting effortlessly under dusty drums", [](PresetValues& v) {
                v.osc1Wave = 1; v.osc1Shape = 0.18f; v.osc1Level = 0.88f; v.analogDrift = 0.35f;
                v.osc2Wave = 5; v.osc2Level = 0.32f; v.osc2Detune = -4.0f;
                v.subLevel = 0.86f; v.subShape = 0; v.punchAmt = 4.0f; v.punchDecay = 38.0f; v.thumpAmt = 0.28f;
                v.fltCutoff = 210.0f; v.fltReso = 0.12f; v.fltDrive = 0.36f; v.fltEnvAmt = 0.28f;
                v.silkTone = 0.22f; v.lowBoost = 0.52f; v.midPunch = 0.20f;
                v.ampAttack = 4.5f; v.ampDecay = 580.0f; v.ampSustain = 0.74f; v.ampRelease = 155.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.52f; v.satTone = 0.30f; v.satMix = 0.78f;
            }));

            list.push_back(makePreset("08. Queensbridge Grit", "BOOM BAP", "Menacing heavy low-mid growl with tight sub foundation", [](PresetValues& v) {
                v.osc1Wave = 3; v.osc1Shape = 0.22f; v.osc1Level = 0.82f;
                v.osc2Wave = 2; v.osc2Oct = 0; v.osc2Detune = 9.0f; v.osc2Level = 0.60f;
                v.subLevel = 0.88f; v.subShape = 2; v.punchAmt = 10.0f; v.punchDecay = 26.0f; v.thumpAmt = 0.44f;
                v.fltCutoff = 295.0f; v.fltReso = 0.20f; v.fltDrive = 0.62f; v.fltEnvAmt = 0.48f;
                v.fltDecay = 220.0f; v.fltSustain = 0.26f; v.silkTone = 0.34f;
                v.lowBoost = 0.50f; v.midPunch = 0.58f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.55f; v.satTone = 0.44f; v.satMix = 0.72f;
                v.distOn = true; v.distMode = 0; v.distDrive = 0.34f; v.distTone = 0.32f; v.distMix = 0.32f;
            }));

            list.push_back(makePreset("09. Jazz Hop Upright", "BOOM BAP", "Woody acoustic upright double bass thump for soulful beats", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 15.0f;
                v.osc1Wave = 5; v.osc1Shape = 0.42f; v.osc1Level = 0.94f; v.analogDrift = 0.26f;
                v.osc2Wave = 1; v.osc2Oct = 0; v.osc2Detune = 3.5f; v.osc2Level = 0.36f;
                v.subLevel = 0.65f; v.subOct = 2; v.subShape = 0;
                v.punchAmt = 5.5f; v.punchDecay = 22.0f; v.thumpAmt = 0.68f;
                v.fltType = 2; v.fltCutoff = 240.0f; v.fltReso = 0.14f; v.fltDrive = 0.24f; v.fltEnvAmt = 0.44f;
                v.fltDecay = 180.0f; v.fltSustain = 0.12f; v.silkTone = 0.32f;
                v.lowBoost = 0.40f; v.midPunch = 0.42f;
                v.ampAttack = 4.0f; v.ampDecay = 440.0f; v.ampSustain = 0.24f; v.ampRelease = 140.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.32f; v.satTone = 0.40f; v.satMix = 0.55f;
            }));

            list.push_back(makePreset("10. Basement Tape", "BOOM BAP", "Thick mono cassette-bounced low end with maximum chest body", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.20f; v.osc1Level = 0.90f; v.analogDrift = 0.30f;
                v.osc2Wave = 0; v.osc2Oct = -1; v.osc2Level = 0.48f;
                v.subLevel = 0.82f; v.subShape = 2; v.punchAmt = 8.0f; v.punchDecay = 32.0f; v.thumpAmt = 0.36f;
                v.fltCutoff = 220.0f; v.fltReso = 0.16f; v.fltDrive = 0.50f; v.fltEnvAmt = 0.34f;
                v.silkTone = 0.22f; v.lowBoost = 0.58f; v.midPunch = 0.36f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.62f; v.satTone = 0.32f; v.satMix = 0.82f;
            }));

            // ================================================================
            // CATEGORY 2: HARD 808 & SUB KNOCK (11 - 18)
            // ================================================================
            list.push_back(makePreset("11. Hard 808 Knock", "808 & SUB", "Aggressive punchy 808 pitch-drop with warm tube weight", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 12.0f; v.pitchBend = 3;
                v.osc1Wave = 0; v.osc1Level = 0.92f; v.analogDrift = 0.05f;
                v.osc2Wave = 1; v.osc2Level = 0.26f; v.osc2Detune = 0.0f;
                v.subLevel = 0.96f; v.subOct = 2; v.subShape = 2;
                v.punchAmt = 24.0f; v.punchDecay = 28.0f; v.thumpAmt = 0.65f;
                v.fltCutoff = 260.0f; v.fltReso = 0.12f; v.fltDrive = 0.48f; v.fltEnvAmt = 0.36f;
                v.fltDecay = 120.0f; v.fltSustain = 0.14f; v.silkTone = 0.35f;
                v.lowBoost = 0.62f; v.midPunch = 0.38f;
                v.ampAttack = 0.8f; v.ampDecay = 1250.0f; v.ampSustain = 0.30f; v.ampRelease = 180.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.56f; v.satTone = 0.44f; v.satMix = 0.78f;
            }));

            list.push_back(makePreset("12. Trunk Rattler", "808 & SUB", "Earth-shaking sustained 808 with parallel warm overdrive", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 18.0f; v.pitchBend = 3;
                v.osc1Wave = 0; v.osc1Level = 0.88f;
                v.osc2Wave = 4; v.osc2Level = 0.34f; v.osc2Detune = 2.0f;
                v.subLevel = 1.0f; v.subOct = 2; v.subShape = 2;
                v.punchAmt = 20.0f; v.punchDecay = 34.0f; v.thumpAmt = 0.52f;
                v.fltCutoff = 290.0f; v.fltReso = 0.15f; v.fltDrive = 0.52f; v.fltEnvAmt = 0.32f;
                v.silkTone = 0.34f; v.lowBoost = 0.70f; v.midPunch = 0.42f;
                v.ampAttack = 1.0f; v.ampDecay = 1650.0f; v.ampSustain = 0.42f; v.ampRelease = 220.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.52f; v.satTone = 0.42f; v.satMix = 0.72f;
                v.distOn = true; v.distMode = 0; v.distDrive = 0.42f; v.distTone = 0.30f; v.distMix = 0.38f;
            }));

            list.push_back(makePreset("13. Griselda Dark 808", "808 & SUB", "Gritty Buffalo underground boom-bap 808 with dark midrange bark", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 28.0f; v.pitchBend = 3;
                v.osc1Wave = 1; v.osc1Shape = 0.35f; v.osc1Level = 0.86f;
                v.osc2Wave = 2; v.osc2Level = 0.32f; v.osc2Detune = -5.0f;
                v.subLevel = 0.95f; v.subOct = 2; v.subShape = 2;
                v.punchAmt = 18.0f; v.punchDecay = 32.0f; v.thumpAmt = 0.58f;
                v.fltCutoff = 240.0f; v.fltReso = 0.18f; v.fltDrive = 0.64f; v.fltEnvAmt = 0.42f;
                v.silkTone = 0.28f; v.lowBoost = 0.58f; v.midPunch = 0.55f;
                v.ampAttack = 1.2f; v.ampDecay = 1100.0f; v.ampSustain = 0.48f; v.ampRelease = 170.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.60f; v.satTone = 0.38f; v.satMix = 0.80f;
                v.distOn = true; v.distMode = 3; v.distDrive = 0.45f; v.distTone = 0.26f; v.distMix = 0.40f;
            }));

            list.push_back(makePreset("14. Short Punch 808", "808 & SUB", "Tight snappy bounce 808 that leaves huge room for snare", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 5.0f;
                v.osc1Wave = 0; v.osc1Level = 0.90f;
                v.osc2Wave = 1; v.osc2Level = 0.28f;
                v.subLevel = 0.92f; v.subOct = 2; v.subShape = 2;
                v.punchAmt = 26.0f; v.punchDecay = 20.0f; v.thumpAmt = 0.72f;
                v.fltCutoff = 280.0f; v.fltReso = 0.14f; v.fltDrive = 0.46f; v.fltEnvAmt = 0.40f;
                v.fltDecay = 95.0f; v.fltSustain = 0.10f; v.silkTone = 0.36f;
                v.lowBoost = 0.55f; v.midPunch = 0.45f;
                v.ampAttack = 0.6f; v.ampDecay = 340.0f; v.ampSustain = 0.05f; v.ampRelease = 90.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.54f; v.satTone = 0.45f; v.satMix = 0.75f;
            }));

            list.push_back(makePreset("15. Glide 808 Heavy", "808 & SUB", "Silky heavy legato sliding 808 for modern hip hop & drill-bap", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 88.0f; v.pitchBend = 3;
                v.osc1Wave = 4; v.osc1Shape = 0.22f; v.osc1Level = 0.82f;
                v.osc2Wave = 0; v.osc2Level = 0.40f;
                v.subLevel = 0.98f; v.subOct = 2; v.subShape = 2;
                v.punchAmt = 15.0f; v.punchDecay = 26.0f; v.thumpAmt = 0.42f;
                v.fltCutoff = 270.0f; v.fltReso = 0.14f; v.fltDrive = 0.52f; v.fltEnvAmt = 0.34f;
                v.silkTone = 0.32f; v.lowBoost = 0.64f; v.midPunch = 0.40f;
                v.ampAttack = 1.5f; v.ampDecay = 1400.0f; v.ampSustain = 0.68f; v.ampRelease = 190.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.58f; v.satTone = 0.42f; v.satMix = 0.74f;
            }));

            list.push_back(makePreset("16. Tape Crushed 808", "808 & SUB", "Reel-to-reel pushed 808, saturated thick harmonics without fizz", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 20.0f; v.pitchBend = 3;
                v.osc1Wave = 0; v.osc1Level = 0.94f;
                v.osc2Wave = 1; v.osc2Level = 0.30f;
                v.subLevel = 0.95f; v.subOct = 2; v.subShape = 2;
                v.punchAmt = 22.0f; v.punchDecay = 30.0f; v.thumpAmt = 0.54f;
                v.fltCutoff = 250.0f; v.fltReso = 0.12f; v.fltDrive = 0.55f; v.fltEnvAmt = 0.30f;
                v.silkTone = 0.26f; v.lowBoost = 0.62f; v.midPunch = 0.44f;
                v.ampAttack = 1.0f; v.ampDecay = 1150.0f; v.ampSustain = 0.38f; v.ampRelease = 175.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.82f; v.satTone = 0.34f; v.satMix = 0.92f;
            }));

            list.push_back(makePreset("17. Deep Sub Pressure", "808 & SUB", "Pure chest-filling sub sine with gentle harmonic presence", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 30.0f;
                v.osc1Wave = 0; v.osc1Level = 0.95f; v.analogDrift = 0.06f;
                v.osc2Wave = 0; v.osc2Oct = 1; v.osc2Level = 0.16f;
                v.subLevel = 1.0f; v.subOct = 2; v.subShape = 0;
                v.punchAmt = 8.0f; v.punchDecay = 22.0f; v.thumpAmt = 0.22f;
                v.fltCutoff = 185.0f; v.fltReso = 0.08f; v.fltDrive = 0.22f; v.fltEnvAmt = 0.18f;
                v.silkTone = 0.24f; v.lowBoost = 0.68f; v.midPunch = 0.10f;
                v.ampAttack = 2.5f; v.ampDecay = 900.0f; v.ampSustain = 0.85f; v.ampRelease = 190.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.30f; v.satTone = 0.35f; v.satMix = 0.52f;
            }));

            list.push_back(makePreset("18. Kick-Tail Sub", "808 & SUB", "Massive hard kick transient morphing into deep Boom Bap sub", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 0.0f;
                v.osc1Wave = 0; v.osc1Level = 0.90f;
                v.osc2Wave = 1; v.osc2Level = 0.24f;
                v.subLevel = 0.96f; v.subOct = 2; v.subShape = 2;
                v.punchAmt = 32.0f; v.punchDecay = 24.0f; v.thumpAmt = 0.85f;
                v.fltCutoff = 240.0f; v.fltReso = 0.16f; v.fltDrive = 0.50f; v.fltEnvAmt = 0.45f;
                v.fltDecay = 85.0f; v.fltSustain = 0.12f; v.silkTone = 0.32f;
                v.lowBoost = 0.62f; v.midPunch = 0.50f;
                v.ampAttack = 0.5f; v.ampDecay = 780.0f; v.ampSustain = 0.25f; v.ampRelease = 120.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.58f; v.satTone = 0.42f; v.satMix = 0.78f;
            }));

            // ================================================================
            // CATEGORY 3: MOOG & WEST COAST ANALOG (19 - 26)
            // ================================================================
            list.push_back(makePreset("19. G-Funk Moog", "MOOG / WEST", "Iconic thick detuned dual-saw Minimoog West Coast bass", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 34.0f;
                v.osc1Wave = 2; v.osc1Level = 0.86f; v.analogDrift = 0.22f;
                v.osc2Wave = 2; v.osc2Oct = 0; v.osc2Detune = 11.5f; v.osc2Level = 0.76f;
                v.subLevel = 0.72f; v.subOct = 0; v.subShape = 0;
                v.punchAmt = 4.0f; v.punchDecay = 25.0f; v.thumpAmt = 0.22f;
                v.fltType = 0; v.fltCutoff = 340.0f; v.fltReso = 0.30f; v.fltDrive = 0.46f;
                v.fltEnvAmt = 0.64f; v.fltDecay = 280.0f; v.fltSustain = 0.28f; v.silkTone = 0.46f;
                v.lowBoost = 0.42f; v.midPunch = 0.42f;
                v.ampAttack = 2.0f; v.ampDecay = 520.0f; v.ampSustain = 0.82f; v.ampRelease = 120.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.42f; v.satTone = 0.50f; v.satMix = 0.62f;
            }));

            list.push_back(makePreset("20. Compton Glide", "MOOG / WEST", "Smooth long-portamento West Coast analog lead-bass glide", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 115.0f; v.pitchBend = 0;
                v.osc1Wave = 2; v.osc1Level = 0.88f; v.analogDrift = 0.20f;
                v.osc2Wave = 4; v.osc2Oct = 0; v.osc2Detune = -9.0f; v.osc2Level = 0.64f;
                v.subLevel = 0.78f; v.subOct = 0; v.subShape = 1;
                v.punchAmt = 2.0f; v.thumpAmt = 0.15f;
                v.fltType = 0; v.fltCutoff = 380.0f; v.fltReso = 0.34f; v.fltDrive = 0.42f;
                v.fltEnvAmt = 0.54f; v.fltDecay = 360.0f; v.fltSustain = 0.38f; v.silkTone = 0.45f;
                v.lowBoost = 0.45f; v.midPunch = 0.35f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.38f; v.satTone = 0.48f; v.satMix = 0.60f;
            }));

            list.push_back(makePreset("21. Minimoog Fatboy", "MOOG / WEST", "Triple-oscillator stacked analog thickness with warm 24dB bite", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 18.0f;
                v.osc1Wave = 2; v.osc1Level = 0.88f;
                v.osc2Wave = 3; v.osc2Oct = -1; v.osc2Detune = 7.0f; v.osc2Level = 0.62f;
                v.subLevel = 0.84f; v.subOct = 0; v.subShape = 2;
                v.punchAmt = 6.0f; v.punchDecay = 22.0f; v.thumpAmt = 0.34f;
                v.fltType = 0; v.fltCutoff = 310.0f; v.fltReso = 0.24f; v.fltDrive = 0.54f;
                v.fltEnvAmt = 0.58f; v.fltDecay = 250.0f; v.fltSustain = 0.26f; v.silkTone = 0.42f;
                v.lowBoost = 0.50f; v.midPunch = 0.48f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.46f; v.satTone = 0.48f; v.satMix = 0.66f;
            }));

            list.push_back(makePreset("22. Funky Slap Synth", "MOOG / WEST", "Snappy resonant Moog bounce for head-nod funk hip hop", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 10.0f;
                v.osc1Wave = 2; v.osc1Level = 0.86f;
                v.osc2Wave = 3; v.osc2Oct = 0; v.osc2Detune = 8.0f; v.osc2Level = 0.58f;
                v.subLevel = 0.72f; v.subShape = 0;
                v.punchAmt = 10.0f; v.punchDecay = 18.0f; v.thumpAmt = 0.48f;
                v.fltType = 0; v.fltCutoff = 190.0f; v.fltReso = 0.44f; v.fltDrive = 0.42f;
                v.fltEnvAmt = 0.76f; v.fltDecay = 145.0f; v.fltSustain = 0.10f; v.silkTone = 0.48f;
                v.lowBoost = 0.44f; v.midPunch = 0.52f;
                v.ampAttack = 1.0f; v.ampDecay = 320.0f; v.ampSustain = 0.45f; v.ampRelease = 85.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.42f; v.satTone = 0.52f; v.satMix = 0.60f;
            }));

            list.push_back(makePreset("23. Chronic Sub Saw", "MOOG / WEST", "Deep sub-anchored creamy sawtooth built for heavy kicks", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 24.0f;
                v.osc1Wave = 4; v.osc1Shape = 0.62f; v.osc1Level = 0.90f;
                v.osc2Wave = 2; v.osc2Detune = -6.0f; v.osc2Level = 0.55f;
                v.subLevel = 0.88f; v.subOct = 0; v.subShape = 0;
                v.punchAmt = 5.0f; v.punchDecay = 28.0f; v.thumpAmt = 0.30f;
                v.fltType = 0; v.fltCutoff = 270.0f; v.fltReso = 0.28f; v.fltDrive = 0.48f;
                v.fltEnvAmt = 0.50f; v.fltDecay = 230.0f; v.fltSustain = 0.24f; v.silkTone = 0.40f;
                v.lowBoost = 0.54f; v.midPunch = 0.38f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.44f; v.satTone = 0.46f; v.satMix = 0.65f;
            }));

            list.push_back(makePreset("24. Analog Rubber", "MOOG / WEST", "Elastic resonant 18dB rubber bass, warm and punchy not shrill", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 30.0f;
                v.osc1Wave = 3; v.osc1Shape = 0.36f; v.osc1Level = 0.88f;
                v.osc2Wave = 1; v.osc2Level = 0.45f; v.osc2Detune = 5.0f;
                v.subLevel = 0.78f; v.subShape = 1;
                v.punchAmt = 11.0f; v.punchDecay = 22.0f; v.thumpAmt = 0.32f;
                v.fltType = 1; v.fltCutoff = 210.0f; v.fltReso = 0.52f; v.fltDrive = 0.44f;
                v.fltEnvAmt = 0.70f; v.fltDecay = 165.0f; v.fltSustain = 0.14f; v.silkTone = 0.38f;
                v.lowBoost = 0.52f; v.midPunch = 0.42f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.40f; v.satTone = 0.42f; v.satMix = 0.62f;
            }));

            list.push_back(makePreset("25. Midnight Lowrider", "MOOG / WEST", "Silky stereo-chorused West Coast Moog with locked mono sub", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 46.0f;
                v.osc1Wave = 2; v.osc1Level = 0.84f; v.analogDrift = 0.26f;
                v.osc2Wave = 4; v.osc2Detune = 10.0f; v.osc2Level = 0.58f;
                v.subLevel = 0.82f; v.subOct = 0; v.subShape = 0;
                v.fltCutoff = 350.0f; v.fltReso = 0.24f; v.fltDrive = 0.36f;
                v.fltEnvAmt = 0.46f; v.fltDecay = 320.0f; v.fltSustain = 0.34f; v.silkTone = 0.44f;
                v.lowBoost = 0.48f; v.midPunch = 0.26f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.34f; v.satTone = 0.46f; v.satMix = 0.55f;
                v.chorusOn = true; v.chorusRate = 0.52f; v.chorusDepth = 0.52f; v.chorusWarmth = 0.66f; v.chorusMix = 0.42f;
            }));

            list.push_back(makePreset("26. Studio 24dB Growl", "MOOG / WEST", "Driven ladder filter growl focused right in the 200-500Hz punch zone", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 16.0f;
                v.osc1Wave = 2; v.osc1Level = 0.90f;
                v.osc2Wave = 2; v.osc2Oct = 0; v.osc2Detune = -12.0f; v.osc2Level = 0.68f;
                v.subLevel = 0.80f; v.subShape = 2;
                v.punchAmt = 7.0f; v.punchDecay = 24.0f; v.thumpAmt = 0.36f;
                v.fltType = 0; v.fltCutoff = 320.0f; v.fltReso = 0.36f; v.fltDrive = 0.72f;
                v.fltEnvAmt = 0.56f; v.fltDecay = 240.0f; v.fltSustain = 0.30f; v.silkTone = 0.38f;
                v.lowBoost = 0.46f; v.midPunch = 0.64f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.52f; v.satTone = 0.44f; v.satMix = 0.70f;
            }));

            // ================================================================
            // CATEGORY 4: DARK & GRITTY / SATURATED (27 - 34)
            // ================================================================
            list.push_back(makePreset("27. Iron Fist Bass", "DARK & GRIT", "Hard parallel-distorted boom bap bass with zero upper fizz", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.55f; v.osc1Level = 0.88f;
                v.osc2Wave = 3; v.osc2Detune = 8.0f; v.osc2Level = 0.55f;
                v.subLevel = 0.86f; v.subShape = 2; v.punchAmt = 11.0f; v.punchDecay = 26.0f; v.thumpAmt = 0.52f;
                v.fltCutoff = 285.0f; v.fltReso = 0.22f; v.fltDrive = 0.62f; v.fltEnvAmt = 0.52f;
                v.silkTone = 0.32f; v.lowBoost = 0.52f; v.midPunch = 0.58f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.58f; v.satTone = 0.40f; v.satMix = 0.75f;
                v.distOn = true; v.distMode = 3; v.distDrive = 0.52f; v.distTone = 0.30f; v.distMix = 0.48f;
            }));

            list.push_back(makePreset("28. Overdriven Analog", "DARK & GRIT", "Thick warm bass overdrive pedal tone with dark cabinet smooth-off", [](PresetValues& v) {
                v.osc1Wave = 2; v.osc1Level = 0.86f;
                v.osc2Wave = 1; v.osc2Oct = 0; v.osc2Detune = 6.0f; v.osc2Level = 0.48f;
                v.subLevel = 0.84f; v.subShape = 0; v.punchAmt = 8.0f; v.punchDecay = 28.0f; v.thumpAmt = 0.35f;
                v.fltCutoff = 320.0f; v.fltReso = 0.20f; v.fltDrive = 0.56f; v.fltEnvAmt = 0.46f;
                v.silkTone = 0.34f; v.lowBoost = 0.50f; v.midPunch = 0.52f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.48f; v.satTone = 0.42f; v.satMix = 0.65f;
                v.distOn = true; v.distMode = 0; v.distDrive = 0.60f; v.distTone = 0.34f; v.distMix = 0.54f;
            }));

            list.push_back(makePreset("29. Lo-Fi SP-1200 Grit", "DARK & GRIT", "Classic 12-bit sampler crunch smoothed through warm ladder filter", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.34f; v.osc1Level = 0.90f; v.analogDrift = 0.28f;
                v.osc2Wave = 1; v.osc2Level = 0.42f; v.osc2Detune = -4.5f;
                v.subLevel = 0.80f; v.subShape = 1; v.punchAmt = 9.0f; v.punchDecay = 26.0f; v.thumpAmt = 0.55f;
                v.fltCutoff = 265.0f; v.fltReso = 0.18f; v.fltDrive = 0.46f; v.fltEnvAmt = 0.42f;
                v.silkTone = 0.24f; v.lowBoost = 0.48f; v.midPunch = 0.44f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.52f; v.satTone = 0.36f; v.satMix = 0.72f;
                v.distOn = true; v.distMode = 2; v.distDrive = 0.55f; v.distTone = 0.26f; v.distMix = 0.52f;
            }));

            list.push_back(makePreset("30. Street Anthem", "DARK & GRIT", "Hard-hitting hip hop anthem square-saw hybrid with monstrous weight", [](PresetValues& v) {
                v.osc1Wave = 3; v.osc1Shape = 0.30f; v.osc1Level = 0.88f;
                v.osc2Wave = 2; v.osc2Detune = 10.0f; v.osc2Level = 0.64f;
                v.subLevel = 0.90f; v.subShape = 2; v.punchAmt = 12.0f; v.punchDecay = 22.0f; v.thumpAmt = 0.48f;
                v.fltCutoff = 330.0f; v.fltReso = 0.24f; v.fltDrive = 0.64f; v.fltEnvAmt = 0.56f;
                v.silkTone = 0.36f; v.lowBoost = 0.56f; v.midPunch = 0.54f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.54f; v.satTone = 0.44f; v.satMix = 0.76f;
                v.distOn = true; v.distMode = 0; v.distDrive = 0.44f; v.distTone = 0.34f; v.distMix = 0.36f;
            }));

            list.push_back(makePreset("31. Warm Fuzz Monster", "DARK & GRIT", "Woolly dark analog fuzz with clean mono sub anchored below", [](PresetValues& v) {
                v.osc1Wave = 2; v.osc1Level = 0.84f;
                v.osc2Wave = 3; v.osc2Detune = -8.0f; v.osc2Level = 0.52f;
                v.subLevel = 0.92f; v.subShape = 0; v.punchAmt = 7.0f; v.punchDecay = 28.0f; v.thumpAmt = 0.34f;
                v.fltCutoff = 290.0f; v.fltReso = 0.22f; v.fltDrive = 0.50f; v.fltEnvAmt = 0.44f;
                v.silkTone = 0.28f; v.lowBoost = 0.56f; v.midPunch = 0.46f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.48f; v.satTone = 0.36f; v.satMix = 0.62f;
                v.distOn = true; v.distMode = 1; v.distDrive = 0.62f; v.distTone = 0.28f; v.distMix = 0.58f;
            }));

            list.push_back(makePreset("32. Industrial Boom", "DARK & GRIT", "Dark heavy fat-clipped underground bass with tight chest knock", [](PresetValues& v) {
                v.osc1Wave = 3; v.osc1Shape = 0.42f; v.osc1Level = 0.86f;
                v.osc2Wave = 5; v.osc2Oct = 0; v.osc2Detune = 12.0f; v.osc2Level = 0.54f;
                v.subLevel = 0.94f; v.subShape = 2; v.punchAmt = 14.0f; v.punchDecay = 24.0f; v.thumpAmt = 0.60f;
                v.fltType = 1; v.fltCutoff = 275.0f; v.fltReso = 0.28f; v.fltDrive = 0.68f; v.fltEnvAmt = 0.50f;
                v.silkTone = 0.30f; v.lowBoost = 0.58f; v.midPunch = 0.62f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.62f; v.satTone = 0.38f; v.satMix = 0.78f;
                v.distOn = true; v.distMode = 3; v.distDrive = 0.66f; v.distTone = 0.28f; v.distMix = 0.52f;
            }));

            list.push_back(makePreset("33. Tube Stack Bass", "DARK & GRIT", "Driven vintage tube bass amp cabinet warmth and fat harmonics", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.40f; v.osc1Level = 0.90f;
                v.osc2Wave = 1; v.osc2Level = 0.44f; v.osc2Detune = 5.0f;
                v.subLevel = 0.84f; v.subShape = 1; v.punchAmt = 6.0f; v.punchDecay = 28.0f; v.thumpAmt = 0.42f;
                v.fltType = 2; v.fltCutoff = 310.0f; v.fltReso = 0.16f; v.fltDrive = 0.52f; v.fltEnvAmt = 0.38f;
                v.silkTone = 0.32f; v.lowBoost = 0.54f; v.midPunch = 0.52f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.78f; v.satTone = 0.40f; v.satMix = 0.88f;
            }));

            list.push_back(makePreset("34. Alleyway Menace", "DARK & GRIT", "Slow-blooming ominous dark growl for eerie 90s boom bap loops", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 65.0f;
                v.osc1Wave = 2; v.osc1Level = 0.86f; v.analogDrift = 0.34f;
                v.osc2Wave = 3; v.osc2Oct = 0; v.osc2Detune = -14.0f; v.osc2Level = 0.62f;
                v.subLevel = 0.88f; v.subShape = 2; v.punchAmt = 2.0f; v.thumpAmt = 0.18f;
                v.fltCutoff = 225.0f; v.fltReso = 0.26f; v.fltDrive = 0.66f; v.fltEnvAmt = 0.42f;
                v.fltAttack = 38.0f; v.fltDecay = 520.0f; v.fltSustain = 0.32f; v.silkTone = 0.28f;
                v.lowBoost = 0.58f; v.midPunch = 0.50f;
                v.ampAttack = 14.0f; v.ampDecay = 700.0f; v.ampSustain = 0.85f; v.ampRelease = 220.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.64f; v.satTone = 0.34f; v.satMix = 0.80f;
                v.distOn = true; v.distMode = 1; v.distDrive = 0.38f; v.distTone = 0.24f; v.distMix = 0.34f;
            }));

            // ================================================================
            // CATEGORY 5: CHORUS & PHASER GROOVES (35 - 42)
            // ================================================================
            list.push_back(makePreset("35. Juno Velvet Bass", "CHORUS / PHASER", "Lush Juno BBD stereo chorus above 135Hz with rock-solid mono sub", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.48f; v.osc1Level = 0.86f;
                v.osc2Wave = 3; v.osc2Detune = 5.0f; v.osc2Level = 0.46f;
                v.subLevel = 0.84f; v.subShape = 0; v.punchAmt = 5.0f; v.punchDecay = 26.0f;
                v.fltCutoff = 380.0f; v.fltReso = 0.20f; v.fltDrive = 0.34f; v.fltEnvAmt = 0.46f;
                v.fltDecay = 260.0f; v.fltSustain = 0.32f; v.silkTone = 0.44f;
                v.lowBoost = 0.46f; v.midPunch = 0.26f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.34f; v.satTone = 0.48f; v.satMix = 0.55f;
                v.chorusOn = true; v.chorusRate = 0.58f; v.chorusDepth = 0.64f; v.chorusWarmth = 0.68f; v.chorusMix = 0.56f;
            }));

            list.push_back(makePreset("36. Phased Funk Boom", "CHORUS / PHASER", "Classic 4-stage Small Stone phaser sweep over punchy funk-bap bass", [](PresetValues& v) {
                v.osc1Wave = 2; v.osc1Level = 0.86f;
                v.osc2Wave = 3; v.osc2Detune = 7.0f; v.osc2Level = 0.52f;
                v.subLevel = 0.80f; v.subShape = 2; v.punchAmt = 7.0f; v.punchDecay = 24.0f; v.thumpAmt = 0.34f;
                v.fltCutoff = 440.0f; v.fltReso = 0.22f; v.fltDrive = 0.42f; v.fltEnvAmt = 0.50f;
                v.fltDecay = 240.0f; v.fltSustain = 0.36f; v.silkTone = 0.46f;
                v.lowBoost = 0.46f; v.midPunch = 0.36f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.40f; v.satTone = 0.48f; v.satMix = 0.58f;
                v.phaserOn = true; v.phaserStages = 0; v.phaserRate = 0.42f; v.phaserDepth = 0.68f;
                v.phaserFeedback = 0.48f; v.phaserCenter = 540.0f; v.phaserMix = 0.58f;
            }));

            list.push_back(makePreset("37. Liquid 90s Chorus", "CHORUS / PHASER", "Warm 90s Hip Hop / R&B stereo bass with velvety BBD swirl", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 36.0f;
                v.osc1Wave = 1; v.osc1Shape = 0.32f; v.osc1Level = 0.88f;
                v.osc2Wave = 5; v.osc2Level = 0.44f; v.osc2Detune = 6.0f;
                v.subLevel = 0.86f; v.subShape = 0; v.punchAmt = 4.0f; v.thumpAmt = 0.20f;
                v.fltType = 2; v.fltCutoff = 360.0f; v.fltReso = 0.16f; v.fltDrive = 0.30f; v.fltEnvAmt = 0.38f;
                v.silkTone = 0.40f; v.lowBoost = 0.48f; v.midPunch = 0.22f;
                v.ampAttack = 5.0f; v.ampDecay = 620.0f; v.ampSustain = 0.84f; v.ampRelease = 170.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.32f; v.satTone = 0.44f; v.satMix = 0.52f;
                v.chorusOn = true; v.chorusRate = 0.85f; v.chorusDepth = 0.72f; v.chorusWarmth = 0.72f; v.chorusMix = 0.62f;
            }));

            list.push_back(makePreset("38. Psychedelic Crate", "CHORUS / PHASER", "Deep 6-stage vintage optical phaser with dusty tape warmth", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.50f; v.osc1Level = 0.86f; v.analogDrift = 0.30f;
                v.osc2Wave = 2; v.osc2Detune = -8.0f; v.osc2Level = 0.50f;
                v.subLevel = 0.84f; v.subShape = 1;
                v.fltCutoff = 410.0f; v.fltReso = 0.24f; v.fltDrive = 0.44f; v.fltEnvAmt = 0.42f;
                v.fltSustain = 0.38f; v.silkTone = 0.40f; v.lowBoost = 0.48f; v.midPunch = 0.30f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.50f; v.satTone = 0.42f; v.satMix = 0.70f;
                v.phaserOn = true; v.phaserStages = 1; v.phaserRate = 0.26f; v.phaserDepth = 0.78f;
                v.phaserFeedback = 0.60f; v.phaserCenter = 620.0f; v.phaserMix = 0.64f;
            }));

            list.push_back(makePreset("39. Wide Sub Horizon", "CHORUS / PHASER", "Atmospheric boom bap stereo bass with anchored low sub", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 45.0f;
                v.osc1Wave = 2; v.osc1Level = 0.82f;
                v.osc2Wave = 2; v.osc2Detune = 16.0f; v.osc2Level = 0.64f;
                v.subLevel = 0.90f; v.subShape = 0;
                v.fltCutoff = 320.0f; v.fltReso = 0.18f; v.fltDrive = 0.38f; v.fltEnvAmt = 0.34f;
                v.fltSustain = 0.36f; v.silkTone = 0.38f; v.lowBoost = 0.54f; v.midPunch = 0.20f;
                v.ampAttack = 10.0f; v.ampDecay = 700.0f; v.ampSustain = 0.85f; v.ampRelease = 210.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.38f; v.satTone = 0.44f; v.satMix = 0.58f;
                v.chorusOn = true; v.chorusRate = 0.38f; v.chorusDepth = 0.75f; v.chorusWarmth = 0.70f; v.chorusMix = 0.60f;
            }));

            list.push_back(makePreset("40. Swirling Rhodes Low", "CHORUS / PHASER", "Warm electric-piano low end with hypnotic slow phaser motion", [](PresetValues& v) {
                v.playMode = 2; v.glideMs = 0.0f;
                v.osc1Wave = 5; v.osc1Shape = 0.30f; v.osc1Level = 0.88f; v.analogDrift = 0.20f;
                v.osc2Wave = 0; v.osc2Oct = 0; v.osc2Detune = 4.0f; v.osc2Level = 0.48f;
                v.subLevel = 0.70f; v.subOct = 2; v.subShape = 0; v.punchAmt = 2.0f; v.thumpAmt = 0.24f;
                v.fltType = 2; v.fltCutoff = 420.0f; v.fltReso = 0.14f; v.fltDrive = 0.24f; v.fltEnvAmt = 0.36f;
                v.silkTone = 0.40f; v.lowBoost = 0.40f; v.midPunch = 0.24f;
                v.ampAttack = 3.0f; v.ampDecay = 780.0f; v.ampSustain = 0.42f; v.ampRelease = 190.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.32f; v.satTone = 0.46f; v.satMix = 0.52f;
                v.phaserOn = true; v.phaserStages = 0; v.phaserRate = 0.34f; v.phaserDepth = 0.56f;
                v.phaserFeedback = 0.36f; v.phaserCenter = 480.0f; v.phaserMix = 0.50f;
            }));

            list.push_back(makePreset("41. Neo-Soul Pocket", "CHORUS / PHASER", "Round D'Angelo / Roots pocket bass with delicate warm chorus", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 26.0f;
                v.osc1Wave = 1; v.osc1Shape = 0.24f; v.osc1Level = 0.90f; v.analogDrift = 0.24f;
                v.osc2Wave = 0; v.osc2Level = 0.44f; v.osc2Detune = 3.5f;
                v.subLevel = 0.82f; v.subShape = 0; v.punchAmt = 4.5f; v.punchDecay = 28.0f; v.thumpAmt = 0.30f;
                v.fltCutoff = 290.0f; v.fltReso = 0.16f; v.fltDrive = 0.32f; v.fltEnvAmt = 0.34f;
                v.silkTone = 0.34f; v.lowBoost = 0.50f; v.midPunch = 0.28f;
                v.ampAttack = 4.0f; v.ampDecay = 540.0f; v.ampSustain = 0.72f; v.ampRelease = 145.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.36f; v.satTone = 0.42f; v.satMix = 0.58f;
                v.chorusOn = true; v.chorusRate = 0.44f; v.chorusDepth = 0.42f; v.chorusWarmth = 0.74f; v.chorusMix = 0.36f;
            }));

            list.push_back(makePreset("42. Dub Phased Sub", "CHORUS / PHASER", "Heavy dub-hop sub bass with warm resonant phaser & subtle chorus", [](PresetValues& v) {
                v.osc1Wave = 4; v.osc1Shape = 0.36f; v.osc1Level = 0.86f;
                v.osc2Wave = 1; v.osc2Level = 0.46f;
                v.subLevel = 0.94f; v.subShape = 2; v.punchAmt = 6.0f; v.punchDecay = 30.0f;
                v.fltCutoff = 320.0f; v.fltReso = 0.26f; v.fltDrive = 0.44f; v.fltEnvAmt = 0.40f;
                v.silkTone = 0.36f; v.lowBoost = 0.58f; v.midPunch = 0.34f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.46f; v.satTone = 0.40f; v.satMix = 0.68f;
                v.chorusOn = true; v.chorusRate = 0.35f; v.chorusDepth = 0.38f; v.chorusWarmth = 0.75f; v.chorusMix = 0.30f;
                v.phaserOn = true; v.phaserStages = 1; v.phaserRate = 0.22f; v.phaserDepth = 0.70f;
                v.phaserFeedback = 0.54f; v.phaserCenter = 450.0f; v.phaserMix = 0.55f;
            }));

            // ================================================================
            // CATEGORY 6: SAMPLED / ELECTRIC / RHODES VIBE (43 - 50)
            // ================================================================
            list.push_back(makePreset("43. Vintage P-Bass", "SAMPLED / E-BASS", "Flatwound muted Fender P-Bass vibe for classic 90s boom bap", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 12.0f;
                v.osc1Wave = 5; v.osc1Shape = 0.46f; v.osc1Level = 0.94f; v.analogDrift = 0.16f;
                v.osc2Wave = 1; v.osc2Level = 0.42f; v.osc2Detune = 3.0f;
                v.subLevel = 0.68f; v.subOct = 2; v.subShape = 1;
                v.punchAmt = 4.0f; v.punchDecay = 18.0f; v.thumpAmt = 0.58f;
                v.fltType = 2; v.fltCutoff = 260.0f; v.fltReso = 0.16f; v.fltDrive = 0.34f;
                v.fltEnvAmt = 0.48f; v.fltDecay = 210.0f; v.fltSustain = 0.18f; v.silkTone = 0.36f;
                v.lowBoost = 0.42f; v.midPunch = 0.48f;
                v.ampAttack = 2.0f; v.ampDecay = 540.0f; v.ampSustain = 0.42f; v.ampRelease = 110.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.42f; v.satTone = 0.44f; v.satMix = 0.62f;
            }));

            list.push_back(makePreset("44. Muted Finger Bass", "SAMPLED / E-BASS", "Short woody palm-muted thumb groove (ATCQ / De La Soul style)", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 8.0f;
                v.osc1Wave = 5; v.osc1Shape = 0.32f; v.osc1Level = 0.92f;
                v.osc2Wave = 1; v.osc2Level = 0.38f;
                v.subLevel = 0.72f; v.subOct = 2; v.subShape = 0;
                v.punchAmt = 6.5f; v.punchDecay = 16.0f; v.thumpAmt = 0.66f;
                v.fltCutoff = 215.0f; v.fltReso = 0.14f; v.fltDrive = 0.30f;
                v.fltEnvAmt = 0.44f; v.fltDecay = 125.0f; v.fltSustain = 0.08f; v.silkTone = 0.30f;
                v.lowBoost = 0.46f; v.midPunch = 0.44f;
                v.ampAttack = 1.5f; v.ampDecay = 260.0f; v.ampSustain = 0.14f; v.ampRelease = 70.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.38f; v.satTone = 0.40f; v.satMix = 0.60f;
            }));

            list.push_back(makePreset("45. Rhodes Left Hand", "SAMPLED / E-BASS", "Warm Rhodes Suitcase low register for jazz-rap chord-bass lines", [](PresetValues& v) {
                v.playMode = 2; v.glideMs = 0.0f;
                v.osc1Wave = 5; v.osc1Shape = 0.24f; v.osc1Level = 0.90f; v.analogDrift = 0.18f;
                v.osc2Wave = 0; v.osc2Level = 0.50f; v.osc2Detune = 3.0f;
                v.subLevel = 0.62f; v.subOct = 2; v.subShape = 0; v.punchAmt = 1.5f; v.thumpAmt = 0.24f;
                v.fltType = 2; v.fltCutoff = 360.0f; v.fltReso = 0.10f; v.fltDrive = 0.22f;
                v.fltEnvAmt = 0.32f; v.fltDecay = 320.0f; v.fltSustain = 0.15f; v.silkTone = 0.38f;
                v.lowBoost = 0.36f; v.midPunch = 0.24f;
                v.ampAttack = 2.5f; v.ampDecay = 820.0f; v.ampSustain = 0.35f; v.ampRelease = 175.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.30f; v.satTone = 0.45f; v.satMix = 0.50f;
            }));

            list.push_back(makePreset("46. Clavinet Low Funk", "SAMPLED / E-BASS", "Tight percussive low-register funk clav pluck without harsh highs", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 5.0f;
                v.osc1Wave = 3; v.osc1Shape = 0.62f; v.osc1Level = 0.88f;
                v.osc2Wave = 5; v.osc2Level = 0.45f; v.osc2Detune = 4.0f;
                v.subLevel = 0.66f; v.subOct = 0; v.subShape = 1;
                v.punchAmt = 8.0f; v.punchDecay = 14.0f; v.thumpAmt = 0.54f;
                v.fltCutoff = 260.0f; v.fltReso = 0.28f; v.fltDrive = 0.44f;
                v.fltEnvAmt = 0.66f; v.fltDecay = 130.0f; v.fltSustain = 0.10f; v.silkTone = 0.42f;
                v.lowBoost = 0.38f; v.midPunch = 0.56f;
                v.ampAttack = 0.8f; v.ampDecay = 280.0f; v.ampSustain = 0.22f; v.ampRelease = 70.0f;
                v.satOn = true; v.satMode = 2; v.satDrive = 0.46f; v.satTone = 0.46f; v.satMix = 0.64f;
            }));

            list.push_back(makePreset("47. Soul Record Bass", "SAMPLED / E-BASS", "Warm 70s Motown / Stax vinyl sample bass with console girth", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 20.0f;
                v.osc1Wave = 5; v.osc1Shape = 0.36f; v.osc1Level = 0.90f; v.analogDrift = 0.24f;
                v.osc2Wave = 1; v.osc2Level = 0.46f; v.osc2Detune = 4.0f;
                v.subLevel = 0.78f; v.subOct = 2; v.subShape = 1;
                v.punchAmt = 4.5f; v.punchDecay = 22.0f; v.thumpAmt = 0.46f;
                v.fltType = 2; v.fltCutoff = 250.0f; v.fltReso = 0.14f; v.fltDrive = 0.38f;
                v.fltEnvAmt = 0.36f; v.fltDecay = 220.0f; v.fltSustain = 0.20f; v.silkTone = 0.28f;
                v.lowBoost = 0.50f; v.midPunch = 0.42f;
                v.ampAttack = 3.0f; v.ampDecay = 520.0f; v.ampSustain = 0.58f; v.ampRelease = 125.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.50f; v.satTone = 0.36f; v.satMix = 0.72f;
            }));

            list.push_back(makePreset("48. Dusty Organ Sub", "SAMPLED / E-BASS", "Classic Hammond B3 low drawbar bass with subtle warm chorus", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 14.0f;
                v.osc1Wave = 0; v.osc1Level = 0.82f;
                v.osc2Wave = 5; v.osc2Oct = 0; v.osc2Detune = 4.0f; v.osc2Level = 0.72f;
                v.subLevel = 0.80f; v.subOct = 0; v.subShape = 0; v.punchAmt = 2.0f; v.thumpAmt = 0.28f;
                v.fltType = 2; v.fltCutoff = 340.0f; v.fltReso = 0.12f; v.fltDrive = 0.34f;
                v.fltEnvAmt = 0.20f; v.silkTone = 0.36f; v.lowBoost = 0.46f; v.midPunch = 0.30f;
                v.ampAttack = 4.0f; v.ampDecay = 400.0f; v.ampSustain = 0.90f; v.ampRelease = 100.0f;
                v.satOn = true; v.satMode = 1; v.satDrive = 0.44f; v.satTone = 0.44f; v.satMix = 0.64f;
                v.chorusOn = true; v.chorusRate = 0.75f; v.chorusDepth = 0.46f; v.chorusWarmth = 0.68f; v.chorusMix = 0.40f;
            }));

            list.push_back(makePreset("49. Upright Wood Thump", "SAMPLED / E-BASS", "Deep finger-plucked jazz acoustic double bass with warm cabinet body", [](PresetValues& v) {
                v.playMode = 0; v.glideMs = 18.0f;
                v.osc1Wave = 5; v.osc1Shape = 0.52f; v.osc1Level = 0.92f; v.analogDrift = 0.28f;
                v.osc2Wave = 0; v.osc2Oct = 0; v.osc2Level = 0.44f;
                v.subLevel = 0.74f; v.subOct = 2; v.subShape = 0;
                v.punchAmt = 7.0f; v.punchDecay = 20.0f; v.thumpAmt = 0.76f;
                v.fltType = 2; v.fltCutoff = 225.0f; v.fltReso = 0.16f; v.fltDrive = 0.28f;
                v.fltEnvAmt = 0.48f; v.fltDecay = 160.0f; v.fltSustain = 0.10f; v.silkTone = 0.30f;
                v.lowBoost = 0.46f; v.midPunch = 0.48f;
                v.ampAttack = 3.5f; v.ampDecay = 390.0f; v.ampSustain = 0.18f; v.ampRelease = 135.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.36f; v.satTone = 0.38f; v.satMix = 0.58f;
            }));

            list.push_back(makePreset("50. Cassette Bounce", "SAMPLED / E-BASS", "All-rounder hard-punching warm Boom Bap tape bass ready for any beat", [](PresetValues& v) {
                v.playMode = 1; v.glideMs = 22.0f;
                v.osc1Wave = 4; v.osc1Shape = 0.38f; v.osc1Level = 0.90f; v.analogDrift = 0.22f;
                v.osc2Wave = 1; v.osc2Detune = 5.5f; v.osc2Level = 0.44f;
                v.subLevel = 0.86f; v.subOct = 0; v.subShape = 2;
                v.punchAmt = 10.0f; v.punchDecay = 26.0f; v.thumpAmt = 0.45f;
                v.fltCutoff = 300.0f; v.fltReso = 0.20f; v.fltDrive = 0.48f;
                v.fltEnvAmt = 0.50f; v.fltDecay = 200.0f; v.fltSustain = 0.22f; v.silkTone = 0.36f;
                v.lowBoost = 0.52f; v.midPunch = 0.46f;
                v.ampAttack = 1.5f; v.ampDecay = 480.0f; v.ampSustain = 0.74f; v.ampRelease = 115.0f;
                v.satOn = true; v.satMode = 0; v.satDrive = 0.54f; v.satTone = 0.42f; v.satMix = 0.74f;
            }));

            return list;
        }();
        return presets;
    }
}
