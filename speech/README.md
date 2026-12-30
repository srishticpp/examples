# speech examples

## Module purpose

Text to speech and speech recognition

## Required installation feature

Install the SDK with the `speech` feature selected; these examples are then staged under `<version>/examples/speech/`.

## Primary namespace

`com::srishticpp::speech`

## Start here

[`com/example/speech/SpeakDemo.cpp`](com/example/speech/SpeakDemo.cpp) — read a sentence aloud from a console program -- no window, no event loop -- and wait for the report.

## Examples by capability

### speech

Everything this module does; it is small enough to keep flat.

- [`com/example/speech/SpeakDemo.cpp`](com/example/speech/SpeakDemo.cpp) — read a sentence aloud from a console program -- no window, no event loop -- and wait for the report.
- [`com/example/speech/DictateDemo.cpp`](com/example/speech/DictateDemo.cpp) — listen for one sentence at the microphone, printing the recognizer's guesses and then what it heard. _(needs a person at the machine)_

## APIs demonstrated

`RecognitionError`, `RecognitionState`, `SpeechRecognizer`, `SpeechState`, `SpeechSynthesizer`, `Voice`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/speech/DictateDemo.cpp` — waits for a person at the machine.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target SpeechSpeakDemo
../build/speech/SpeechSpeakDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/speech/SpeechSpeakDemo` becomes `../build/speech/Release/SpeechSpeakDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/speech/SpeakDemo.cpp -o SpeechSpeakDemo && ./SpeechSpeakDemo
```
