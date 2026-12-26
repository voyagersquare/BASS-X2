#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_dsp/juce_dsp.h>
#include "../src/PluginProcessor.h"
#include "../src/PluginEditor.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>

struct SpectralCheck
{
    float peak = 0.0f;
    float rms = 0.0f;
    float lowDb = -100.0f;   // 30..250 Hz (Sub & Bass Punch)
    float midDb = -100.0f;   // 250..1200 Hz (Body & Growl)
    float harshDb = -100.0f; // 3500..12000 Hz (Harshness / Fizz)
    bool  hasNaN = false;
};

static SpectralCheck analyzeBuffer(const juce::AudioBuffer<float>& buf, double sr)
{
    SpectralCheck res;
    const int n = buf.getNumSamples();
    const int chs = buf.getNumChannels();
    double sumSq = 0.0;

    std::vector<float> mono(static_cast<size_t>(n), 0.0f);
    for (int i = 0; i < n; ++i)
    {
        float m = 0.0f;
        for (int c = 0; c < chs; ++c)
        {
            const float v = buf.getSample(c, i);
            if (!std::isfinite(v)) res.hasNaN = true;
            res.peak = std::max(res.peak, std::abs(v));
            m += v;
        }
        m /= static_cast<float>(std::max(1, chs));
        mono[static_cast<size_t>(i)] = m;
        sumSq += static_cast<double>(m) * static_cast<double>(m);
    }
    res.rms = static_cast<float>(std::sqrt(sumSq / std::max(1, n)));

    // 4096-point windowed DFT across the steady punch window (samples 1024..5120)
    constexpr int fftOrder = 12;
    constexpr int fftSize = 1 << fftOrder;
    juce::dsp::FFT fft(fftOrder);
    std::vector<float> fftData(static_cast<size_t>(fftSize * 2), 0.0f);
    const int start = std::min(1024, std::max(0, n - fftSize));
    for (int i = 0; i < fftSize && (start + i) < n; ++i)
    {
        const float w = 0.5f - 0.5f * std::cos(2.0f * juce::MathConstants<float>::pi * static_cast<float>(i) / static_cast<float>(fftSize - 1));
        fftData[static_cast<size_t>(i)] = mono[static_cast<size_t>(start + i)] * w;
    }
    fft.performFrequencyOnlyForwardTransform(fftData.data());

    double lowE = 0.0, midE = 0.0, harshE = 0.0;
    const double binHz = sr / static_cast<double>(fftSize);
    for (int b = 1; b < fftSize / 2; ++b)
    {
        const double hz = b * binHz;
        const double mag2 = static_cast<double>(fftData[static_cast<size_t>(b)]) * static_cast<double>(fftData[static_cast<size_t>(b)]);
        if (hz >= 30.0 && hz < 250.0)        lowE += mag2;
        else if (hz >= 250.0 && hz < 1200.0) midE += mag2;
        else if (hz >= 3500.0 && hz < 12000.0) harshE += mag2;
    }

    auto toDb = [](double e) { return static_cast<float>(10.0 * std::log10(std::max(1.0e-12, e))); };
    res.lowDb   = toDb(lowE);
    res.midDb   = toDb(midE);
    res.harshDb = toDb(harshE);
    return res;
}

static void writeWavFile(const juce::File& file, const juce::AudioBuffer<float>& buf, double sr)
{
    file.deleteFile();
    juce::WavAudioFormat wav;
    std::unique_ptr<juce::OutputStream> stream(file.createOutputStream());
    if (stream != nullptr)
    {
        auto opts = juce::AudioFormatWriterOptions()
                        .withSampleRate(sr)
                        .withNumChannels(buf.getNumChannels())
                        .withBitsPerSample(24);
        if (auto writer = wav.createWriterFor(stream, opts))
            writer->writeFromAudioSampleBuffer(buf, 0, buf.getNumSamples());
    }
}

int main(int argc, char* argv[])
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    juce::File outDir = (argc > 1) ? juce::File(argv[1]) : juce::File::getCurrentWorkingDirectory().getChildFile("verify_out");
    outDir.createDirectory();

    BassX2::BassX2AudioProcessor proc;
    const double sr = 48000.0;
    const int blockSize = 256;
    proc.prepareToPlay(sr, blockSize);

    const int numPresets = proc.getNumPrograms();
    std::cout << "=== BASS-X2 Verification Suite ===" << std::endl;
    std::cout << "Factory presets count: " << numPresets << std::endl;
    if (numPresets != 50)
    {
        std::cerr << "FAIL: Expected exactly 50 presets, got " << numPresets << std::endl;
        return 1;
    }

    int failures = 0;
    int harshWarnings = 0;

    // Render and test ALL 50 presets
    const int renderSamples = static_cast<int>(sr * 1.2); // 1.2 seconds per preset
    const std::vector<int> exportIndices = { 0, 10, 18, 26, 35 }; // 5 signature demos

    for (int p = 0; p < numPresets; ++p)
    {
        proc.prepareToPlay(sr, blockSize);
        proc.loadFactoryPreset(p);

        juce::AudioBuffer<float> fullBuf(2, renderSamples);
        fullBuf.clear();

        // Play Boom Bap bass phrase: C2 (36) for 0.55s, then F1 (29) for 0.45s
        int pos = 0;
        while (pos < renderSamples)
        {
            const int todo = std::min(blockSize, renderSamples - pos);
            juce::AudioBuffer<float> chunk(2, todo);
            chunk.clear();
            juce::MidiBuffer midi;

            if (pos <= 0 && 0 < pos + todo)
                midi.addEvent(juce::MidiMessage::noteOn(1, 36, 0.92f), 0);
            const int note2Pos = static_cast<int>(sr * 0.55);
            if (pos <= note2Pos && note2Pos < pos + todo)
            {
                midi.addEvent(juce::MidiMessage::noteOff(1, 36), note2Pos - pos);
                midi.addEvent(juce::MidiMessage::noteOn(1, 41, 0.88f), note2Pos - pos);
            }
            const int offPos = static_cast<int>(sr * 1.00);
            if (pos <= offPos && offPos < pos + todo)
                midi.addEvent(juce::MidiMessage::noteOff(1, 41), offPos - pos);

            proc.processBlock(chunk, midi);
            for (int ch = 0; ch < 2; ++ch)
                fullBuf.copyFrom(ch, pos, chunk, ch, 0, todo);
            pos += todo;
        }

        const auto st = analyzeBuffer(fullBuf, sr);
        const float harshMarginDb = st.lowDb - st.harshDb; // Positive = warm & punchy, NOT harsh!

        bool ok = !st.hasNaN && st.peak > 0.12f && st.peak <= 1.05f && st.rms > 0.04f;
        if (!ok) ++failures;
        if (harshMarginDb < 20.0f) ++harshWarnings;

        std::cout << std::setw(2) << (p + 1) << "/50 "
                  << std::left << std::setw(26) << proc.getProgramName(p).toStdString()
                  << std::right << std::fixed << std::setprecision(2)
                  << " | Peak=" << st.peak
                  << " | RMS=" << st.rms
                  << " | Low-vs-Harsh=+" << std::setprecision(1) << harshMarginDb << " dB"
                  << (ok ? " [OK]" : " [FAIL]") << std::endl;

        if (std::find(exportIndices.begin(), exportIndices.end(), p) != exportIndices.end())
        {
            const auto safeName = proc.getProgramName(p).replaceCharacters(" .:/", "____") + ".wav";
            writeWavFile(outDir.getChildFile(safeName), fullBuf, sr);
        }
    }

    // ---- RENDER REAL JUCE PLUGIN UI SCREENSHOTS ----
    auto renderUiSnapshot = [&](int presetIndex, const juce::String& fileName, bool lightAllFx) {
        proc.prepareToPlay(sr, blockSize);
        proc.loadFactoryPreset(presetIndex);
        if (lightAllFx)
        {
            for (const char* id : { BassX2::ParamID::satOn, BassX2::ParamID::distOn,
                                    BassX2::ParamID::chorusOn, BassX2::ParamID::phaserOn })
            {
                if (auto* param = proc.getAPVTS().getParameter(id))
                    param->setValueNotifyingHost(1.0f);
            }
        }

        // Feed ~280ms of live Boom Bap bass audio so the OLED oscilloscope & Stereo VU meters look ALIVE!
        juce::AudioBuffer<float> liveChunk(2, 256);
        for (int blk = 0; blk < 52; ++blk)
        {
            liveChunk.clear();
            juce::MidiBuffer m;
            if (blk == 0) m.addEvent(juce::MidiMessage::noteOn(1, 38, 0.94f), 0);
            proc.processBlock(liveChunk, m);
        }

        auto ed = std::make_unique<BassX2::BassX2AudioProcessorEditor>(proc);
        ed->setSize(BassX2::BassX2AudioProcessorEditor::kBaseWidth,
                    BassX2::BassX2AudioProcessorEditor::kBaseHeight);
        ed->refreshLiveTelemetry();

        auto snapshot = ed->createComponentSnapshot(ed->getLocalBounds(), true, 1.0f);
        juce::PNGImageFormat png;
        const auto pngFile = outDir.getChildFile(fileName);
        pngFile.deleteFile();
        if (auto os = pngFile.createOutputStream())
            png.writeImageToStream(snapshot, *os);
        std::cout << "Saved UI screenshot: " << pngFile.getFullPathName() << std::endl;
    };

    renderUiSnapshot(0,  "ui_preset_01_boombap.png", false);
    renderUiSnapshot(35, "ui_all_fx_active.png",     true);

    std::cout << "=== Summary: Failures=" << failures
              << ", HarshWarnings(<20dB margin)=" << harshWarnings << " ===" << std::endl;
    return failures == 0 ? 0 : 1;
}
