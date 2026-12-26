# BASS-X2 — Hip Hop & Boom Bap Analog Bass VST3

**BASS-X2** je analogni bass VST3 (i Standalone) sintisajzer dizajniran za **Windows 11**, specijalno ugođen za **Hip Hop i Boom Bap** produkciju — sa zvukovima koji su **tvrdi i udarni, ali topli i nikad reski**, uz **3D hardversko UI sučelje izrađeno u Blenderu** i **50 tvorničkih preseta**.

---

## Glavne značajke / Key Features

### Sound Engine ("Tvrdi, ali ne reski")
- **Dual PolyBLEP Anti-Aliased Oscillators (OSC 1 & OSC 2)**:
  - Valni oblici: `Sine`, `Triangle`, `Sawtooth`, `Square/Pulse`, `Warm Mix` (Boom Bap hibrid), `FM Wood` (električni/akustični/Rhodes drveni udar) i `Organ` (Hammond drawbars).
  - Kontrole: `Octave (-2..+2)`, `Semi`, `Shape/PW`, `Detune`, `Level`, `Phase Lock`, `Analog Drift` (suptilna organska toplina), `Thump` (drveni/MPC low-passed transient udar bez oštrih klikova).
- **Dedicated Phase-Locked Sub Oscillator & Punch Pitch Envelope**:
  - Čvrsti fazno zaključani Sub (`-1 Oct`, `-2 Oct`, `0 Oct`) u modovima `Pure Sine`, `Warm Tri` i `Fat Sub`.
  - Namjenski **Punch Pitch Envelope** (`0..+36 st`, `5..260 ms`) za 808 udarce i tvrde Boom Bap bas linije.
- **2x Oversampled ZDF Moog Analog Ladder Filter & Warmth EQ**:
  - Nagibi: `24dB Ladder`, `18dB Acid`, `12dB Warm`.
  - **Bass Comp** (čuva duboki sub čak i kod jake rezonancije), `Cutoff`, `Resonance`, pre-filter `Drive`, `Env Amt`, `Keytrack`, `Vel -> Filter`.
  - **Silk Warmth** (anti-harshness analogni HF filter za uklanjanje oštrine/reskosti), **Low Weight** (68 Hz Pultec toplina) i **Mid Punch** (310 Hz karakter).
- **Envelopes, Play Modes & Mod LFO**:
  - Neovisni analogni **Amp ADSR** (+ Velocity) i **Filter ADSR** (+ Legato Retrig).
  - Načini sviranja: `MONO`, `LEGATO` (sa memorijom nota za glatke klizne bas linije), `POLY`, podesivi `Glide (0..500 ms)` i `Pitch Bend (±2 / 5 / 7 / 12 st)`.
  - **Mod LFO** (`Sine`, `Tri`, `Saw`, `S&H`) s opcijom **BPM Tempo Sync** i rutiranjem na `Filter`, `Pitch`, `Amp` ili `Shape`.

### Character FX Rack & Master
1. **SATURATION** *(MPC Pad ON/OFF)* — 2x oversamplirana analogna saturacija u 3 moda: `Tape`, `Tube` i `MPC Console` (`Drive`, `Tone`, paralelni `Mix`).
2. **DISTORTION** *(MPC Pad ON/OFF)* — 2x oversamplirana distorzija s očuvanjem čistog sub basa i toplim anti-reskim filterom u 4 moda: `Overdrive`, `Warm Fuzz`, `Lo-Fi 12B` (SP-1200/MPC60 crunch) i `Fat Clip` (`Drive`, `Tone`, paralelni `Mix`).
3. **BBD STEREO CHORUS** *(MPC Pad ON/OFF)* — Juno-inspirirani topli stereo chorus s ugrađenim **Bass-Safe (>135 Hz)** crossoverom tako da duboki bas uvijek ostaje čvrst u monu (`Rate`, `Depth`, `Warmth`, `Mix`).
4. **ANALOG PHASER** *(MPC Pad ON/OFF)* — Optički `4-Stage` / `6-Stage` stereo all-pass phaser sa saturiranim feedbackom i zaštitom dubokog basa (`Rate`, `Depth`, `Feedback`, `Center`, `Mix`).
5. **MASTER OUTPUT** — `Output Gain`, `Rumble HPF (18..60 Hz)`, `Bass Mono (<140 Hz)` prekidač, transparentni **Analog Soft-Limiter**, stereo LED VU metar i live OLED osciloskop.

---

## 50 Hip Hop & Boom Bap Preseta

| Kategorija | Broj | Preseti |
|---|---|---|
| **BOOM BAP** | 10 | `01. NYC Boom Bap Sub` — `10. Basement Tape` |
| **808 & SUB** | 8 | `11. Hard 808 Knock` — `18. Kick-Tail Sub` |
| **MOOG / WEST** | 8 | `19. G-Funk Moog` — `26. Studio 24dB Growl` |
| **DARK & GRIT** | 8 | `27. Iron Fist Bass` — `34. Alleyway Menace` |
| **CHORUS / PHASER** | 8 | `35. Juno Velvet Bass` — `42. Dub Phased Sub` |
| **SAMPLED / E-BASS** | 8 | `43. Vintage P-Bass` — `50. Cassette Bounce` |

---

## Blender 3D UI Pipeline

Cijelo hardversko UI sučelje generirano je i izrenderirano u **Blenderu 4.x (Cycles)** sa studijskom 3-point rasvjetom:
- `assets/blender/bass_x2_ui.blend` — glavna 3D Blender scena (možeš je otvoriti i prilagođavati u Blenderu).
- `assets/blender/generate_ui.py` — proceduralna Blender Python skripta koja gradi i renderira:
  - `assets/ui/bg_panel.png` (`2400×1440` @2x HiDPI prednja ploča od brušenog aluminija s drvenim stranicama od oraha, udubljenim modulima, OLED staklom i vijcima)
  - `knob_large_strip.png`, `knob_medium_strip.png`, `knob_fx_strip.png` (61-frame 3D filmstrip potenciometri sa shadow-catcher sjenama)
  - `toggle_off.png` / `toggle_on.png` (3D kromirani prekidači)
  - `pad_{sat,dist,chorus,phaser}_{off,on}.png` (3D osvijetljeni MPC gumeni padovi)

Ponovno renderiranje iz Blendera:
```bash
blender --background --python assets/blender/generate_ui.py
```

---

## Build i instalacija na Windows 11

### Opcija 1: Automatski Windows 11 Build putem GitHub Actions
Repozitorij sadrži `.github/workflows/build-windows.yml` koji na `windows-latest` (MSVC 2022 x64) automatski kompajlira `BASS-X2.vst3` i `BASS-X2.exe`, pokreće verifikaciju svih 50 preseta i pakira gotov `BASS-X2-Windows11-x64.zip` artefakt spreman za preuzimanje.

### Opcija 2: Lokalni Build na Windows 11
Preduvjeti: **CMake 3.22+** i **Visual Studio 2022 (Desktop development with C++)**.
1. Pokreni `build_windows.bat` (ili u terminalu):
   ```bat
   cmake -B build-win -G "Visual Studio 17 2022" -A x64
   cmake --build build-win --config Release --target BASS_X2_VST3 BASS_X2_Standalone -- /m
   ```
2. Kopiraj generirani folder:
   `build-win\BASS_X2_artefacts\Release\VST3\BASS-X2.vst3`
   u standardnu Windows 11 VST3 mapu:
   `C:\Program Files\Common Files\VST3\`
3. Pokreni rescan VST3 plugina u svom DAW-u (FL Studio, Ableton Live, Cubase, Reaper, Studio One, Akai MPC).