#pragma once

#include <cmath>
#include <cstdint>
#include <algorithm>

namespace BassX2::DSP
{
    inline constexpr float kPi    = 3.14159265358979323846f;
    inline constexpr float kTwoPi = 6.28318530717958647692f;

    inline float fastTanh(float x) noexcept
    {
        // Accurate, smooth, cheap rational tanh approximation for warm analog saturation
        const float x2 = x * x;
        const float a = x * (135135.0f + x2 * (17325.0f + x2 * (378.0f + x2)));
        const float b = 135135.0f + x2 * (62370.0f + x2 * (3150.0f + x2 * 28.0f));
        return std::clamp(a / b, -1.0f, 1.0f);
    }

    inline float polyBlep(float t, float dt) noexcept
    {
        if (dt <= 1.0e-7f) return 0.0f;
        if (t < dt)
        {
            const float x = t / dt;
            return x + x - x * x - 1.0f;
        }
        if (t > 1.0f - dt)
        {
            const float x = (t - 1.0f) / dt;
            return x * x + x + x + 1.0f;
        }
        return 0.0f;
    }

    struct VoiceParams
    {
        int   osc1Wave    = 4;
        int   osc1Oct     = 0;
        int   osc1Semi    = 0;
        float osc1Shape   = 0.35f;
        float osc1Level   = 0.85f;
        float analogDrift = 0.18f;

        int   osc2Wave    = 1;
        int   osc2Oct     = 0;
        float osc2Detune  = 5.0f;
        float osc2Level   = 0.35f;
        bool  osc2Sync    = true;
        float thumpAmt    = 0.25f;

        float subLevel    = 0.72f;
        int   subOct      = 0;    // 0: -1 Oct, 1: -2 Oct, 2: 0 Oct
        int   subShape    = 0;    // 0: Pure Sine, 1: Warm Tri, 2: Fat Sub
        float punchAmt    = 8.0f; // semitones
        float punchDecay  = 32.0f;

        int   fltType     = 0;    // 0: 24dB Ladder, 1: 18dB Acid, 2: 12dB Warm
        bool  fltBassComp = true;
        float fltCutoff   = 580.0f;
        float fltReso     = 0.16f;
        float fltDrive    = 0.30f;
        float fltEnvAmt   = 0.42f;
        float fltKeytrack = 0.35f;
        float fltVel      = 0.38f;

        float ampAttackMs  = 2.5f;
        float ampDecayMs   = 480.0f;
        float ampSustain   = 0.78f;
        float ampReleaseMs = 115.0f;
        float ampVel       = 0.42f;

        float fltAttackMs  = 2.5f;
        float fltDecayMs   = 240.0f;
        float fltSustain   = 0.22f;
        float fltReleaseMs = 150.0f;
        bool  envRetrig    = false;

        int   lfoWave     = 0;
        int   lfoDest     = 0;
        float lfoRateHz   = 1.2f;
        float lfoDepth    = 0.0f;

        float glideMs     = 22.0f;
        float pitchBendSt = 0.0f; // current bend in semitones
    };

    // Smooth analog-style ADSR envelope
    class AnalogADSR
    {
    public:
        enum class Stage { Idle, Attack, Decay, Sustain, Release };

        void setSampleRate(float sr) noexcept { sampleRate = std::max(8000.0f, sr); }

        void reset() noexcept
        {
            stage = Stage::Idle;
            value = 0.0f;
        }

        void noteOn(float attackMs, float decayMs, float sustainLvl, float releaseMs, bool hardReset) noexcept
        {
            setParams(attackMs, decayMs, sustainLvl, releaseMs);
            if (hardReset)
                value = 0.0f;
            stage = Stage::Attack;
        }

        void noteOff() noexcept
        {
            if (stage != Stage::Idle)
                stage = Stage::Release;
        }

        void setParams(float attackMs, float decayMs, float sustainLvl, float releaseMs) noexcept
        {
            sustain = std::clamp(sustainLvl, 0.0f, 1.0f);
            attackRate  = calcCoeff(std::max(0.4f, attackMs));
            decayRate   = calcCoeff(std::max(5.0f, decayMs));
            releaseRate = calcCoeff(std::max(5.0f, releaseMs));
        }

        float process() noexcept
        {
            switch (stage)
            {
                case Stage::Idle:
                    return 0.0f;

                case Stage::Attack:
                    // Fast convex analog attack curving toward 1.05 target for snappy reach
                    value += (1.05f - value) * attackRate;
                    if (value >= 1.0f)
                    {
                        value = 1.0f;
                        stage = Stage::Decay;
                    }
                    return value;

                case Stage::Decay:
                    value += (sustain - value) * decayRate;
                    if (std::abs(value - sustain) < 1.0e-4f)
                    {
                        value = sustain;
                        stage = Stage::Sustain;
                    }
                    return value;

                case Stage::Sustain:
                    // Track sustain knob changes smoothly
                    value += (sustain - value) * 0.005f;
                    return value;

                case Stage::Release:
                    value += (0.0f - value) * releaseRate;
                    if (value < 1.0e-4f)
                    {
                        value = 0.0f;
                        stage = Stage::Idle;
                    }
                    return value;
            }
            return 0.0f;
        }

        bool isActive() const noexcept { return stage != Stage::Idle; }
        float getValue() const noexcept { return value; }

    private:
        float calcCoeff(float ms) const noexcept
        {
            const float samples = std::max(1.0f, ms * 0.001f * sampleRate);
            return 1.0f - std::exp(-3.5f / samples);
        }

        float sampleRate = 44100.0f;
        Stage stage = Stage::Idle;
        float value = 0.0f;
        float sustain = 0.75f;
        float attackRate = 0.01f;
        float decayRate = 0.001f;
        float releaseRate = 0.001f;
    };

    // 2x Oversampled Non-Linear ZDF Moog Transistor Ladder Filter (24dB / 18dB / 12dB)
    class WarmLadderFilter
    {
    public:
        void setSampleRate(float sr) noexcept
        {
            sampleRate = std::max(8000.0f, sr);
            oversampledSr = sampleRate * 2.0f;
        }

        void reset() noexcept
        {
            s1 = s2 = s3 = s4 = 0.0f;
            prevIn = 0.0f;
        }

        float process(float in, float cutoffHz, float reso, float drive, int fltType, bool bassComp) noexcept
        {
            const float fc = std::clamp(cutoffHz, 22.0f, std::min(16500.0f, sampleRate * 0.44f));
            const float g = std::tan(kPi * fc / oversampledSr);
            const float G = g / (1.0f + g);

            // Smooth resonant feedback k in [0 .. 3.65] (creamy self-oscillation ceiling without harsh screech)
            const float k = std::clamp(reso, 0.0f, 0.92f) * 3.85f;
            const float preGain = 1.0f + drive * 2.6f;

            // 2x linear interpolation oversampling for silky warm nonlinear ladder saturation
            const float midIn = 0.5f * (prevIn + in);
            prevIn = in;

            (void)step(midIn, G, k, preGain, fltType, bassComp);
            return step(in, G, k, preGain, fltType, bassComp);
        }

    private:
        float step(float x, float G, float k, float preGain, int fltType, bool bassComp) noexcept
        {
            const float G2 = G * G;
            const float G3 = G2 * G;
            const float G4 = G2 * G2;

            const float driven = fastTanh(x * preGain);
            // Bass compensation keeps sub weight massive even when resonance is cranked
            const float comp = bassComp ? (driven * (k * 0.145f)) : 0.0f;

            const float S = G3 * s1 + G2 * s2 + G * s3 + s4;
            const float u = (driven + comp - k * fastTanh(S)) / (1.0f + k * G4);

            // 4 cascaded saturated one-pole stages (ZDF TPT)
            const float v1 = (fastTanh(u) - s1) * G;
            const float y1 = v1 + s1;
            s1 = y1 + v1;

            const float v2 = (y1 - s2) * G;
            const float y2 = v2 + s2;
            s2 = y2 + v2;

            const float v3 = (y2 - s3) * G;
            const float y3 = v3 + s3;
            s3 = y3 + v3;

            const float v4 = (y3 - s4) * G;
            const float y4 = v4 + s4;
            s4 = y4 + v4;

            float out = y4;
            if (fltType == 1)      out = y3; // 18 dB/oct Acid / TB-style punch
            else if (fltType == 2) out = y2; // 12 dB/oct Warm Vintage LP

            // Gentle makeup attenuation for high pre-drive
            return out / (1.0f + (preGain - 1.0f) * 0.28f);
        }

        float sampleRate = 44100.0f;
        float oversampledSr = 88200.0f;
        float s1 = 0.0f, s2 = 0.0f, s3 = 0.0f, s4 = 0.0f;
        float prevIn = 0.0f;
    };

    class BassVoice
    {
    public:
        void setSampleRate(float sr) noexcept
        {
            sampleRate = std::max(8000.0f, sr);
            ampEnv.setSampleRate(sampleRate);
            fltEnv.setSampleRate(sampleRate);
            filter.setSampleRate(sampleRate);
        }

        void reset() noexcept
        {
            ampEnv.reset();
            fltEnv.reset();
            filter.reset();
            osc1Phase = osc2Phase = subPhase = 0.0f;
            punchEnvVal = 0.0f;
            thumpEnvVal = 0.0f;
            thumpLpState = 0.0f;
            driftVal = 0.0f;
            midiNote = -1;
            held = false;
            age = 0;
        }

        void startNote(int note, float velocity, const VoiceParams& vp, bool isLegato) noexcept
        {
            const bool firstHit = !isLegato || !ampEnv.isActive();
            midiNote = note;
            held = true;
            noteVel = std::clamp(velocity, 0.01f, 1.0f);
            targetMidiPitch = static_cast<float>(note);

            if (firstHit)
                currentMidiPitch = targetMidiPitch;

            if (firstHit || vp.envRetrig)
            {
                ampEnv.noteOn(vp.ampAttackMs, vp.ampDecayMs, vp.ampSustain, vp.ampReleaseMs, false);
                fltEnv.noteOn(vp.fltAttackMs, vp.fltDecayMs, vp.fltSustain, vp.fltReleaseMs, false);
                punchEnvVal = 1.0f;
                thumpEnvVal = 1.0f;
                fmDecayVal  = 1.0f;

                if (vp.osc2Sync || firstHit)
                {
                    // Phase-lock sub & main oscillators on trigger for ultra-consistent Boom Bap punch!
                    subPhase = 0.0f;
                    if (vp.osc2Sync)
                    {
                        osc1Phase = 0.0f;
                        osc2Phase = 0.0f;
                    }
                }
            }
            else
            {
                ampEnv.setParams(vp.ampAttackMs, vp.ampDecayMs, vp.ampSustain, vp.ampReleaseMs);
                fltEnv.setParams(vp.fltAttackMs, vp.fltDecayMs, vp.fltSustain, vp.fltReleaseMs);
            }
        }

        void stopNote() noexcept
        {
            held = false;
            ampEnv.noteOff();
            fltEnv.noteOff();
        }

        void setVoiceSeed(uint32_t seed) noexcept { rngState = seed ? seed : 0x12345678u; }

        bool isActive() const noexcept { return ampEnv.isActive(); }
        bool isHeld() const noexcept { return held; }
        int  getMidiNote() const noexcept { return midiNote; }
        uint64_t getAge() const noexcept { return age; }

        float renderSample(const VoiceParams& vp, float lfoVal) noexcept
        {
            if (!ampEnv.isActive())
                return 0.0f;

            ++age;
            ampEnv.setParams(vp.ampAttackMs, vp.ampDecayMs, vp.ampSustain, vp.ampReleaseMs);
            fltEnv.setParams(vp.fltAttackMs, vp.fltDecayMs, vp.fltSustain, vp.fltReleaseMs);

            // Smooth portamento / glide
            if (vp.glideMs <= 0.5f)
            {
                currentMidiPitch = targetMidiPitch;
            }
            else
            {
                const float glideSamples = std::max(1.0f, vp.glideMs * 0.001f * sampleRate);
                const float glideCoeff = 1.0f - std::exp(-3.0f / glideSamples);
                currentMidiPitch += (targetMidiPitch - currentMidiPitch) * glideCoeff;
            }

            // Analog slow random pitch drift (subtle organic warmth)
            if (vp.analogDrift > 0.001f)
            {
                const float white = nextNoise();
                driftTarget += (white - driftTarget) * 0.00018f;
                driftVal += (driftTarget - driftVal) * 0.0004f;
            }
            else
            {
                driftVal *= 0.999f;
            }
            const float driftSemi = driftVal * vp.analogDrift * 0.14f; // up to ~±14 cents peak warm drift

            // Exponential Punch Pitch Envelope (808 knock / Boom Bap transient thump)
            const float punchDecaySamples = std::max(8.0f, vp.punchDecay * 0.001f * sampleRate);
            const float punchCoeff = std::exp(-4.6f / punchDecaySamples);
            const float punchSemi = punchEnvVal * vp.punchAmt;
            punchEnvVal *= punchCoeff;
            if (punchEnvVal < 1.0e-5f) punchEnvVal = 0.0f;

            // FM Wood natural transient decay (250ms)
            fmDecayVal *= std::exp(-1.0f / (0.22f * sampleRate));

            // LFO routing
            const float lfoMod = lfoVal * vp.lfoDepth;
            const float lfoPitchSemi = (vp.lfoDest == 1) ? (lfoMod * 1.5f) : 0.0f;
            const float lfoShapeMod  = (vp.lfoDest == 3) ? (lfoMod * 0.35f) : 0.0f;

            const float baseMidi = currentMidiPitch + vp.pitchBendSt + punchSemi + driftSemi + lfoPitchSemi;
            const float baseHz = 440.0f * std::pow(2.0f, (baseMidi - 69.0f) / 12.0f);

            // ---- OSC 1 ----
            const float osc1MidiOffset = static_cast<float>(vp.osc1Oct * 12 + vp.osc1Semi);
            const float osc1Hz = std::clamp(baseHz * std::pow(2.0f, osc1MidiOffset / 12.0f), 14.0f, sampleRate * 0.42f);
            const float dt1 = osc1Hz / sampleRate;
            const float shape1 = std::clamp(vp.osc1Shape + lfoShapeMod, 0.0f, 1.0f);
            const float sOsc1 = generateOsc(osc1Phase, dt1, vp.osc1Wave, shape1, true);
            osc1Phase += dt1;
            if (osc1Phase >= 1.0f) osc1Phase -= 1.0f;

            // ---- OSC 2 ----
            const float osc2SemiOffset = static_cast<float>(vp.osc2Oct * 12) + (vp.osc2Detune * 0.01f);
            const float osc2Hz = std::clamp(baseHz * std::pow(2.0f, osc2SemiOffset / 12.0f), 14.0f, sampleRate * 0.42f);
            const float dt2 = osc2Hz / sampleRate;
            const float sOsc2 = generateOsc(osc2Phase, dt2, vp.osc2Wave, 0.40f, false);
            osc2Phase += dt2;
            if (osc2Phase >= 1.0f) osc2Phase -= 1.0f;

            // ---- DEDICATED PHASE-LOCKED SUB OSC ----
            float subMult = 0.5f; // -1 Oct
            if (vp.subOct == 1)      subMult = 0.25f; // -2 Oct
            else if (vp.subOct == 2) subMult = 1.0f;  // 0 Oct
            const float subHz = std::clamp(baseHz * subMult, 16.0f, sampleRate * 0.42f);
            const float dtSub = subHz / sampleRate;
            float sSub = 0.0f;
            if (vp.subShape == 0)
            {
                // Pure round sub sine
                sSub = std::sin(kTwoPi * subPhase);
            }
            else if (vp.subShape == 1)
            {
                // Warm mellow triangle sub
                sSub = 1.0f - 4.0f * std::abs(subPhase - 0.5f);
                // Smooth top edge slightly
                sSub = fastTanh(sSub * 1.15f);
            }
            else
            {
                // Fat Sub: warm harmonic-reinforced sine (cuts on small speakers!)
                const float raw = std::sin(kTwoPi * subPhase);
                sSub = fastTanh(raw * 1.75f + 0.16f * std::sin(2.0f * kTwoPi * subPhase));
            }
            subPhase += dtSub;
            if (subPhase >= 1.0f) subPhase -= 1.0f;

            // ---- THUMP KNOCK TRANSIENT (Warm woody / MPC pad attack, low-passed ~340 Hz, ZERO harsh click) ----
            float sThump = 0.0f;
            if (thumpEnvVal > 1.0e-4f && vp.thumpAmt > 0.001f)
            {
                const float n = nextNoise();
                // 2-pole warm lowpass around ~320 Hz
                const float a = std::clamp(kTwoPi * 320.0f / sampleRate, 0.01f, 0.45f);
                thumpLpState += a * (n - thumpLpState);
                thumpLpState2 += a * (thumpLpState - thumpLpState2);
                const float bodySine = std::sin(kTwoPi * thumpPhase);
                thumpPhase += 135.0f / sampleRate;
                if (thumpPhase >= 1.0f) thumpPhase -= 1.0f;
                sThump = (thumpLpState2 * 1.8f + bodySine * 0.45f) * thumpEnvVal * vp.thumpAmt * 0.85f;
                thumpEnvVal *= std::exp(-1.0f / (0.014f * sampleRate));
            }

            // Mix main oscillators before ladder filter (keep clean sub partially post-filter optional?
            // Routing sub through the ladder filter gives authentic Moog/MPC cohesion, while adding a tiny
            // clean fundamental glue keeps low-cutoff presets punchy!)
            const float oscMix = (sOsc1 * vp.osc1Level * 0.62f)
                               + (sOsc2 * vp.osc2Level * 0.50f)
                               + (sSub  * vp.subLevel  * 0.68f)
                               + sThump;

            // ---- FILTER CUTOFF MODULATION ----
            const float fEnv = fltEnv.process();
            const float velToFlt = 1.0f + (noteVel - 0.65f) * vp.fltVel * 1.4f;
            // Keytracking relative to C2 (MIDI 36)
            const float keyTrackOct = ((currentMidiPitch - 36.0f) / 12.0f) * vp.fltKeytrack;
            // Env mod in octaves (up to ±4.8 octaves)
            const float envOct = fEnv * vp.fltEnvAmt * 4.8f;
            const float lfoFltOct = (vp.lfoDest == 0) ? (lfoMod * 2.2f) : 0.0f;

            const float modCutoff = std::clamp(
                vp.fltCutoff * std::max(0.25f, velToFlt) * std::pow(2.0f, keyTrackOct + envOct + lfoFltOct),
                24.0f, 15500.0f);

            float filtered = filter.process(oscMix, modCutoff, vp.fltReso, vp.fltDrive, vp.fltType, vp.fltBassComp);

            // Subtle pure-sub phase-aligned reinforce (15% of sub level) so even deeply filtered
            // 150 Hz Boom Bap presets maintain solid chest-thump fundamental!
            filtered += sSub * vp.subLevel * 0.14f;

            // ---- AMP ENVELOPE + VELOCITY + LFO TREMOLO ----
            const float aEnv = ampEnv.process();
            const float velGain = (1.0f - vp.ampVel) + vp.ampVel * (0.28f + 0.72f * noteVel);
            const float lfoAmp = (vp.lfoDest == 2) ? (1.0f - 0.45f * vp.lfoDepth * (0.5f - 0.5f * lfoVal)) : 1.0f;

            return filtered * aEnv * velGain * lfoAmp;
        }

    private:
        float generateOsc(float phase, float dt, int wave, float shape, bool isOsc1) const noexcept
        {
            switch (wave)
            {
                case 0: // Sine
                    return std::sin(kTwoPi * phase);

                case 1: // Triangle (warm analog rounded triangle)
                {
                    const float tri = 1.0f - 4.0f * std::abs(phase - 0.5f);
                    // Shape subtly warms into a fat triangle-sine blend
                    const float s = std::sin(kTwoPi * phase);
                    return tri * (0.65f + 0.35f * shape) + s * (0.35f * (1.0f - shape));
                }

                case 2: // PolyBLEP Sawtooth
                {
                    float saw = 2.0f * phase - 1.0f;
                    saw -= polyBlep(phase, dt);
                    return saw * 0.85f;
                }

                case 3: // PolyBLEP Square / Pulse (shape controls PW 0.50 -> 0.16)
                {
                    const float pw = 0.50f - shape * 0.32f;
                    float sq = (phase < pw) ? 1.0f : -1.0f;
                    sq += polyBlep(phase, dt);
                    float p2 = phase - pw;
                    if (p2 < 0.0f) p2 += 1.0f;
                    sq -= polyBlep(p2, dt);
                    return sq * 0.76f;
                }

                case 4: // Warm Mix (Boom Bap signature: fat triangle + gentle saw harmonics)
                {
                    const float tri = 1.0f - 4.0f * std::abs(phase - 0.5f);
                    float saw = (2.0f * phase - 1.0f) - polyBlep(phase, dt);
                    const float sawBlend = 0.18f + shape * 0.52f;
                    return tri * (1.0f - sawBlend * 0.55f) + saw * sawBlend * 0.78f;
                }

                case 5: // OSC 1: FM Woody/E-Bass | OSC 2: Warm Hammond Organ Drawbars
                default:
                    if (isOsc1)
                    {
                        const float modIdx = (0.35f + shape * 1.9f) * (0.28f + 0.72f * fmDecayVal);
                        const float mod = std::sin(2.0f * kTwoPi * phase);
                        const float body = std::sin(kTwoPi * phase + modIdx * mod);
                        const float fundamental = std::sin(kTwoPi * phase);
                        return body * 0.72f + fundamental * 0.35f;
                    }
                    else
                    {
                        // Soulful Boom Bap Hammond low drawbars (16' + 8' + 5-1/3')
                        return 0.58f * std::sin(kTwoPi * phase)
                             + 0.28f * std::sin(2.0f * kTwoPi * phase)
                             + 0.14f * std::sin(3.0f * kTwoPi * phase);
                    }
            }
        }

        float nextNoise() noexcept
        {
            // Fast xorshift32
            rngState ^= rngState << 13;
            rngState ^= rngState >> 17;
            rngState ^= rngState << 5;
            return static_cast<float>(static_cast<int32_t>(rngState)) * 4.65661287e-10f;
        }

        float sampleRate = 44100.0f;
        AnalogADSR ampEnv;
        AnalogADSR fltEnv;
        WarmLadderFilter filter;

        float osc1Phase = 0.0f;
        float osc2Phase = 0.0f;
        float subPhase  = 0.0f;
        float thumpPhase = 0.0f;

        float currentMidiPitch = 36.0f;
        float targetMidiPitch  = 36.0f;
        float noteVel = 0.8f;

        float punchEnvVal = 0.0f;
        float thumpEnvVal = 0.0f;
        float fmDecayVal  = 0.0f;
        float thumpLpState  = 0.0f;
        float thumpLpState2 = 0.0f;

        float driftVal = 0.0f;
        float driftTarget = 0.0f;
        uint32_t rngState = 0x9E3779B9u;

        int midiNote = -1;
        bool held = false;
        uint64_t age = 0;
    };
}
