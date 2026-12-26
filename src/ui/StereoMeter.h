#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../PluginProcessor.h"
#include "BlenderLookAndFeel.h"

namespace BassX2::UI
{
    // Segmented Hardware Stereo LED Bargraph Meter + Soft-Limiter Activity Indicator
    class StereoMeter final : public juce::Component, private juce::Timer
    {
    public:
        explicit StereoMeter(BassX2AudioProcessor& proc) : processor(proc)
        {
            startTimerHz(30);
        }

        ~StereoMeter() override { stopTimer(); }

        void refreshNow()
        {
            levelL = processor.getMeterLevelL();
            levelR = processor.getMeterLevelR();
            limLed = processor.getLimiterLed();
            repaint();
        }

        void paint(juce::Graphics& g) override
        {
            const auto b = getLocalBounds().toFloat().reduced(3.0f, 3.0f);
            g.setColour(juce::Colour(0xFF06080C));
            g.fillRoundedRectangle(b, 2.5f);

            const int numSegs = 12;
            const float topPad = 10.0f; // Room for LIM indicator
            const float meterH = b.getHeight() - topPad - 2.0f;
            const float segH = (meterH - static_cast<float>(numSegs - 1) * 1.4f) / static_cast<float>(numSegs);
            const float colW = (b.getWidth() - 7.0f) * 0.5f;

            // Limiter LED strip at top
            const bool limActive = limLed > 0.08f;
            g.setColour(limActive ? Palette::accentRed : juce::Colour(0xFF281715));
            g.fillRoundedRectangle(b.getX() + 3.0f, b.getY() + 2.0f, b.getWidth() - 6.0f, 5.5f, 1.5f);

            auto drawBar = [&](float x, float level) {
                const float db = juce::Decibels::gainToDecibels(std::max(1.0e-5f, level), -48.0f);
                const float norm = std::clamp((db + 48.0f) / 48.0f, 0.0f, 1.0f);
                const int lit = static_cast<int>(std::round(norm * static_cast<float>(numSegs)));

                for (int i = 0; i < numSegs; ++i)
                {
                    const float y = b.getBottom() - 2.0f - static_cast<float>(i + 1) * segH - static_cast<float>(i) * 1.4f;
                    juce::Colour c = juce::Colour(0xFF2EDB7C); // emerald
                    if (i >= 10)     c = Palette::accentRed;
                    else if (i >= 7) c = Palette::accentAmber;

                    const bool isLit = (i < lit);
                    g.setColour(isLit ? c : c.withAlpha(0.14f));
                    g.fillRoundedRectangle(x, y, colW, segH, 1.0f);
                }
            };

            drawBar(b.getX() + 2.5f, levelL);
            drawBar(b.getX() + 4.5f + colW, levelR);
        }

    private:
        void timerCallback() override
        {
            levelL = processor.getMeterLevelL();
            levelR = processor.getMeterLevelR();
            limLed = processor.getLimiterLed();
            repaint();
        }

        BassX2AudioProcessor& processor;
        float levelL = 0.0f;
        float levelR = 0.0f;
        float limLed = 0.0f;
    };
}
