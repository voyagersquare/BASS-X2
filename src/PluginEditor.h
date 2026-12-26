#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "ui/BlenderLookAndFeel.h"
#include "ui/OledDisplay.h"
#include "ui/StereoMeter.h"
#include <memory>

namespace BassX2
{
    class BassX2AudioProcessorEditor final : public juce::AudioProcessorEditor
    {
    public:
        static constexpr int kBaseWidth  = 1200;
        static constexpr int kBaseHeight = 720;

        explicit BassX2AudioProcessorEditor(BassX2AudioProcessor&);
        ~BassX2AudioProcessorEditor() override;

        void paint(juce::Graphics&) override;
        void resized() override;
        void refreshLiveTelemetry()
        {
            if (oledDisplay) oledDisplay->refreshNow();
            if (stereoMeter) stereoMeter->refreshNow();
        }

    private:
        BassX2AudioProcessor& processor;
        UI::BlenderLookAndFeel lnf;
        UI::BlenderAssets assets;

        std::unique_ptr<UI::OledDisplay> oledDisplay;
        std::unique_ptr<UI::StereoMeter> stereoMeter;

        // Header Performance
        std::unique_ptr<UI::HardwareSelector> playModeSel;
        std::unique_ptr<UI::HardwareSelector> pitchBendSel;
        std::unique_ptr<UI::FilmstripKnob>    glideKnob;

        // Bay 1: Oscillators & Sub
        std::unique_ptr<UI::HardwareSelector> osc1WaveSel, osc1OctSel;
        std::unique_ptr<UI::FilmstripKnob>    osc1SemiKnob, osc1ShapeKnob, osc1LevelKnob, driftKnob;

        std::unique_ptr<UI::HardwareSelector> osc2WaveSel, osc2OctSel;
        std::unique_ptr<UI::FilmstripKnob>    osc2DetuneKnob, osc2LevelKnob, thumpKnob;
        std::unique_ptr<UI::HardwareToggle>   osc2SyncToggle;

        std::unique_ptr<UI::HardwareSelector> subShapeSel, subOctSel;
        std::unique_ptr<UI::FilmstripKnob>    subLevelKnob, punchAmtKnob, punchDecayKnob;

        // Bay 2: Analog Ladder Filter & Warmth EQ
        std::unique_ptr<UI::HardwareSelector> fltTypeSel;
        std::unique_ptr<UI::HardwareToggle>   fltBassCompToggle;
        std::unique_ptr<UI::FilmstripKnob>    fltCutoffKnob, fltResoKnob, fltDriveKnob, silkToneKnob;
        std::unique_ptr<UI::FilmstripKnob>    fltEnvAmtKnob, fltKeytrackKnob, fltVelKnob, lowBoostKnob, midPunchKnob;

        // Bay 3: Envelopes & Mod LFO
        std::unique_ptr<UI::FilmstripKnob>    ampAtkKnob, ampDecKnob, ampSusKnob, ampRelKnob, ampVelKnob;
        std::unique_ptr<UI::FilmstripKnob>    fltAtkKnob, fltDecKnob, fltSusKnob, fltRelKnob;
        std::unique_ptr<UI::HardwareToggle>   envRetrigToggle;
        std::unique_ptr<UI::HardwareSelector> lfoWaveSel, lfoDestSel;
        std::unique_ptr<UI::FilmstripKnob>    lfoRateKnob, lfoDepthKnob;
        std::unique_ptr<UI::HardwareToggle>   lfoSyncToggle;

        // Bay 4: Saturation
        std::unique_ptr<UI::MpcPadButton>     satPad;
        std::unique_ptr<UI::HardwareSelector> satModeSel;
        std::unique_ptr<UI::FilmstripKnob>    satDriveKnob, satToneKnob, satMixKnob;

        // Bay 5: Distortion
        std::unique_ptr<UI::MpcPadButton>     distPad;
        std::unique_ptr<UI::HardwareSelector> distModeSel;
        std::unique_ptr<UI::FilmstripKnob>    distDriveKnob, distToneKnob, distMixKnob;

        // Bay 6: Chorus
        std::unique_ptr<UI::MpcPadButton>     chorusPad;
        std::unique_ptr<UI::FilmstripKnob>    chorusRateKnob, chorusDepthKnob, chorusWarmthKnob, chorusMixKnob;

        // Bay 7: Phaser
        std::unique_ptr<UI::MpcPadButton>     phaserPad;
        std::unique_ptr<UI::HardwareSelector> phaserStagesSel;
        std::unique_ptr<UI::FilmstripKnob>    phaserRateKnob, phaserDepthKnob, phaserFeedbackKnob, phaserCenterKnob, phaserMixKnob;

        // Bay 8: Master Output
        std::unique_ptr<UI::FilmstripKnob>    outputGainKnob, rumbleHpfKnob;
        std::unique_ptr<UI::HardwareToggle>   subMonoToggle, softLimitToggle;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BassX2AudioProcessorEditor)
    };
}
