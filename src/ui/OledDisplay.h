#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../PluginProcessor.h"
#include "BlenderLookAndFeel.h"

namespace BassX2::UI
{
    // Recessed Smoked-Glass OLED Screen: Categorized 50-Preset Browser + Audition Key + Live Oscilloscope
    class OledDisplay final : public juce::Component, private juce::Timer
    {
    public:
        explicit OledDisplay(BassX2AudioProcessor& proc)
            : processor(proc)
        {
            auto styleNavBtn = [](juce::TextButton& b) {
                b.setColour(juce::TextButton::buttonColourId,   juce::Colour(0xFF141922));
                b.setColour(juce::TextButton::buttonOnColourId, Palette::accentAmber);
                b.setColour(juce::TextButton::textColourOffId,  Palette::accentAmber);
                b.setColour(juce::TextButton::textColourOnId,   juce::Colour(0xFF101010));
            };

            styleNavBtn(prevBtn);
            styleNavBtn(nextBtn);
            styleNavBtn(auditionBtn);

            prevBtn.onClick = [this] { stepPreset(-1); };
            nextBtn.onClick = [this] { stepPreset(+1); };

            presetMenuBtn.setColour(juce::TextButton::buttonColourId,  juce::Colours::transparentBlack);
            presetMenuBtn.setColour(juce::TextButton::textColourOffId, Palette::textPrimary);
            presetMenuBtn.onClick = [this] { openPresetMenu(); };

            // Audition button plays a punchy C1/E1 Boom Bap bass test note while held!
            auditionBtn.onStateChange = [this] {
                const bool down = auditionBtn.isDown();
                if (down && !auditionActive)
                {
                    auditionActive = true;
                    processor.getKeyboardState().noteOn(1, 36, 0.90f); // C2 (65.4 Hz fundamental / 32.7 Hz sub)
                }
                else if (!down && auditionActive)
                {
                    auditionActive = false;
                    processor.getKeyboardState().noteOff(1, 36, 0.0f);
                }
            };

            addAndMakeVisible(prevBtn);
            addAndMakeVisible(nextBtn);
            addAndMakeVisible(presetMenuBtn);
            addAndMakeVisible(auditionBtn);

            refreshPresetHeader();
            startTimerHz(30);
        }

        ~OledDisplay() override
        {
            if (auditionActive)
                processor.getKeyboardState().noteOff(1, 36, 0.0f);
            stopTimer();
        }

        void refreshNow()
        {
            if (processor.getCurrentPresetIndex() != cachedIdx)
                refreshPresetHeader();
            processor.copyScopeData(scopeData);
            repaint();
        }

        void setTransientStatus(const juce::String& msg)
        {
            transientStatus = msg;
            statusHoldTicks = 45; // ~1.5 sec
            repaint();
        }

        void refreshPresetHeader()
        {
            const auto& presets = getFactoryPresets();
            const int idx = std::clamp(processor.getCurrentPresetIndex(), 0, static_cast<int>(presets.size()) - 1);
            cachedIdx = idx;
            cachedName = presets[static_cast<size_t>(idx)].name;
            cachedCategory = presets[static_cast<size_t>(idx)].category;
            cachedDesc = presets[static_cast<size_t>(idx)].description;
            repaint();
        }

        void resized() override
        {
            auto r = getLocalBounds().reduced(6, 5);
            // Right section = Live Oscilloscope (184px wide)
            scopeRect = r.removeFromRight(184);
            r.removeFromRight(8);

            // Audition button next to scope
            auto topRow = r.removeFromTop(28);
            prevBtn.setBounds(topRow.removeFromLeft(24).reduced(1, 2));
            nextBtn.setBounds(topRow.removeFromLeft(24).reduced(1, 2));
            topRow.removeFromLeft(5);
            auditionBtn.setBounds(topRow.removeFromRight(52).reduced(1, 2));
            topRow.removeFromRight(6);
            presetMenuBtn.setBounds(topRow);

            infoRect = r;
        }

        void paint(juce::Graphics& g) override
        {
            const auto b = getLocalBounds().toFloat();
            // Deep obsidian OLED glow background
            g.setColour(Palette::oledBg);
            g.fillRoundedRectangle(b, 4.0f);

            // Subtle inner amber OLED glass vignette border
            g.setColour(Palette::accentAmber.withAlpha(0.18f));
            g.drawRoundedRectangle(b.reduced(0.5f), 4.0f, 1.0f);

            // Preset Title inside clickable preset box
            const auto titleBox = presetMenuBtn.getBounds().toFloat();
            g.setColour(juce::Colour(0xFF0E131B));
            g.fillRoundedRectangle(titleBox, 3.0f);
            g.setColour(Palette::accentAmber.withAlpha(0.28f));
            g.drawRoundedRectangle(titleBox, 3.0f, 1.0f);

            g.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
            g.setColour(Palette::accentAmber);
            g.drawFittedText(cachedName, presetMenuBtn.getBounds().reduced(8, 1), juce::Justification::centredLeft, 1);

            // Small dropdown triangle on preset box right
            juce::Path tri;
            const float tx = titleBox.getRight() - 10.0f;
            const float ty = titleBox.getCentreY() - 2.0f;
            tri.addTriangle(tx - 3.5f, ty, tx + 3.5f, ty, tx, ty + 4.5f);
            g.setColour(Palette::accentAmber.withAlpha(0.85f));
            g.fillPath(tri);

            // Bottom info strip: Category pill + live status or preset description
            auto ir = infoRect.reduced(2, 2);
            auto catBadge = ir.removeFromLeft(94).reduced(0, 3);
            g.setColour(Palette::accentAmber.withAlpha(0.18f));
            g.fillRoundedRectangle(catBadge.toFloat(), 3.0f);
            g.setFont(juce::Font(juce::FontOptions(9.5f, juce::Font::bold)));
            g.setColour(Palette::accentAmber);
            g.drawFittedText(cachedCategory, catBadge, juce::Justification::centred, 1);

            ir.removeFromLeft(8);
            const bool showStatus = statusHoldTicks > 0 && transientStatus.isNotEmpty();
            g.setFont(juce::Font(juce::FontOptions(11.0f, showStatus ? juce::Font::bold : juce::Font::plain)));
            g.setColour(showStatus ? juce::Colour(0xFFFFD892) : Palette::textMuted);
            g.drawFittedText(showStatus ? transientStatus : cachedDesc, ir, juce::Justification::centredLeft, 1);

            // Live Mini Oscilloscope on right
            paintScope(g, scopeRect.toFloat());
        }

    private:
        void paintScope(juce::Graphics& g, juce::Rectangle<float> sr)
        {
            g.setColour(juce::Colour(0xFF04070A));
            g.fillRoundedRectangle(sr, 3.0f);
            g.setColour(Palette::accentAmber.withAlpha(0.20f));
            g.drawRoundedRectangle(sr, 3.0f, 1.0f);

            // Subtle scope reticle grid
            g.setColour(Palette::accentAmber.withAlpha(0.08f));
            g.drawHorizontalLine(static_cast<int>(sr.getCentreY()), sr.getX() + 2.0f, sr.getRight() - 2.0f);
            for (int gx = 1; gx < 4; ++gx)
            {
                const float x = sr.getX() + sr.getWidth() * (static_cast<float>(gx) / 4.0f);
                g.drawVerticalLine(static_cast<int>(x), sr.getY() + 2.0f, sr.getBottom() - 2.0f);
            }

            // Find rising zero-crossing trigger for rock-steady bass waveform display!
            int start = 0;
            for (int i = 1; i < BassX2AudioProcessor::kScopeSize / 2; ++i)
            {
                if (scopeData[static_cast<size_t>(i - 1)] <= 0.0f && scopeData[static_cast<size_t>(i)] > 0.0f)
                {
                    start = i;
                    break;
                }
            }

            const int drawPoints = 160;
            const float midY = sr.getCentreY();
            const float ampY = sr.getHeight() * 0.42f;

            juce::Path wave;
            for (int i = 0; i < drawPoints; ++i)
            {
                const float x = sr.getX() + 3.0f + (sr.getWidth() - 6.0f) * (static_cast<float>(i) / static_cast<float>(drawPoints - 1));
                const float s = std::clamp(scopeData[static_cast<size_t>((start + i) % BassX2AudioProcessor::kScopeSize)], -1.0f, 1.0f);
                const float y = midY - s * ampY;
                if (i == 0) wave.startNewSubPath(x, y);
                else        wave.lineTo(x, y);
            }

            // Soft amber phosphor glow + crisp core trace
            g.setColour(Palette::accentAmber.withAlpha(0.28f));
            g.strokePath(wave, juce::PathStrokeType(3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.setColour(juce::Colour(0xFFFFC864));
            g.strokePath(wave, juce::PathStrokeType(1.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            g.setFont(juce::Font(juce::FontOptions(8.0f, juce::Font::bold)));
            g.setColour(Palette::accentAmber.withAlpha(0.48f));
            g.drawText("SCOPE", sr.reduced(4, 2).toNearestInt(), juce::Justification::topRight);
        }

        void stepPreset(int delta)
        {
            const int n = processor.getNumPrograms();
            if (n <= 0) return;
            const int next = (processor.getCurrentPresetIndex() + delta + n) % n;
            processor.loadFactoryPreset(next);
            refreshPresetHeader();
            setTransientStatus("LOADED PRESET " + juce::String(next + 1) + " / " + juce::String(n));
        }

        void openPresetMenu()
        {
            const auto& presets = getFactoryPresets();
            const int current = processor.getCurrentPresetIndex();

            juce::PopupMenu root;
            juce::StringArray cats;
            for (const auto& pr : presets)
                if (!cats.contains(pr.category))
                    cats.add(pr.category);

            for (const auto& cat : cats)
            {
                juce::PopupMenu sub;
                for (int i = 0; i < static_cast<int>(presets.size()); ++i)
                {
                    if (presets[static_cast<size_t>(i)].category == cat)
                        sub.addItem(i + 1, presets[static_cast<size_t>(i)].name, true, i == current);
                }
                root.addSubMenu(cat, sub);
            }

            root.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&presetMenuBtn),
                [this](int chosenId) {
                    if (chosenId > 0)
                    {
                        processor.loadFactoryPreset(chosenId - 1);
                        refreshPresetHeader();
                        setTransientStatus("LOADED: " + cachedName);
                    }
                });
        }

        void timerCallback() override
        {
            if (processor.getCurrentPresetIndex() != cachedIdx)
                refreshPresetHeader();

            if (statusHoldTicks > 0)
                --statusHoldTicks;

            processor.copyScopeData(scopeData);
            repaint();
        }

        BassX2AudioProcessor& processor;
        juce::TextButton prevBtn { "<" };
        juce::TextButton nextBtn { ">" };
        juce::TextButton presetMenuBtn { "" };
        juce::TextButton auditionBtn { "PLAY" };

        juce::Rectangle<int> scopeRect;
        juce::Rectangle<int> infoRect;

        int cachedIdx = -1;
        juce::String cachedName;
        juce::String cachedCategory;
        juce::String cachedDesc;
        juce::String transientStatus;
        int statusHoldTicks = 0;
        bool auditionActive = false;

        std::array<float, BassX2AudioProcessor::kScopeSize> scopeData {};
    };
}
