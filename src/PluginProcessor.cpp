#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace BassX2
{
    static float loadF(const std::atomic<float>* p, float fallback = 0.0f) noexcept
    {
        return p != nullptr ? p->load(std::memory_order_relaxed) : fallback;
    }

    BassX2AudioProcessor::BassX2AudioProcessor()
        : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
          apvts(*this, nullptr, "BASS_X2_STATE", createParameterLayout())
    {
        bindRawParams();
        loadFactoryPreset(0);
    }

    void BassX2AudioProcessor::bindRawParams()
    {
        auto get = [this](const char* id) { return apvts.getRawParameterValue(id); };

        raw.playMode    = get(ParamID::playMode);
        raw.glideMs     = get(ParamID::glideMs);
        raw.pitchBend   = get(ParamID::pitchBend);
        raw.subMono     = get(ParamID::subMono);
        raw.softLimit   = get(ParamID::softLimit);

        raw.osc1Wave    = get(ParamID::osc1Wave);
        raw.osc1Oct     = get(ParamID::osc1Oct);
        raw.osc1Semi    = get(ParamID::osc1Semi);
        raw.osc1Shape   = get(ParamID::osc1Shape);
        raw.osc1Level   = get(ParamID::osc1Level);
        raw.analogDrift = get(ParamID::analogDrift);

        raw.osc2Wave    = get(ParamID::osc2Wave);
        raw.osc2Oct     = get(ParamID::osc2Oct);
        raw.osc2Detune  = get(ParamID::osc2Detune);
        raw.osc2Level   = get(ParamID::osc2Level);
        raw.osc2Sync    = get(ParamID::osc2Sync);
        raw.thumpAmt    = get(ParamID::thumpAmt);

        raw.subLevel    = get(ParamID::subLevel);
        raw.subOct      = get(ParamID::subOct);
        raw.subShape    = get(ParamID::subShape);
        raw.punchAmt    = get(ParamID::punchAmt);
        raw.punchDecay  = get(ParamID::punchDecay);

        raw.fltType     = get(ParamID::fltType);
        raw.fltBassComp = get(ParamID::fltBassComp);
        raw.fltCutoff   = get(ParamID::fltCutoff);
        raw.fltReso     = get(ParamID::fltReso);
        raw.fltDrive    = get(ParamID::fltDrive);
        raw.silkTone    = get(ParamID::silkTone);
        raw.fltEnvAmt   = get(ParamID::fltEnvAmt);
        raw.fltKeytrack = get(ParamID::fltKeytrack);
        raw.fltVel      = get(ParamID::fltVel);
        raw.lowBoost    = get(ParamID::lowBoost);
        raw.midPunch    = get(ParamID::midPunch);

        raw.ampAttack   = get(ParamID::ampAttack);
        raw.ampDecay    = get(ParamID::ampDecay);
        raw.ampSustain  = get(ParamID::ampSustain);
        raw.ampRelease  = get(ParamID::ampRelease);
        raw.ampVel      = get(ParamID::ampVel);

        raw.fltAttack   = get(ParamID::fltAttack);
        raw.fltDecay    = get(ParamID::fltDecay);
        raw.fltSustain  = get(ParamID::fltSustain);
        raw.fltRelease  = get(ParamID::fltRelease);
        raw.envRetrig   = get(ParamID::envRetrig);

        raw.lfoWave     = get(ParamID::lfoWave);
        raw.lfoDest     = get(ParamID::lfoDest);
        raw.lfoRate     = get(ParamID::lfoRate);
        raw.lfoDepth    = get(ParamID::lfoDepth);
        raw.lfoSync     = get(ParamID::lfoSync);

        raw.satOn       = get(ParamID::satOn);
        raw.satMode     = get(ParamID::satMode);
        raw.satDrive    = get(ParamID::satDrive);
        raw.satTone     = get(ParamID::satTone);
        raw.satMix      = get(ParamID::satMix);

        raw.distOn      = get(ParamID::distOn);
        raw.distMode    = get(ParamID::distMode);
        raw.distDrive   = get(ParamID::distDrive);
        raw.distTone    = get(ParamID::distTone);
        raw.distMix     = get(ParamID::distMix);

        raw.chorusOn     = get(ParamID::chorusOn);
        raw.chorusRate   = get(ParamID::chorusRate);
        raw.chorusDepth  = get(ParamID::chorusDepth);
        raw.chorusWarmth = get(ParamID::chorusWarmth);
        raw.chorusMix    = get(ParamID::chorusMix);

        raw.phaserOn       = get(ParamID::phaserOn);
        raw.phaserStages   = get(ParamID::phaserStages);
        raw.phaserRate     = get(ParamID::phaserRate);
        raw.phaserDepth    = get(ParamID::phaserDepth);
        raw.phaserFeedback = get(ParamID::phaserFeedback);
        raw.phaserCenter   = get(ParamID::phaserCenter);
        raw.phaserMix      = get(ParamID::phaserMix);

        raw.rumbleHpf   = get(ParamID::rumbleHpf);
        raw.outputGain  = get(ParamID::outputGain);
    }

    DSP::VoiceParams BassX2AudioProcessor::readVoiceParams() const noexcept
    {
        DSP::VoiceParams vp;
        vp.osc1Wave    = static_cast<int>(std::lround(loadF(raw.osc1Wave, 4.0f)));
        vp.osc1Oct     = static_cast<int>(std::lround(loadF(raw.osc1Oct, 0.0f)));
        vp.osc1Semi    = static_cast<int>(std::lround(loadF(raw.osc1Semi, 0.0f)));
        vp.osc1Shape   = loadF(raw.osc1Shape, 0.35f);
        vp.osc1Level   = loadF(raw.osc1Level, 0.85f);
        vp.analogDrift = loadF(raw.analogDrift, 0.18f);

        vp.osc2Wave    = static_cast<int>(std::lround(loadF(raw.osc2Wave, 1.0f)));
        vp.osc2Oct     = static_cast<int>(std::lround(loadF(raw.osc2Oct, 0.0f)));
        vp.osc2Detune  = loadF(raw.osc2Detune, 5.0f);
        vp.osc2Level   = loadF(raw.osc2Level, 0.35f);
        vp.osc2Sync    = loadF(raw.osc2Sync, 1.0f) >= 0.5f;
        vp.thumpAmt    = loadF(raw.thumpAmt, 0.25f);

        vp.subLevel    = loadF(raw.subLevel, 0.72f);
        vp.subOct      = static_cast<int>(std::lround(loadF(raw.subOct, 0.0f)));
        vp.subShape    = static_cast<int>(std::lround(loadF(raw.subShape, 0.0f)));
        vp.punchAmt    = loadF(raw.punchAmt, 8.0f);
        vp.punchDecay  = loadF(raw.punchDecay, 32.0f);

        vp.fltType     = static_cast<int>(std::lround(loadF(raw.fltType, 0.0f)));
        vp.fltBassComp = loadF(raw.fltBassComp, 1.0f) >= 0.5f;
        vp.fltCutoff   = loadF(raw.fltCutoff, 580.0f);
        vp.fltReso     = loadF(raw.fltReso, 0.16f);
        vp.fltDrive    = loadF(raw.fltDrive, 0.30f);
        vp.fltEnvAmt   = loadF(raw.fltEnvAmt, 0.42f);
        vp.fltKeytrack = loadF(raw.fltKeytrack, 0.35f);
        vp.fltVel      = loadF(raw.fltVel, 0.38f);

        vp.ampAttackMs  = loadF(raw.ampAttack, 2.5f);
        vp.ampDecayMs   = loadF(raw.ampDecay, 480.0f);
        vp.ampSustain   = loadF(raw.ampSustain, 0.78f);
        vp.ampReleaseMs = loadF(raw.ampRelease, 115.0f);
        vp.ampVel       = loadF(raw.ampVel, 0.42f);

        vp.fltAttackMs  = loadF(raw.fltAttack, 2.5f);
        vp.fltDecayMs   = loadF(raw.fltDecay, 240.0f);
        vp.fltSustain   = loadF(raw.fltSustain, 0.22f);
        vp.fltReleaseMs = loadF(raw.fltRelease, 150.0f);
        vp.envRetrig    = loadF(raw.envRetrig, 0.0f) >= 0.5f;

        vp.lfoWave      = static_cast<int>(std::lround(loadF(raw.lfoWave, 0.0f)));
        vp.lfoDest      = static_cast<int>(std::lround(loadF(raw.lfoDest, 0.0f)));
        vp.lfoRateHz    = loadF(raw.lfoRate, 1.2f);
        vp.lfoDepth     = loadF(raw.lfoDepth, 0.0f);

        vp.glideMs      = loadF(raw.glideMs, 22.0f);
        return vp;
    }

    DSP::FxParams BassX2AudioProcessor::readFxParams() const noexcept
    {
        DSP::FxParams fp;
        fp.rumbleHpfHz  = loadF(raw.rumbleHpf, 26.0f);
        fp.lowBoost     = loadF(raw.lowBoost, 0.35f);
        fp.midPunch     = loadF(raw.midPunch, 0.25f);
        fp.silkTone     = loadF(raw.silkTone, 0.45f);

        fp.satOn        = loadF(raw.satOn, 1.0f) >= 0.5f;
        fp.satMode      = static_cast<int>(std::lround(loadF(raw.satMode, 0.0f)));
        fp.satDrive     = loadF(raw.satDrive, 0.36f);
        fp.satTone      = loadF(raw.satTone, 0.52f);
        fp.satMix       = loadF(raw.satMix, 0.60f);

        fp.distOn       = loadF(raw.distOn, 0.0f) >= 0.5f;
        fp.distMode     = static_cast<int>(std::lround(loadF(raw.distMode, 0.0f)));
        fp.distDrive    = loadF(raw.distDrive, 0.38f);
        fp.distTone     = loadF(raw.distTone, 0.42f);
        fp.distMix      = loadF(raw.distMix, 0.45f);

        fp.chorusOn     = loadF(raw.chorusOn, 0.0f) >= 0.5f;
        fp.chorusRate   = loadF(raw.chorusRate, 0.65f);
        fp.chorusDepth  = loadF(raw.chorusDepth, 0.45f);
        fp.chorusWarmth = loadF(raw.chorusWarmth, 0.60f);
        fp.chorusMix    = loadF(raw.chorusMix, 0.38f);

        fp.phaserOn       = loadF(raw.phaserOn, 0.0f) >= 0.5f;
        fp.phaserStages   = static_cast<int>(std::lround(loadF(raw.phaserStages, 0.0f)));
        fp.phaserRate     = loadF(raw.phaserRate, 0.45f);
        fp.phaserDepth    = loadF(raw.phaserDepth, 0.55f);
        fp.phaserFeedback = loadF(raw.phaserFeedback, 0.40f);
        fp.phaserCenter   = loadF(raw.phaserCenter, 620.0f);
        fp.phaserMix      = loadF(raw.phaserMix, 0.42f);

        fp.subMono      = loadF(raw.subMono, 1.0f) >= 0.5f;
        fp.softLimit    = loadF(raw.softLimit, 1.0f) >= 0.5f;
        fp.outputGainDb = loadF(raw.outputGain, 0.0f);
        return fp;
    }

    void BassX2AudioProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/)
    {
        synth.prepare(sampleRate);
        fxRack.prepare(sampleRate);
        keyboardState.reset();
        for (auto& s : scopeRing) s.store(0.0f, std::memory_order_relaxed);
        scopeWritePos.store(0, std::memory_order_relaxed);
    }

    void BassX2AudioProcessor::releaseResources()
    {
        synth.allNotesOff();
    }

    bool BassX2AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
    {
        const auto& out = layouts.getMainOutputChannelSet();
        return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
    }

    void BassX2AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
    {
        juce::ScopedNoDenormals noDenormals;

        const int numSamples  = buffer.getNumSamples();
        const int numChannels = buffer.getNumChannels();
        buffer.clear();

        // Merge any UI audition key events
        keyboardState.processNextMidiBuffer(midiMessages, 0, numSamples, true);

        const int playMode        = static_cast<int>(std::lround(loadF(raw.playMode, 1.0f)));
        const int pitchBendChoice = static_cast<int>(std::lround(loadF(raw.pitchBend, 0.0f)));
        const bool lfoSync        = loadF(raw.lfoSync, 0.0f) >= 0.5f;

        double hostBpm = 92.0;
        if (auto* currentPlayHead = getPlayHead())
        {
            if (auto pos = currentPlayHead->getPosition())
            {
                if (auto bpm = pos->getBpm())
                    if (*bpm > 20.0) hostBpm = *bpm;
            }
        }

        const auto vp = readVoiceParams();
        const auto fp = readFxParams();
        fxRack.updateSlowFilters(fp);

        auto* outL = numChannels > 0 ? buffer.getWritePointer(0) : nullptr;
        auto* outR = numChannels > 1 ? buffer.getWritePointer(1) : outL;

        auto midiIt  = midiMessages.cbegin();
        auto midiEnd = midiMessages.cend();

        float peakL = 0.0f;
        float peakR = 0.0f;

        for (int i = 0; i < numSamples; ++i)
        {
            while (midiIt != midiEnd && (*midiIt).samplePosition <= i)
            {
                synth.handleMidiMessage((*midiIt).getMessage(), playMode, pitchBendChoice, vp);
                ++midiIt;
            }

            const float voiceSample = synth.renderSample(vp, playMode, pitchBendChoice, lfoSync, hostBpm);
            float l = 0.0f, r = 0.0f;
            fxRack.processSample(voiceSample, fp, l, r);

            if (outL != nullptr) outL[i] = l;
            if (outR != nullptr && outR != outL) outR[i] = r;

            peakL = std::max(peakL, std::abs(l));
            peakR = std::max(peakR, std::abs(r));

            // Decimate 9:1 into oscilloscope ring buffer so deep 50-90Hz Boom Bap bass displays 2-3 clear cycles
            if (++scopeDecimator >= 9)
            {
                scopeDecimator = 0;
                const int wp = scopeWritePos.load(std::memory_order_relaxed);
                scopeRing[static_cast<size_t>(wp)].store(0.5f * (l + r), std::memory_order_relaxed);
                scopeWritePos.store((wp + 1) % kScopeSize, std::memory_order_relaxed);
            }
        }

        // Handle any trailing MIDI events at end of block
        while (midiIt != midiEnd)
        {
            synth.handleMidiMessage((*midiIt).getMessage(), playMode, pitchBendChoice, vp);
            ++midiIt;
        }

        // Smooth decay peak meters
        const float prevL = meterL.load(std::memory_order_relaxed);
        const float prevR = meterR.load(std::memory_order_relaxed);
        meterL.store(peakL > prevL ? peakL : prevL * 0.86f, std::memory_order_relaxed);
        meterR.store(peakR > prevR ? peakR : prevR * 0.86f, std::memory_order_relaxed);
        limiterLed.store(fxRack.getLimiterActivity(), std::memory_order_relaxed);
    }

    void BassX2AudioProcessor::copyScopeData(std::array<float, kScopeSize>& dest) const noexcept
    {
        const int wp = scopeWritePos.load(std::memory_order_relaxed);
        for (int i = 0; i < kScopeSize; ++i)
            dest[static_cast<size_t>(i)] = scopeRing[static_cast<size_t>((wp + i) % kScopeSize)].load(std::memory_order_relaxed);
    }

    int BassX2AudioProcessor::getNumPrograms()
    {
        return static_cast<int>(getFactoryPresets().size());
    }

    int BassX2AudioProcessor::getCurrentProgram()
    {
        return currentPresetIndex.load(std::memory_order_relaxed);
    }

    void BassX2AudioProcessor::setCurrentProgram(int index)
    {
        loadFactoryPreset(index);
    }

    const juce::String BassX2AudioProcessor::getProgramName(int index)
    {
        const auto& list = getFactoryPresets();
        if (index >= 0 && index < static_cast<int>(list.size()))
            return list[static_cast<size_t>(index)].name;
        return {};
    }

    void BassX2AudioProcessor::changeProgramName(int, const juce::String&) {}

    void BassX2AudioProcessor::loadFactoryPreset(int index)
    {
        const auto& list = getFactoryPresets();
        if (list.empty()) return;
        const int clamped = std::clamp(index, 0, static_cast<int>(list.size()) - 1);
        currentPresetIndex.store(clamped, std::memory_order_relaxed);
        applyPresetToAPVTS(apvts, list[static_cast<size_t>(clamped)].values);
    }

    void BassX2AudioProcessor::getStateInformation(juce::MemoryBlock& destData)
    {
        auto state = apvts.copyState();
        state.setProperty("presetIndex", currentPresetIndex.load(std::memory_order_relaxed), nullptr);
        if (auto xml = state.createXml())
            copyXmlToBinary(*xml, destData);
    }

    void BassX2AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
    {
        if (auto xml = getXmlFromBinary(data, sizeInBytes))
        {
            if (xml->hasTagName(apvts.state.getType()))
            {
                auto tree = juce::ValueTree::fromXml(*xml);
                const int idx = tree.getProperty("presetIndex", 0);
                currentPresetIndex.store(std::clamp(idx, 0, getNumPrograms() - 1), std::memory_order_relaxed);
                apvts.replaceState(tree);
            }
        }
    }

    juce::AudioProcessorEditor* BassX2AudioProcessor::createEditor()
    {
        return new BassX2AudioProcessorEditor(*this);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BassX2::BassX2AudioProcessor();
}
