#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "BinaryData.h"
#include <functional>

namespace BassX2::UI
{
    namespace Palette
    {
        inline const juce::Colour textPrimary   { 0xFFEDE6DA };
        inline const juce::Colour textMuted     { 0xFF9F9A92 };
        inline const juce::Colour accentAmber   { 0xFFFFA52C };
        inline const juce::Colour accentCopper  { 0xFFE38B3A };
        inline const juce::Colour accentTeal    { 0xFF2EDBD0 };
        inline const juce::Colour accentViolet  { 0xFFC86BFF };
        inline const juce::Colour accentRed     { 0xFFFF4930 };
        inline const juce::Colour oledBg        { 0xFF070A0E };
        inline const juce::Colour darkSurface   { 0xFF14171D };
        inline const juce::Colour borderMetal   { 0xFF343A46 };
    }

    // Shared cached Blender PNG images (decoded once per plugin instance)
    struct BlenderAssets
    {
        juce::Image bgPanel;
        juce::Image knobLarge;
        juce::Image knobMedium;
        juce::Image knobFx;
        juce::Image toggleOff;
        juce::Image toggleOn;
        juce::Image padSatOff, padSatOn;
        juce::Image padDistOff, padDistOn;
        juce::Image padChorusOff, padChorusOn;
        juce::Image padPhaserOff, padPhaserOn;

        BlenderAssets()
        {
            auto load = [](const char* data, int size) {
                return juce::ImageCache::getFromMemory(data, size);
            };
            bgPanel      = load(BassX2Assets::bg_panel_png,          BassX2Assets::bg_panel_pngSize);
            knobLarge    = load(BassX2Assets::knob_large_strip_png,  BassX2Assets::knob_large_strip_pngSize);
            knobMedium   = load(BassX2Assets::knob_medium_strip_png, BassX2Assets::knob_medium_strip_pngSize);
            knobFx       = load(BassX2Assets::knob_fx_strip_png,     BassX2Assets::knob_fx_strip_pngSize);
            toggleOff    = load(BassX2Assets::toggle_off_png,        BassX2Assets::toggle_off_pngSize);
            toggleOn     = load(BassX2Assets::toggle_on_png,         BassX2Assets::toggle_on_pngSize);
            padSatOff    = load(BassX2Assets::pad_sat_off_png,       BassX2Assets::pad_sat_off_pngSize);
            padSatOn     = load(BassX2Assets::pad_sat_on_png,        BassX2Assets::pad_sat_on_pngSize);
            padDistOff   = load(BassX2Assets::pad_dist_off_png,      BassX2Assets::pad_dist_off_pngSize);
            padDistOn    = load(BassX2Assets::pad_dist_on_png,       BassX2Assets::pad_dist_on_pngSize);
            padChorusOff = load(BassX2Assets::pad_chorus_off_png,    BassX2Assets::pad_chorus_off_pngSize);
            padChorusOn  = load(BassX2Assets::pad_chorus_on_png,     BassX2Assets::pad_chorus_on_pngSize);
            padPhaserOff = load(BassX2Assets::pad_phaser_off_png,    BassX2Assets::pad_phaser_off_pngSize);
            padPhaserOn  = load(BassX2Assets::pad_phaser_on_png,     BassX2Assets::pad_phaser_on_pngSize);
        }
    };

    class BlenderLookAndFeel final : public juce::LookAndFeel_V4
    {
    public:
        BlenderLookAndFeel()
        {
            setColour(juce::ComboBox::backgroundColourId, Palette::darkSurface);
            setColour(juce::ComboBox::outlineColourId,    Palette::borderMetal);
            setColour(juce::ComboBox::textColourId,       Palette::textPrimary);
            setColour(juce::ComboBox::arrowColourId,      Palette::accentAmber);

            setColour(juce::PopupMenu::backgroundColourId,            juce::Colour(0xFF13161C));
            setColour(juce::PopupMenu::textColourId,                  Palette::textPrimary);
            setColour(juce::PopupMenu::highlightedBackgroundColourId, Palette::accentAmber.withAlpha(0.24f));
            setColour(juce::PopupMenu::highlightedTextColourId,       juce::Colours::white);
            setColour(juce::PopupMenu::headerTextColourId,            Palette::accentAmber);
        }

        void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                          int /*buttonX*/, int /*buttonY*/, int /*buttonW*/, int /*buttonH*/,
                          juce::ComboBox& box) override
        {
            auto r = juce::Rectangle<float>(0.5f, 0.5f, static_cast<float>(width) - 1.0f, static_cast<float>(height) - 1.0f);
            g.setColour(juce::Colour(0xFF0E1015));
            g.fillRoundedRectangle(r, 3.5f);

            g.setColour(isButtonDown ? Palette::accentAmber : Palette::borderMetal);
            g.drawRoundedRectangle(r, 3.5f, 1.0f);

            // Subtle inner recessed top shadow
            g.setColour(juce::Colours::black.withAlpha(0.45f));
            g.drawHorizontalLine(1, 3.0f, static_cast<float>(width) - 3.0f);

            // Crisp small downward arrow on right
            juce::Path arrow;
            const float ax = static_cast<float>(width) - 11.0f;
            const float ay = static_cast<float>(height) * 0.5f - 1.5f;
            arrow.addTriangle(ax - 3.5f, ay, ax + 3.5f, ay, ax, ay + 4.5f);
            g.setColour(box.isEnabled() ? Palette::accentAmber.withAlpha(0.88f) : Palette::textMuted);
            g.fillPath(arrow);
        }

        juce::Font getComboBoxFont(juce::ComboBox&) override
        {
            return juce::Font(juce::FontOptions(11.0f, juce::Font::bold));
        }

        void positionComboBoxText(juce::ComboBox& box, juce::Label& label) override
        {
            label.setBounds(5, 1, box.getWidth() - 18, box.getHeight() - 2);
            label.setFont(getComboBoxFont(box));
        }
    };

    // 3D Blender-rendered filmstrip rotary knob with calibrated LED ring & crisp hardware label
    class FilmstripKnob final : public juce::Component
    {
    public:
        enum class Style { LargeHero, Medium, FxAccent };

        FilmstripKnob(const juce::String& labelText,
                      juce::AudioProcessorValueTreeState& apvts,
                      const juce::String& paramId,
                      const juce::Image& filmstrip,
                      int numFrames,
                      juce::Colour ringColour,
                      std::function<void(const juce::String&)> onStatusMsg = nullptr)
            : title(labelText),
              strip(filmstrip),
              frameCount(std::max(1, numFrames)),
              accent(ringColour),
              statusCb(std::move(onStatusMsg)),
              param(apvts.getParameter(paramId))
        {
            slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
            slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.25f,
                                       juce::MathConstants<float>::pi * 2.75f, true);
            slider.setMouseDragSensitivity(145);
            slider.setAlpha(0.0f); // Invisible interaction layer; we paint 3D filmstrip ourselves!
            slider.onValueChange = [this] {
                repaint();
                if (statusCb && (slider.isMouseButtonDown() || slider.isMouseOver()))
                    notifyStatus();
            };
            slider.onDragStart = [this] { isHoverOrDrag = true; notifyStatus(); repaint(); };
            slider.onDragEnd   = [this] { isHoverOrDrag = false; repaint(); };
            addAndMakeVisible(slider);

            attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramId, slider);
            setRepaintsOnMouseActivity(true);
        }

        void resized() override
        {
            slider.setBounds(getLocalBounds());
        }

        void paint(juce::Graphics& g) override
        {
            const auto bounds = getLocalBounds().toFloat();
            const float labelH = 14.0f;
            const float knobAreaH = std::max(24.0f, bounds.getHeight() - labelH);
            const float knobSide = std::min(bounds.getWidth() - 4.0f, knobAreaH);
            const float cx = bounds.getCentreX();
            const float cy = knobAreaH * 0.5f + 1.0f;

            const float norm = static_cast<float>(slider.valueToProportionOfLength(slider.getValue()));

            // Subtle machined scale arc aligned tightly around the 3D Blender knob skirt
            const float arcCx = cx - knobSide * 0.025f;
            const float arcCy = cy - knobSide * 0.025f;
            const float arcR = knobSide * 0.445f;
            const float startAng = juce::MathConstants<float>::pi * 1.25f;
            const float endAng   = juce::MathConstants<float>::pi * 2.75f;
            const float valAng   = startAng + norm * (endAng - startAng);

            juce::Path trackArc;
            trackArc.addCentredArc(arcCx, arcCy, arcR, arcR, 0.0f, startAng, endAng, true);
            g.setColour(juce::Colour(0xFF2A2E38));
            g.strokePath(trackArc, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            juce::Path activeArc;
            activeArc.addCentredArc(arcCx, arcCy, arcR, arcR, 0.0f, startAng, valAng, true);
            g.setColour(accent.withAlpha(isHoverOrDrag ? 1.0f : 0.86f));
            g.strokePath(activeArc, juce::PathStrokeType(2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            // Draw exact frame from 3D Blender filmstrip
            if (strip.isValid())
            {
                const int frameW = strip.getWidth();
                const int frameH = strip.getHeight() / frameCount;
                const int frameIdx = std::clamp(static_cast<int>(std::lround(norm * static_cast<float>(frameCount - 1))),
                                                0, frameCount - 1);
                const float drawSize = knobSide * 0.94f;
                const auto dst = juce::Rectangle<float>(cx - drawSize * 0.5f, cy - drawSize * 0.5f, drawSize, drawSize);
                g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
                g.drawImage(strip,
                            static_cast<int>(std::lround(dst.getX())),
                            static_cast<int>(std::lround(dst.getY())),
                            static_cast<int>(std::lround(dst.getWidth())),
                            static_cast<int>(std::lround(dst.getHeight())),
                            0, frameIdx * frameH, frameW, frameH);
            }

            // Crisp hardware silk-screen label below knob
            auto labelRect = juce::Rectangle<float>(0.0f, bounds.getHeight() - labelH, bounds.getWidth(), labelH);
            g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
            g.setColour(isHoverOrDrag ? accent : Palette::textPrimary.withAlpha(0.88f));
            g.drawFittedText(title, labelRect.toNearestInt(), juce::Justification::centred, 1);
        }

    private:
        void notifyStatus()
        {
            if (!statusCb || param == nullptr) return;
            const auto valStr = param->getCurrentValueAsText();
            const auto unit = param->getLabel();
            juce::String txt = title.toUpperCase() + ": " + valStr;
            if (unit.isNotEmpty() && !valStr.endsWithIgnoreCase(unit))
                txt += " " + unit;
            statusCb(txt);
        }

        juce::String title;
        juce::Image strip;
        int frameCount = 61;
        juce::Colour accent;
        std::function<void(const juce::String&)> statusCb;
        juce::RangedAudioParameter* param = nullptr;
        juce::Slider slider;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
        bool isHoverOrDrag = false;
    };

    // 3D Chrome Bat-Handle Hardware Toggle Switch
    class HardwareToggle final : public juce::Component
    {
    public:
        HardwareToggle(const juce::String& labelText,
                       juce::AudioProcessorValueTreeState& apvts,
                       const juce::String& paramId,
                       const juce::Image& imgOff,
                       const juce::Image& imgOn,
                       juce::Colour ledCol = Palette::accentAmber,
                       std::function<void(const juce::String&)> onStatusMsg = nullptr)
            : title(labelText), offImg(imgOff), onImg(imgOn), led(ledCol), statusCb(std::move(onStatusMsg))
        {
            btn.setClickingTogglesState(true);
            btn.setAlpha(0.0f);
            btn.onClick = [this] {
                repaint();
                if (statusCb && btn.isMouseOverOrDragging())
                    statusCb(title.toUpperCase() + ": " + (btn.getToggleState() ? "ON" : "OFF"));
            };
            addAndMakeVisible(btn);
            attachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, btn);
        }

        void resized() override { btn.setBounds(getLocalBounds()); }

        void paint(juce::Graphics& g) override
        {
            const auto b = getLocalBounds().toFloat();
            const bool on = btn.getToggleState();
            const auto& img = on ? onImg : offImg;

            // Tiny hardware status LED above switch
            const float ledR = 3.0f;
            const float ledX = b.getCentreX();
            const float ledY = 5.0f;
            if (on)
            {
                g.setColour(led.withAlpha(0.32f));
                g.fillEllipse(ledX - ledR * 2.1f, ledY - ledR * 2.1f, ledR * 4.2f, ledR * 4.2f);
            }
            g.setColour(on ? led : juce::Colour(0xFF2A2D34));
            g.fillEllipse(ledX - ledR, ledY - ledR, ledR * 2.0f, ledR * 2.0f);

            const float labelH = 13.0f;
            const float availH = std::max(18.0f, b.getHeight() - labelH - 9.0f);
            const float drawH = availH;
            const float drawW = drawH * (64.0f / 96.0f);
            if (img.isValid())
            {
                g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
                g.drawImage(img, juce::Rectangle<float>(b.getCentreX() - drawW * 0.5f, 9.0f, drawW, drawH));
            }

            g.setFont(juce::Font(juce::FontOptions(9.5f, juce::Font::bold)));
            g.setColour(on ? Palette::textPrimary : Palette::textMuted);
            g.drawFittedText(title, juce::Rectangle<int>(0, getHeight() - static_cast<int>(labelH), getWidth(), static_cast<int>(labelH)),
                             juce::Justification::centred, 1);
        }

    private:
        juce::String title;
        juce::Image offImg, onImg;
        juce::Colour led;
        std::function<void(const juce::String&)> statusCb;
        juce::ToggleButton btn;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment;
    };

    // 3D MPC-style Backlit Translucent Rubber Pad Button for FX Module Enable/Bypass
    class MpcPadButton final : public juce::Component
    {
    public:
        MpcPadButton(const juce::String& padLabel,
                     juce::AudioProcessorValueTreeState& apvts,
                     const juce::String& paramId,
                     const juce::Image& imgOff,
                     const juce::Image& imgOn,
                     std::function<void(const juce::String&)> onStatusMsg = nullptr)
            : label(padLabel), offImg(imgOff), onImg(imgOn), statusCb(std::move(onStatusMsg))
        {
            btn.setClickingTogglesState(true);
            btn.setAlpha(0.0f);
            btn.onClick = [this] {
                repaint();
                if (statusCb && btn.isMouseOverOrDragging())
                    statusCb(label + " FX: " + (btn.getToggleState() ? "ACTIVE" : "BYPASSED"));
            };
            addAndMakeVisible(btn);
            attachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, btn);
        }

        void resized() override { btn.setBounds(getLocalBounds()); }

        void paint(juce::Graphics& g) override
        {
            const bool on = btn.getToggleState();
            const auto& img = on ? onImg : offImg;
            if (img.isValid())
            {
                g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
                g.drawImage(img, getLocalBounds().toFloat(), juce::RectanglePlacement::stretchToFit);
            }

            g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
            g.setColour(on ? juce::Colour(0xFF14110D) : Palette::textMuted.withAlpha(0.92f));
            g.drawFittedText(on ? (label + " ON") : (label + " OFF"),
                             getLocalBounds().reduced(6, 2), juce::Justification::centred, 1);
        }

    private:
        juce::String label;
        juce::Image offImg, onImg;
        std::function<void(const juce::String&)> statusCb;
        juce::ToggleButton btn;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment;
    };

    // Compact dark hardware dropdown bound to APVTS Choice or Int parameter
    class HardwareSelector final : public juce::Component
    {
    public:
        HardwareSelector(const juce::String& caption,
                         juce::AudioProcessorValueTreeState& apvts,
                         const juce::String& paramId,
                         const juce::StringArray& items,
                         bool isIntParam = false,
                         int intOffset = 0,
                         std::function<void(const juce::String&)> onStatusMsg = nullptr)
            : label(caption), intMode(isIntParam), offset(intOffset), statusCb(std::move(onStatusMsg)),
              param(apvts.getParameter(paramId))
        {
            for (int i = 0; i < items.size(); ++i)
                combo.addItem(items[i], i + 1);

            if (!intMode)
            {
                choiceAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, paramId, combo);
            }
            else
            {
                if (param != nullptr)
                {
                    const int cur = static_cast<int>(std::lround(param->convertFrom0to1(param->getValue())));
                    combo.setSelectedId(cur - offset + 1, juce::dontSendNotification);
                }
                combo.onChange = [this] {
                    if (param != nullptr)
                    {
                        const int val = (combo.getSelectedId() - 1) + offset;
                        param->setValueNotifyingHost(param->convertTo0to1(static_cast<float>(val)));
                    }
                    if (statusCb)
                        statusCb(label.toUpperCase() + ": " + combo.getText());
                };
                // Sync when preset changes
                paramListener = std::make_unique<juce::ParameterAttachment>(*param, [this](float newVal) {
                    const int id = static_cast<int>(std::lround(newVal)) - offset + 1;
                    combo.setSelectedId(id, juce::dontSendNotification);
                });
            }

            if (!intMode)
            {
                combo.onChange = [this] {
                    if (statusCb && combo.isMouseOverOrDragging(true))
                        statusCb(label.toUpperCase() + ": " + combo.getText());
                };
            }

            addAndMakeVisible(combo);
        }

        void resized() override
        {
            const int capH = label.isEmpty() ? 0 : 12;
            combo.setBounds(0, capH, getWidth(), std::max(18, getHeight() - capH));
        }

        void paint(juce::Graphics& g) override
        {
            if (label.isNotEmpty())
            {
                g.setFont(juce::Font(juce::FontOptions(9.0f, juce::Font::bold)));
                g.setColour(Palette::textMuted);
                g.drawFittedText(label, 0, 0, getWidth(), 11, juce::Justification::centredLeft, 1);
            }
        }

    private:
        juce::String label;
        bool intMode = false;
        int offset = 0;
        std::function<void(const juce::String&)> statusCb;
        juce::RangedAudioParameter* param = nullptr;
        juce::ComboBox combo;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> choiceAttachment;
        std::unique_ptr<juce::ParameterAttachment> paramListener;
    };
}
