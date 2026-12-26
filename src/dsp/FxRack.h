#pragma once

#include "BassVoice.h"
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>

namespace BassX2::DSP
{
    struct FxParams
    {
        float rumbleHpfHz  = 26.0f;
        float lowBoost     = 0.35f;
        float midPunch     = 0.25f;
        float silkTone     = 0.45f;

        bool  satOn        = true;
        int   satMode      = 0;    // 0: Tape, 1: Tube, 2: MPC Console
        float satDrive     = 0.36f;
        float satTone      = 0.52f;
        float satMix       = 0.60f;

        bool  distOn       = false;
        int   distMode     = 0;    // 0: Overdrive, 1: Warm Fuzz, 2: Lo-Fi 12B, 3: Fat Clip
        float distDrive    = 0.38f;
        float distTone     = 0.42f;
        float distMix      = 0.45f;

        bool  chorusOn     = false;
        float chorusRate   = 0.65f;
        float chorusDepth  = 0.45f;
        float chorusWarmth = 0.60f;
        float chorusMix    = 0.38f;

        bool  phaserOn       = false;
        int   phaserStages   = 0;   // 0: 4-Stage, 1: 6-Stage
        float phaserRate     = 0.45f;
        float phaserDepth    = 0.55f;
        float phaserFeedback = 0.40f;
        float phaserCenter   = 620.0f;
        float phaserMix      = 0.42f;

        bool  subMono      = true;
        bool  softLimit    = true;
        float outputGainDb = 0.0f;
    };

    // Simple, rock-solid TDF-II Biquad filter
    class Biquad
    {
    public:
        void reset() noexcept { z1 = z2 = 0.0f; }

        void setLowPass(float sr, float freqHz, float q = 0.7071f) noexcept
        {
            const float f = std::clamp(freqHz, 20.0f, sr * 0.44f);
            const float w0 = kTwoPi * f / sr;
            const float c = std::cos(w0);
            const float s = std::sin(w0);
            const float alpha = s / (2.0f * std::max(0.2f, q));
            const float a0 = 1.0f + alpha;
            b0 = ((1.0f - c) * 0.5f) / a0;
            b1 = (1.0f - c) / a0;
            b2 = b0;
            a1 = (-2.0f * c) / a0;
            a2 = (1.0f - alpha) / a0;
        }

        void setHighPass(float sr, float freqHz, float q = 0.7071f) noexcept
        {
            const float f = std::clamp(freqHz, 12.0f, sr * 0.44f);
            const float w0 = kTwoPi * f / sr;
            const float c = std::cos(w0);
            const float s = std::sin(w0);
            const float alpha = s / (2.0f * std::max(0.2f, q));
            const float a0 = 1.0f + alpha;
            b0 = ((1.0f + c) * 0.5f) / a0;
            b1 = -(1.0f + c) / a0;
            b2 = b0;
            a1 = (-2.0f * c) / a0;
            a2 = (1.0f - alpha) / a0;
        }

        void setPeaking(float sr, float freqHz, float q, float gainDb) noexcept
        {
            const float f = std::clamp(freqHz, 20.0f, sr * 0.44f);
            const float A = std::pow(10.0f, gainDb / 40.0f);
            const float w0 = kTwoPi * f / sr;
            const float c = std::cos(w0);
            const float s = std::sin(w0);
            const float alpha = s / (2.0f * std::max(0.2f, q));
            const float a0 = 1.0f + alpha / A;
            b0 = (1.0f + alpha * A) / a0;
            b1 = (-2.0f * c) / a0;
            b2 = (1.0f - alpha * A) / a0;
            a1 = (-2.0f * c) / a0;
            a2 = (1.0f - alpha / A) / a0;
        }

        void setLowShelf(float sr, float freqHz, float gainDb) noexcept
        {
            const float f = std::clamp(freqHz, 20.0f, sr * 0.44f);
            const float A = std::pow(10.0f, gainDb / 40.0f);
            const float w0 = kTwoPi * f / sr;
            const float c = std::cos(w0);
            const float s = std::sin(w0);
            const float beta = std::sqrt(A) * 1.41421356f;
            const float a0 = (A + 1.0f) + (A - 1.0f) * c + beta * s;
            b0 = (A * ((A + 1.0f) - (A - 1.0f) * c + beta * s)) / a0;
            b1 = (2.0f * A * ((A - 1.0f) - (A + 1.0f) * c)) / a0;
            b2 = (A * ((A + 1.0f) - (A - 1.0f) * c - beta * s)) / a0;
            a1 = (-2.0f * ((A - 1.0f) + (A + 1.0f) * c)) / a0;
            a2 = ((A + 1.0f) + (A - 1.0f) * c - beta * s) / a0;
        }

        float process(float x) noexcept
        {
            const float y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }

    private:
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float z1 = 0.0f, z2 = 0.0f;
    };

    // First-order all-pass stage for analog optical phaser
    class AllPass1
    {
    public:
        void reset() noexcept { zm1 = 0.0f; }

        float process(float x, float a) noexcept
        {
            const float y = -a * x + zm1;
            zm1 = x + a * y;
            return y;
        }

    private:
        float zm1 = 0.0f;
    };

    class FxRack
    {
    public:
        void prepare(double sr)
        {
            sampleRate = static_cast<float>(std::max(8000.0, sr));
            const size_t maxDelaySamples = static_cast<size_t>(std::ceil(sampleRate * 0.045f)) + 8;
            chorusBufL.assign(maxDelaySamples, 0.0f);
            chorusBufR.assign(maxDelaySamples, 0.0f);
            chorusWritePos = 0;

            reset();
            updateSlowFilters(FxParams{});
        }

        void reset() noexcept
        {
            hpf1.reset();
            hpf2.reset();
            lowEq.reset();
            midEq.reset();
            satLp.reset();
            distLp.reset();
            distSubLp.reset();
            silkLpL.reset();
            silkLpR.reset();
            chorusXoverLp.reset();
            chorusWarmLpL.reset();
            chorusWarmLpR.reset();
            phaserXoverLpL.reset();
            phaserXoverLpR.reset();
            monoSplitLpL.reset();
            monoSplitLpR.reset();

            for (auto& ap : phaserApL) ap.reset();
            for (auto& ap : phaserApR) ap.reset();
            phaserFbL = phaserFbR = 0.0f;
            phaserPhase = 0.0f;
            chorusPhase = 0.0f;

            satPrev = 0.0f;
            distPrev = 0.0f;
            satDcX = satDcY = 0.0f;
            distDcX = distDcY = 0.0f;
            lofiHoldSample = 0.0f;
            lofiCounter = 0.0f;

            limiterEnv = 0.0f;
            limiterActivity = 0.0f;
            std::fill(chorusBufL.begin(), chorusBufL.end(), 0.0f);
            std::fill(chorusBufR.begin(), chorusBufR.end(), 0.0f);
        }

        void updateSlowFilters(const FxParams& fp) noexcept
        {
            hpf1.setHighPass(sampleRate, fp.rumbleHpfHz, 0.5412f);
            hpf2.setHighPass(sampleRate, fp.rumbleHpfHz, 1.3066f);

            // Warm Pultec-style low-end weight around 68 Hz (+0 .. +7.5 dB)
            lowEq.setLowShelf(sampleRate, 78.0f, fp.lowBoost * 7.2f);

            // Chest punch & analog growl at 310 Hz (-4 .. +5.5 dB) — avoids harsh 2.5-5kHz zone!
            const float midDb = (fp.midPunch >= 0.0f) ? (fp.midPunch * 5.5f) : (fp.midPunch * 4.5f);
            midEq.setPeaking(sampleRate, 310.0f, 0.85f, midDb);

            // Saturation warm post-filter (1.1 kHz .. 9.0 kHz)
            const float satCut = 1100.0f * std::pow(8.2f, fp.satTone);
            satLp.setLowPass(sampleRate, satCut, 0.65f);

            // Distortion anti-harshness warm cab low-pass (750 Hz .. 4.9 kHz)
            // Capped deliberately below harsh brittle fizz range!
            const float distCut = 750.0f * std::pow(6.5f, fp.distTone);
            distLp.setLowPass(sampleRate, distCut, 0.72f);
            distSubLp.setLowPass(sampleRate, 115.0f, 0.7071f);

            // Chorus bass-safe crossover (135 Hz) & BBD warmth filter (1.2 kHz .. 7.5 kHz)
            chorusXoverLp.setLowPass(sampleRate, 135.0f, 0.7071f);
            const float chWarmCut = 7500.0f * std::pow(0.16f, fp.chorusWarmth);
            chorusWarmLpL.setLowPass(sampleRate, chWarmCut, 0.65f);
            chorusWarmLpR.setLowPass(sampleRate, chWarmCut, 0.65f);

            // Phaser bass-safe sub anchor (115 Hz)
            phaserXoverLpL.setLowPass(sampleRate, 115.0f, 0.7071f);
            phaserXoverLpR.setLowPass(sampleRate, 115.0f, 0.7071f);

            // Master Silk Warmth (1.4 kHz .. 13.5 kHz) — gentle 12dB/oct analog transformer roll-off
            const float silkCut = 1400.0f * std::pow(9.6f, fp.silkTone);
            silkLpL.setLowPass(sampleRate, silkCut, 0.62f);
            silkLpR.setLowPass(sampleRate, silkCut, 0.62f);

            // Bass Mono low-end split at 140 Hz
            monoSplitLpL.setLowPass(sampleRate, 140.0f, 0.7071f);
            monoSplitLpR.setLowPass(sampleRate, 140.0f, 0.7071f);
        }

        void processSample(float monoIn, const FxParams& fp, float& outL, float& outR) noexcept
        {
            // 1. Tight Rumble HPF (clears sub-25Hz mud so bass hits harder)
            float x = hpf2.process(hpf1.process(monoIn));

            // 2. Warm Bass EQ (Low Weight + Mid Punch)
            x = lowEq.process(x);
            x = midEq.process(x);

            // 3. SATURATION (2x Oversampled Tape / Tube / MPC Console)
            if (fp.satOn && fp.satMix > 0.001f)
            {
                const float dry = x;
                const float mid = 0.5f * (satPrev + x);
                satPrev = x;
                (void)shapeSaturation(mid, fp.satMode, fp.satDrive);
                float wet = shapeSaturation(x, fp.satMode, fp.satDrive);
                // Remove any DC offset from asymmetric tube/tape waveshaping
                const float dcOut = wet - satDcX + 0.996f * satDcY;
                satDcX = wet;
                satDcY = dcOut;
                wet = satLp.process(dcOut);
                x = dry * (1.0f - fp.satMix) + wet * fp.satMix;
            }
            else
            {
                satPrev = x;
            }

            // 4. DISTORTION (Sub-Preserving, 2x Oversampled, Warm Non-Harsh Tone)
            if (fp.distOn && fp.distMix > 0.001f)
            {
                const float dry = x;
                const float cleanSub = distSubLp.process(x);
                const float mid = 0.5f * (distPrev + x);
                distPrev = x;

                (void)shapeDistortion(mid, fp.distMode, fp.distDrive);
                float wet = shapeDistortion(x, fp.distMode, fp.distDrive);

                const float dcOut = wet - distDcX + 0.996f * distDcY;
                distDcX = wet;
                distDcY = dcOut;
                wet = distLp.process(dcOut);

                // Keep a touch of rock-solid clean sub underneath heavy distortion so bass never thins out!
                wet = wet * 0.84f + cleanSub * 0.30f;
                x = dry * (1.0f - fp.distMix) + wet * fp.distMix;
            }
            else
            {
                distPrev = x;
            }

            // Enter Stereo Domain
            float l = x;
            float r = x;

            // 5. CHORUS (Bass-Safe <135Hz Mono Crossover + Warm BBD Stereo Delay)
            if (fp.chorusOn && fp.chorusMix > 0.001f && !chorusBufL.empty())
            {
                const float subLow = chorusXoverLp.process(x);
                const float hiBand = x - subLow;

                const size_t bufLen = chorusBufL.size();
                chorusBufL[chorusWritePos] = hiBand;
                chorusBufR[chorusWritePos] = hiBand;

                chorusPhase += std::clamp(fp.chorusRate, 0.08f, 6.0f) / sampleRate;
                if (chorusPhase >= 1.0f) chorusPhase -= 1.0f;

                const float lfoL = std::sin(kTwoPi * chorusPhase);
                const float lfoR = std::sin(kTwoPi * chorusPhase + kPi * 0.65f); // wide quadrature stereo

                const float baseMs = 9.5f;
                const float modMs  = 5.5f * fp.chorusDepth;
                const float dL = std::clamp((baseMs + lfoL * modMs) * 0.001f * sampleRate, 2.0f, static_cast<float>(bufLen - 3));
                const float dR = std::clamp((baseMs + lfoR * modMs) * 0.001f * sampleRate, 2.0f, static_cast<float>(bufLen - 3));

                const float wetHiL = chorusWarmLpL.process(readDelayLinear(chorusBufL, dL));
                const float wetHiR = chorusWarmLpR.process(readDelayLinear(chorusBufR, dR));

                if (++chorusWritePos >= bufLen) chorusWritePos = 0;

                const float mix = fp.chorusMix;
                l = subLow + hiBand * (1.0f - mix * 0.45f) + wetHiL * (mix * 0.85f);
                r = subLow + hiBand * (1.0f - mix * 0.45f) + wetHiR * (mix * 0.85f);
            }

            // 6. PHASER (4-Stage / 6-Stage Analog Optical All-Pass Phaser, Bass-Safe)
            if (fp.phaserOn && fp.phaserMix > 0.001f)
            {
                const float subL = phaserXoverLpL.process(l);
                const float subR = phaserXoverLpR.process(r);
                const float hiL = l - subL;
                const float hiR = r - subR;

                phaserPhase += std::clamp(fp.phaserRate, 0.05f, 8.0f) / sampleRate;
                if (phaserPhase >= 1.0f) phaserPhase -= 1.0f;

                const float lfoL = 0.5f + 0.5f * std::sin(kTwoPi * phaserPhase);
                const float lfoR = 0.5f + 0.5f * std::sin(kTwoPi * phaserPhase + 0.55f); // subtle lush stereo spread

                const float sweepSpan = 1.0f + fp.phaserDepth * 3.8f; // up to ~4.8x octave sweep
                const float minHz = std::clamp(fp.phaserCenter / std::sqrt(sweepSpan), 90.0f, 3200.0f);
                const float maxHz = std::clamp(fp.phaserCenter * std::sqrt(sweepSpan), minHz + 30.0f, 6500.0f);

                const float fL = minHz * std::pow(maxHz / minHz, lfoL);
                const float fR = minHz * std::pow(maxHz / minHz, lfoR);

                const float aL = allPassCoeff(fL);
                const float aR = allPassCoeff(fR);
                const int stages = (fp.phaserStages == 1) ? 6 : 4;
                const float fb = std::clamp(fp.phaserFeedback, -0.82f, 0.82f);

                float pL = hiL + fastTanh(phaserFbL * fb);
                float pR = hiR + fastTanh(phaserFbR * fb);
                for (int s = 0; s < stages; ++s)
                {
                    pL = phaserApL[static_cast<size_t>(s)].process(pL, aL);
                    pR = phaserApR[static_cast<size_t>(s)].process(pR, aR);
                }
                phaserFbL = pL;
                phaserFbR = pR;

                const float mix = fp.phaserMix;
                // Preserve low-end punch cleanly underneath the phaser comb notches!
                l = subL + hiL * (1.0f - mix * 0.50f) + pL * (mix * 0.72f);
                r = subR + hiR * (1.0f - mix * 0.50f) + pR * (mix * 0.72f);
            }

            // 7. Master Silk Warmth (Anti-Harshness Analog High-Cut)
            l = silkLpL.process(l);
            r = silkLpR.process(r);

            // 8. Bass Mono Tightener (<140Hz strictly mono for mix-ready Boom Bap low end)
            if (fp.subMono)
            {
                const float lowL = monoSplitLpL.process(l);
                const float lowR = monoSplitLpR.process(r);
                const float lowMono = 0.5f * (lowL + lowR);
                l = (l - lowL) + lowMono;
                r = (r - lowR) + lowMono;
            }

            // 9. Output Gain + Transparent Analog Soft-Limiter
            const float gainLin = std::pow(10.0f, fp.outputGainDb / 20.0f);
            l *= gainLin;
            r *= gainLin;

            if (fp.softLimit)
            {
                const float peak = std::max(std::abs(l), std::abs(r));
                const float attackC  = 1.0f - std::exp(-1.0f / (0.0012f * sampleRate));
                const float releaseC = 1.0f - std::exp(-1.0f / (0.085f * sampleRate));
                if (peak > limiterEnv)
                    limiterEnv += (peak - limiterEnv) * attackC;
                else
                    limiterEnv += (peak - limiterEnv) * releaseC;

                constexpr float thresh = 0.82f;
                float gr = 1.0f;
                if (limiterEnv > thresh)
                {
                    gr = thresh / limiterEnv;
                    limiterActivity = std::min(1.0f, (limiterEnv - thresh) * 3.5f);
                }
                else
                {
                    limiterActivity *= 0.996f;
                }

                // Smooth analog ceiling at -0.35 dBFS (0.96)
                l = fastTanh(l * gr * 1.05f) * 0.96f;
                r = fastTanh(r * gr * 1.05f) * 0.96f;
            }
            else
            {
                limiterActivity *= 0.995f;
                l = std::clamp(l, -1.5f, 1.5f);
                r = std::clamp(r, -1.5f, 1.5f);
            }

            outL = l;
            outR = r;
        }

        float getLimiterActivity() const noexcept { return limiterActivity; }

    private:
        float shapeSaturation(float x, int mode, float drive) const noexcept
        {
            if (mode == 0) // Warm Magnetic Tape (smooth asymmetric soft-clip + subtle even harmonics)
            {
                const float g = 1.0f + drive * 4.5f;
                const float biased = x * g + 0.08f * drive;
                const float shaped = fastTanh(biased) - fastTanh(0.08f * drive);
                return shaped * (1.0f / (1.0f + drive * 0.55f));
            }
            if (mode == 1) // Warm Triode Tube (rich 2nd harmonic warmth, silky top)
            {
                const float g = 1.0f + drive * 5.2f;
                const float v = x * g;
                const float pos = v / (1.0f + std::abs(v) * 0.85f);
                const float neg = fastTanh(v * 0.78f);
                const float shaped = (v >= 0.0f) ? pos : neg;
                return shaped * (1.0f / (1.0f + drive * 0.45f));
            }
            // Mode 2: MPC Console Transformer (tight chesty punch, controlled peaks)
            const float g = 1.0f + drive * 3.8f;
            const float v = x * g;
            const float shaped = fastTanh(v + 0.14f * v * v * fastTanh(v));
            return shaped * (1.0f / (1.0f + drive * 0.50f));
        }

        float shapeDistortion(float x, int mode, float drive) noexcept
        {
            if (mode == 0) // Analog Overdrive (smooth pedal crunch, thick mids)
            {
                const float g = 1.4f + drive * 11.0f;
                const float v = x * g;
                const float shaped = fastTanh(v * 0.85f + 0.15f * std::clamp(v, -1.5f, 1.5f));
                return shaped * 0.78f;
            }
            if (mode == 1) // Warm Woolly Fuzz (thick asymmetrical fuzz, smooth low-end growl)
            {
                const float g = 1.8f + drive * 16.0f;
                const float v = x * g + 0.18f * drive;
                const float s = fastTanh(v);
                const float folded = s - 0.18f * s * s * s;
                return folded * 0.76f;
            }
            if (mode == 2) // Lo-Fi 12B (SP-1200 / MPC60 warm sampler crunch)
            {
                // Downsample smoothly from 44.1k down to ~11kHz + 12-bit -> 7-bit warm quantization
                const float srRatio = 1.0f + drive * 3.4f;
                lofiCounter += 1.0f;
                if (lofiCounter >= srRatio)
                {
                    lofiCounter -= srRatio;
                    const float bits = 12.0f - drive * 4.5f;
                    const float steps = std::pow(2.0f, bits - 1.0f);
                    const float pre = fastTanh(x * (1.2f + drive * 2.4f));
                    lofiHoldSample = std::round(pre * steps) / steps;
                }
                return lofiHoldSample * 0.92f;
            }
            // Mode 3: Fat Hard Clip (aggressive Boom Bap punch with soft-knee shoulders)
            const float g = 1.6f + drive * 14.0f;
            const float v = x * g;
            const float clip = std::clamp(v, -1.0f, 1.0f);
            // Blend 65% hard clip + 35% tanh so corners stay punchy without harsh aliasing
            return (0.65f * clip + 0.35f * fastTanh(v)) * 0.74f;
        }

        float readDelayLinear(const std::vector<float>& buf, float delaySamples) const noexcept
        {
            const size_t len = buf.size();
            float readPos = static_cast<float>(chorusWritePos) - delaySamples;
            while (readPos < 0.0f) readPos += static_cast<float>(len);
            const size_t idx0 = static_cast<size_t>(readPos) % len;
            const size_t idx1 = (idx0 + 1) % len;
            const float frac = readPos - std::floor(readPos);
            return buf[idx0] * (1.0f - frac) + buf[idx1] * frac;
        }

        float allPassCoeff(float freqHz) const noexcept
        {
            const float tanVal = std::tan(kPi * std::clamp(freqHz, 60.0f, sampleRate * 0.40f) / sampleRate);
            return (tanVal - 1.0f) / (tanVal + 1.0f);
        }

        float sampleRate = 44100.0f;

        Biquad hpf1, hpf2;
        Biquad lowEq, midEq;
        Biquad satLp, distLp, distSubLp;
        Biquad chorusXoverLp, chorusWarmLpL, chorusWarmLpR;
        Biquad phaserXoverLpL, phaserXoverLpR;
        Biquad silkLpL, silkLpR;
        Biquad monoSplitLpL, monoSplitLpR;

        std::vector<float> chorusBufL, chorusBufR;
        size_t chorusWritePos = 0;
        float chorusPhase = 0.0f;

        std::array<AllPass1, 6> phaserApL, phaserApR;
        float phaserFbL = 0.0f, phaserFbR = 0.0f;
        float phaserPhase = 0.0f;

        float satPrev = 0.0f, distPrev = 0.0f;
        float satDcX = 0.0f, satDcY = 0.0f;
        float distDcX = 0.0f, distDcY = 0.0f;
        float lofiHoldSample = 0.0f, lofiCounter = 0.0f;

        float limiterEnv = 0.0f;
        float limiterActivity = 0.0f;
    };
}
