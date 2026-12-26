#include "PluginEditor.h"

namespace BassX2
{
    BassX2AudioProcessorEditor::BassX2AudioProcessorEditor(BassX2AudioProcessor& p)
        : AudioProcessorEditor(&p), processor(p)
    {
        setLookAndFeel(&lnf);

        auto& apvts = processor.getAPVTS();

        oledDisplay = std::make_unique<UI::OledDisplay>(processor);
        addAndMakeVisible(*oledDisplay);

        stereoMeter = std::make_unique<UI::StereoMeter>(processor);
        addAndMakeVisible(*stereoMeter);

        auto statusFn = [this](const juce::String& msg) {
            if (oledDisplay) oledDisplay->setTransientStatus(msg);
        };

        auto makeHeroKnob = [&](const juce::String& label, const char* id, juce::Colour ring = UI::Palette::accentAmber) {
            auto k = std::make_unique<UI::FilmstripKnob>(label, apvts, id, assets.knobLarge, 61, ring, statusFn);
            addAndMakeVisible(*k);
            return k;
        };
        auto makeMedKnob = [&](const juce::String& label, const char* id, juce::Colour ring = UI::Palette::accentAmber) {
            auto k = std::make_unique<UI::FilmstripKnob>(label, apvts, id, assets.knobMedium, 61, ring, statusFn);
            addAndMakeVisible(*k);
            return k;
        };
        auto makeFxKnob = [&](const juce::String& label, const char* id, juce::Colour ring) {
            auto k = std::make_unique<UI::FilmstripKnob>(label, apvts, id, assets.knobFx, 61, ring, statusFn);
            addAndMakeVisible(*k);
            return k;
        };
        auto makeToggle = [&](const juce::String& label, const char* id, juce::Colour led = UI::Palette::accentAmber) {
            auto t = std::make_unique<UI::HardwareToggle>(label, apvts, id, assets.toggleOff, assets.toggleOn, led, statusFn);
            addAndMakeVisible(*t);
            return t;
        };
        auto makeSel = [&](const juce::String& label, const char* id, const juce::StringArray& items, bool isInt = false, int offset = 0) {
            auto s = std::make_unique<UI::HardwareSelector>(label, apvts, id, items, isInt, offset, statusFn);
            addAndMakeVisible(*s);
            return s;
        };

        // ---- HEADER PERFORMANCE ----
        playModeSel  = makeSel("PLAY MODE", ParamID::playMode,  { "MONO", "LEGATO", "POLY" });
        pitchBendSel = makeSel("BEND RNG",  ParamID::pitchBend, { "+/- 2 st", "+/- 5 st", "+/- 7 st", "+/- 12 st" });
        glideKnob    = makeMedKnob("GLIDE", ParamID::glideMs);

        // ---- BAY 1: OSCILLATORS & SUB ----
        osc1WaveSel   = makeSel("OSC 1 WAVE", ParamID::osc1Wave, { "Sine", "Triangle", "Sawtooth", "Square", "Warm Mix", "FM Wood" });
        osc1OctSel    = makeSel("OCTAVE",     ParamID::osc1Oct,  { "-2 Oct", "-1 Oct", "0 Oct", "+1 Oct", "+2 Oct" }, true, -2);
        osc1SemiKnob  = makeMedKnob("SEMI",  ParamID::osc1Semi);
        osc1ShapeKnob = makeMedKnob("SHAPE", ParamID::osc1Shape);
        osc1LevelKnob = makeMedKnob("LEVEL", ParamID::osc1Level);
        driftKnob     = makeMedKnob("DRIFT", ParamID::analogDrift);

        osc2WaveSel    = makeSel("OSC 2 WAVE", ParamID::osc2Wave, { "Sine", "Triangle", "Sawtooth", "Square", "Warm Mix", "Organ" });
        osc2OctSel     = makeSel("OCTAVE",     ParamID::osc2Oct,  { "-2 Oct", "-1 Oct", "0 Oct", "+1 Oct", "+2 Oct" }, true, -2);
        osc2DetuneKnob = makeMedKnob("DETUNE", ParamID::osc2Detune);
        osc2LevelKnob  = makeMedKnob("LEVEL",  ParamID::osc2Level);
        thumpKnob      = makeMedKnob("THUMP",  ParamID::thumpAmt);
        osc2SyncToggle = makeToggle("PHASE",   ParamID::osc2Sync);

        subShapeSel    = makeSel("SUB SHAPE", ParamID::subShape, { "Pure Sine", "Warm Tri", "Fat Sub" });
        subOctSel      = makeSel("SUB OCT",   ParamID::subOct,   { "-1 Oct", "-2 Oct", "0 Oct" });
        subLevelKnob   = makeHeroKnob("SUB LEVEL", ParamID::subLevel);
        punchAmtKnob   = makeMedKnob("PUNCH",      ParamID::punchAmt);
        punchDecayKnob = makeMedKnob("P.DECAY",    ParamID::punchDecay);

        // ---- BAY 2: ANALOG LADDER FILTER & WARMTH EQ ----
        fltTypeSel        = makeSel("FILTER SLOPE", ParamID::fltType, { "24dB Ladder", "18dB Acid", "12dB Warm" });
        fltBassCompToggle = makeToggle("BASS CMP",  ParamID::fltBassComp);
        fltCutoffKnob     = makeHeroKnob("CUTOFF",  ParamID::fltCutoff);
        fltResoKnob       = makeMedKnob("RESO",     ParamID::fltReso);
        fltDriveKnob      = makeMedKnob("DRIVE",    ParamID::fltDrive);
        silkToneKnob      = makeMedKnob("SILK",     ParamID::silkTone, UI::Palette::accentCopper);

        fltEnvAmtKnob   = makeMedKnob("ENV AMT",  ParamID::fltEnvAmt);
        fltKeytrackKnob = makeMedKnob("KEYTRK",   ParamID::fltKeytrack);
        fltVelKnob      = makeMedKnob("VEL FLT",  ParamID::fltVel);
        lowBoostKnob    = makeMedKnob("LOW WT",   ParamID::lowBoost, UI::Palette::accentCopper);
        midPunchKnob    = makeMedKnob("MID PNCH", ParamID::midPunch, UI::Palette::accentCopper);

        // ---- BAY 3: ENVELOPES & MOD LFO ----
        ampAtkKnob = makeMedKnob("A.ATK", ParamID::ampAttack);
        ampDecKnob = makeMedKnob("A.DEC", ParamID::ampDecay);
        ampSusKnob = makeMedKnob("A.SUS", ParamID::ampSustain);
        ampRelKnob = makeMedKnob("A.REL", ParamID::ampRelease);
        ampVelKnob = makeMedKnob("A.VEL", ParamID::ampVel);

        fltAtkKnob      = makeMedKnob("F.ATK", ParamID::fltAttack);
        fltDecKnob      = makeMedKnob("F.DEC", ParamID::fltDecay);
        fltSusKnob      = makeMedKnob("F.SUS", ParamID::fltSustain);
        fltRelKnob      = makeMedKnob("F.REL", ParamID::fltRelease);
        envRetrigToggle = makeToggle("RETRIG", ParamID::envRetrig);

        lfoWaveSel    = makeSel("LFO WAVE", ParamID::lfoWave, { "Sine", "Triangle", "Saw", "S&H" });
        lfoDestSel    = makeSel("TARGET",   ParamID::lfoDest, { "Filter", "Pitch", "Amp", "Shape" });
        lfoRateKnob   = makeMedKnob("RATE",  ParamID::lfoRate);
        lfoDepthKnob  = makeMedKnob("DEPTH", ParamID::lfoDepth);
        lfoSyncToggle = makeToggle("SYNC",   ParamID::lfoSync);

        // ---- BAY 4: SATURATION ----
        satPad = std::make_unique<UI::MpcPadButton>("SAT", apvts, ParamID::satOn, assets.padSatOff, assets.padSatOn, statusFn);
        addAndMakeVisible(*satPad);
        satModeSel   = makeSel("TYPE",  ParamID::satMode,  { "Tape", "Tube", "MPC Console" });
        satDriveKnob = makeFxKnob("DRIVE", ParamID::satDrive, UI::Palette::accentAmber);
        satToneKnob  = makeFxKnob("TONE",  ParamID::satTone,  UI::Palette::accentAmber);
        satMixKnob   = makeFxKnob("MIX",   ParamID::satMix,   UI::Palette::accentAmber);

        // ---- BAY 5: DISTORTION ----
        distPad = std::make_unique<UI::MpcPadButton>("DIST", apvts, ParamID::distOn, assets.padDistOff, assets.padDistOn, statusFn);
        addAndMakeVisible(*distPad);
        distModeSel   = makeSel("TYPE",  ParamID::distMode,  { "Overdrive", "Warm Fuzz", "Lo-Fi 12B", "Fat Clip" });
        distDriveKnob = makeFxKnob("DRIVE", ParamID::distDrive, UI::Palette::accentRed);
        distToneKnob  = makeFxKnob("TONE",  ParamID::distTone,  UI::Palette::accentRed);
        distMixKnob   = makeFxKnob("MIX",   ParamID::distMix,   UI::Palette::accentRed);

        // ---- BAY 6: CHORUS ----
        chorusPad = std::make_unique<UI::MpcPadButton>("CHORUS", apvts, ParamID::chorusOn, assets.padChorusOff, assets.padChorusOn, statusFn);
        addAndMakeVisible(*chorusPad);
        chorusRateKnob   = makeFxKnob("RATE",   ParamID::chorusRate,   UI::Palette::accentTeal);
        chorusDepthKnob  = makeFxKnob("DEPTH",  ParamID::chorusDepth,  UI::Palette::accentTeal);
        chorusWarmthKnob = makeFxKnob("WARMTH", ParamID::chorusWarmth, UI::Palette::accentTeal);
        chorusMixKnob    = makeFxKnob("MIX",    ParamID::chorusMix,    UI::Palette::accentTeal);

        // ---- BAY 7: PHASER ----
        phaserPad = std::make_unique<UI::MpcPadButton>("PHASER", apvts, ParamID::phaserOn, assets.padPhaserOff, assets.padPhaserOn, statusFn);
        addAndMakeVisible(*phaserPad);
        phaserStagesSel    = makeSel("STAGES", ParamID::phaserStages, { "4-Stage", "6-Stage" });
        phaserRateKnob     = makeFxKnob("RATE",     ParamID::phaserRate,     UI::Palette::accentViolet);
        phaserDepthKnob    = makeFxKnob("DEPTH",    ParamID::phaserDepth,    UI::Palette::accentViolet);
        phaserFeedbackKnob = makeFxKnob("FEEDBACK", ParamID::phaserFeedback, UI::Palette::accentViolet);
        phaserCenterKnob   = makeFxKnob("CENTER",   ParamID::phaserCenter,   UI::Palette::accentViolet);
        phaserMixKnob      = makeFxKnob("MIX",      ParamID::phaserMix,      UI::Palette::accentViolet);

        // ---- BAY 8: MASTER OUTPUT ----
        outputGainKnob  = makeHeroKnob("OUTPUT", ParamID::outputGain, UI::Palette::accentAmber);
        rumbleHpfKnob   = makeMedKnob("HPF",     ParamID::rumbleHpf,  UI::Palette::accentCopper);
        subMonoToggle   = makeToggle("SUB MONO", ParamID::subMono,    UI::Palette::accentAmber);
        softLimitToggle = makeToggle("LIMITER",  ParamID::softLimit,  UI::Palette::accentRed);

        setSize(kBaseWidth, kBaseHeight);
    }

    BassX2AudioProcessorEditor::~BassX2AudioProcessorEditor()
    {
        setLookAndFeel(nullptr);
    }

    void BassX2AudioProcessorEditor::paint(juce::Graphics& g)
    {
        // 1. Draw 2400x1440 @2x HiDPI Blender 3D hardware faceplate
        if (assets.bgPanel.isValid())
        {
            g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
            g.drawImage(assets.bgPanel, getLocalBounds().toFloat(), juce::RectanglePlacement::stretchToFit);
        }
        else
        {
            g.fillAll(juce::Colour(0xFF15171D));
        }

        // 2. Brand Emblem Typography (inside Left Brand Plate x=54..294, y=16..88)
        {
            // Power Amber LED indicator
            g.setColour(UI::Palette::accentAmber.withAlpha(0.32f));
            g.fillEllipse(66.0f, 34.0f, 14.0f, 14.0f);
            g.setColour(UI::Palette::accentAmber);
            g.fillEllipse(69.5f, 37.5f, 7.0f, 7.0f);

            // Embossed shadow + bright metallic "BASS-X2" title
            g.setFont(juce::Font(juce::FontOptions(28.0f, juce::Font::bold)));
            g.setColour(juce::Colours::black.withAlpha(0.75f));
            g.drawText("BASS-X2", 86, 26, 200, 32, juce::Justification::centredLeft);
            g.setColour(UI::Palette::textPrimary);
            g.drawText("BASS-X2", 85, 25, 200, 32, juce::Justification::centredLeft);

            // Warm gold accent subtitle
            g.setFont(juce::Font(juce::FontOptions(9.5f, juce::Font::bold)));
            g.setColour(UI::Palette::accentAmber.withAlpha(0.90f));
            g.drawText("BOOM BAP  /  HIP HOP ANALOG BASS", 68, 59, 218, 16, juce::Justification::centredLeft);
        }

        // 3. Crisp silkscreen module header titles inside each Blender 3D header band
        auto drawBayTitle = [&](int x, int y, int w, const juce::String& title, juce::Colour accent = UI::Palette::textPrimary) {
            g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
            g.setColour(juce::Colours::black.withAlpha(0.7f));
            g.drawText(title, x + 1, y + 1, w, 20, juce::Justification::centred);
            g.setColour(accent.withAlpha(0.92f));
            g.drawText(title, x, y, w, 20, juce::Justification::centred);
        };

        drawBayTitle(52,  110, 398, "OSCILLATORS  &  SUB ENGINE");
        drawBayTitle(472, 110, 328, "ANALOG LADDER FILTER  &  WARMTH");
        drawBayTitle(822, 110, 326, "ENVELOPES  &  MODULATION");

        drawBayTitle(52,   430, 220, "SATURATION",        UI::Palette::accentAmber);
        drawBayTitle(294,  430, 220, "DISTORTION",        UI::Palette::accentRed.interpolatedWith(UI::Palette::accentAmber, 0.35f));
        drawBayTitle(536,  430, 220, "BBD STEREO CHORUS", UI::Palette::accentTeal);
        drawBayTitle(778,  430, 220, "ANALOG PHASER",     UI::Palette::accentViolet);
        drawBayTitle(1020, 430, 128, "MASTER",            UI::Palette::textPrimary);

        // Subtle micro-group tags inside bays
        g.setFont(juce::Font(juce::FontOptions(9.0f, juce::Font::bold)));
        g.setColour(UI::Palette::accentAmber.withAlpha(0.68f));
        g.drawText("FILTER MOD",   478, 287, 188, 12, juce::Justification::centred);
        g.drawText("WARM BASS EQ", 668, 287, 126, 12, juce::Justification::centred);
        g.drawText("AMP ENVELOPE",    828, 134, 140, 11, juce::Justification::centredLeft);
        g.drawText("FILTER ENVELOPE", 828, 225, 140, 11, juce::Justification::centredLeft);

        // Bass-Safe badge inside Chorus Bay
        {
            const juce::Rectangle<float> badge(664.0f, 469.0f, 86.0f, 30.0f);
            g.setColour(juce::Colour(0xFF0C1216));
            g.fillRoundedRectangle(badge, 3.0f);
            g.setColour(UI::Palette::accentTeal.withAlpha(0.35f));
            g.drawRoundedRectangle(badge, 3.0f, 1.0f);
            g.setFont(juce::Font(juce::FontOptions(8.5f, juce::Font::bold)));
            g.setColour(UI::Palette::accentTeal.withAlpha(0.92f));
            g.drawFittedText("BASS SAFE\n>135 Hz", badge.toNearestInt().reduced(3, 2), juce::Justification::centred, 2);
        }

        // Zero-Delay Analog Ladder spec badge inside Filter Bay
        {
            const juce::Rectangle<float> spec(624.0f, 149.0f, 98.0f, 22.0f);
            g.setColour(juce::Colour(0xFF0E1015));
            g.fillRoundedRectangle(spec, 3.0f);
            g.setColour(UI::Palette::borderMetal);
            g.drawRoundedRectangle(spec, 3.0f, 1.0f);
            g.setFont(juce::Font(juce::FontOptions(8.5f, juce::Font::bold)));
            g.setColour(UI::Palette::textMuted);
            g.drawText("2x ZDF LADDER", spec.toNearestInt(), juce::Justification::centred);
        }
    }

    void BassX2AudioProcessorEditor::resized()
    {
        // ---- TOP HEADER ----
        oledDisplay->setBounds(312, 22, 556, 60);
        stereoMeter->setBounds(1096, 26, 38, 52);

        playModeSel->setBounds(894, 21, 96, 29);
        pitchBendSel->setBounds(894, 52, 96, 29);
        glideKnob->setBounds(1002, 20, 74, 64);

        // ---- BAY 1: OSCILLATORS & SUB (x=52..450, y=136..406) ----
        // Row 1A: OSC 1 (y=138..218)
        osc1WaveSel->setBounds(58, 140, 108, 34);
        osc1OctSel->setBounds(58,  178, 108, 34);
        osc1SemiKnob->setBounds(174,  140, 66, 76);
        osc1ShapeKnob->setBounds(242, 140, 66, 76);
        osc1LevelKnob->setBounds(310, 140, 66, 76);
        driftKnob->setBounds(378,     140, 66, 76);

        // Row 1B: OSC 2 (y=226..310)
        osc2WaveSel->setBounds(58, 230, 108, 34);
        osc2OctSel->setBounds(58,  268, 108, 34);
        osc2DetuneKnob->setBounds(174, 230, 66, 76);
        osc2LevelKnob->setBounds(242,  230, 66, 76);
        thumpKnob->setBounds(310,      230, 66, 76);
        osc2SyncToggle->setBounds(382, 234, 58, 68);

        // Row 1C: SUB & PUNCH (y=318..404)
        subShapeSel->setBounds(58, 322, 108, 34);
        subOctSel->setBounds(58,   360, 108, 34);
        subLevelKnob->setBounds(178,   318, 86, 86);
        punchAmtKnob->setBounds(276,   324, 78, 76);
        punchDecayKnob->setBounds(362, 324, 78, 76);

        // ---- BAY 2: ANALOG LADDER FILTER & WARMTH (x=472..800, y=136..406) ----
        fltTypeSel->setBounds(478, 138, 138, 33);
        fltBassCompToggle->setBounds(728, 134, 66, 56);

        fltCutoffKnob->setBounds(478, 184, 92, 92);
        fltResoKnob->setBounds(576,   194, 70, 78);
        fltDriveKnob->setBounds(650,  194, 70, 78);
        silkToneKnob->setBounds(724,  194, 70, 78);

        fltEnvAmtKnob->setBounds(476,   306, 64, 82);
        fltKeytrackKnob->setBounds(540, 306, 64, 82);
        fltVelKnob->setBounds(604,      306, 64, 82);
        lowBoostKnob->setBounds(668,    306, 64, 82);
        midPunchKnob->setBounds(732,    306, 64, 82);

        // ---- BAY 3: ENVELOPES & MOD LFO (x=822..1148, y=136..406) ----
        ampAtkKnob->setBounds(824,  147, 64, 70);
        ampDecKnob->setBounds(888,  147, 64, 70);
        ampSusKnob->setBounds(952,  147, 64, 70);
        ampRelKnob->setBounds(1016, 147, 64, 70);
        ampVelKnob->setBounds(1080, 147, 64, 70);

        fltAtkKnob->setBounds(824,  238, 64, 70);
        fltDecKnob->setBounds(888,  238, 64, 70);
        fltSusKnob->setBounds(952,  238, 64, 70);
        fltRelKnob->setBounds(1016, 238, 64, 70);
        envRetrigToggle->setBounds(1084, 240, 60, 66);

        lfoWaveSel->setBounds(828, 322, 92, 34);
        lfoDestSel->setBounds(828, 360, 92, 34);
        lfoRateKnob->setBounds(928,   324, 74, 76);
        lfoDepthKnob->setBounds(1006, 324, 74, 76);
        lfoSyncToggle->setBounds(1086, 328, 58, 68);

        // ---- BAY 4: SATURATION (x=52..272, y=458..690) ----
        satPad->setBounds(60, 462, 98, 44);
        satModeSel->setBounds(164, 466, 102, 36);
        satDriveKnob->setBounds(116, 514, 92, 86);
        satToneKnob->setBounds(68,   604, 82, 80);
        satMixKnob->setBounds(174,   604, 82, 80);

        // ---- BAY 5: DISTORTION (x=294..514, y=458..690) ----
        distPad->setBounds(302, 462, 98, 44);
        distModeSel->setBounds(406, 466, 102, 36);
        distDriveKnob->setBounds(358, 514, 92, 86);
        distToneKnob->setBounds(310,  604, 82, 80);
        distMixKnob->setBounds(416,   604, 82, 80);

        // ---- BAY 6: CHORUS (x=536..756, y=458..690) ----
        chorusPad->setBounds(544, 462, 112, 44);
        chorusRateKnob->setBounds(554,   516, 86, 80);
        chorusDepthKnob->setBounds(652,  516, 86, 80);
        chorusWarmthKnob->setBounds(554, 604, 86, 80);
        chorusMixKnob->setBounds(652,    604, 86, 80);

        // ---- BAY 7: PHASER (x=778..998, y=458..690) ----
        phaserPad->setBounds(786, 462, 106, 44);
        phaserStagesSel->setBounds(898, 466, 92, 36);
        phaserRateKnob->setBounds(802,     516, 82, 78);
        phaserDepthKnob->setBounds(896,    516, 82, 78);
        phaserFeedbackKnob->setBounds(784, 604, 68, 80);
        phaserCenterKnob->setBounds(856,   604, 68, 80);
        phaserMixKnob->setBounds(928,      604, 68, 80);

        // ---- BAY 8: MASTER OUTPUT (x=1020..1148, y=458..690) ----
        outputGainKnob->setBounds(1038, 462, 92, 90);
        rumbleHpfKnob->setBounds(1048,  556, 72, 66);
        subMonoToggle->setBounds(1022,  624, 60, 62);
        softLimitToggle->setBounds(1086, 624, 60, 62);
    }
}
