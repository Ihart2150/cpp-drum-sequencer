# C++ Tone Generator

A small command-line program written in C++17 that generates a pure sine-wave tone at any frequency and saves it as a `.wav` file. It uses no audio libraries: the samples and the WAV file header are both written by hand.

## Build

```
g++ -std=c++17 -Wall -Wextra -o tone main.cpp wav.cpp
```

## Usage

```
./tone frequency_hz seconds out.wav
```

Examples:

```
./tone 440 2 a440.wav        # A note, 2 seconds
./tone 261.63 2 c4.wav       # middle C
./tone 100 1 low.wav         # low rumble
```

Open the resulting file in any audio player.

## How it works

- **Samples:** the tone is a sine wave, `amplitude * sin(2 * pi * frequency * t)`, calculated once per sample at 44,100 samples per second.
- **Format:** mono, 16-bit PCM, written at half of full volume.
- **Fade:** the first and last 10 milliseconds fade in and out, so the tone does not click when it starts and stops.
- **WAV header:** written byte by byte in `wav.cpp`, so it does not depend on struct padding or the endianness of the machine.
- **Input checks:** the program rejects non-numeric input and durations over 60 seconds. It also rejects frequencies at or above 22,050 Hz, which is half the sample rate (the Nyquist limit). Higher frequencies cannot be represented at 44.1 kHz and would alias to a lower pitch.

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Command-line parsing and tone generation |
| `wav.cpp` / `wav.hpp` | WAV file writer |

## Possible next steps

- Add square, triangle, and sawtooth waveforms
- Mix several frequencies together to make chords
- Add an envelope (attack and decay) to shape the sound
