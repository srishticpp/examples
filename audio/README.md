# audio examples

## Module purpose

Audio formats, codecs, capture, processing and playback

## Required installation feature

Install the SDK with the `audio` feature selected; these examples are then staged under `<version>/examples/audio/`.

## Primary namespace

`com::srishticpp::audio`

## Start here

[`com/example/audio/capabilities/ProbeDemo.cpp`](com/example/audio/capabilities/ProbeDemo.cpp) — read a file header without decoding the audio.

## Examples by capability

### capabilities

Ask what the platform supports before depending on it.

- [`com/example/audio/capabilities/DevicesDemo.cpp`](com/example/audio/capabilities/DevicesDemo.cpp) — list the output and input endpoints the backend reports.
- [`com/example/audio/capabilities/ProbeDemo.cpp`](com/example/audio/capabilities/ProbeDemo.cpp) — read a file header without decoding the audio.

### capture

Record from an input device.

- [`com/example/audio/capture/RecordDemo.cpp`](com/example/audio/capture/RecordDemo.cpp) — capture a few seconds from the default input to a file.

### decode

Read an encoded stream into frames or samples.

- [`com/example/audio/decode/ReadDemo.cpp`](com/example/audio/decode/ReadDemo.cpp) — decode a file into an immutable Audio value and print its shape.

### encode

Write frames or samples into an encoded stream.

- [`com/example/audio/encode/WriteDemo.cpp`](com/example/audio/encode/WriteDemo.cpp) — synthesize a tone and encode it to a WAV file.

### engine

Drive the real-time processing graph.

- [`com/example/audio/engine/EngineDemo.cpp`](com/example/audio/engine/EngineDemo.cpp) — build a small node graph and render it offline to a file.

### playback

Send audio to an output device.

- [`com/example/audio/playback/PlayDemo.cpp`](com/example/audio/playback/PlayDemo.cpp) — decode a whole file and play it through the default device.
- [`com/example/audio/playback/StreamPlayDemo.cpp`](com/example/audio/playback/StreamPlayDemo.cpp) — play a file by streaming from disk (no full decode).

### processing

Transform the data: convert, trim, mix, resample, scale.

- [`com/example/audio/processing/ConvertDemo.cpp`](com/example/audio/processing/ConvertDemo.cpp) — decode any supported file and re-encode it to FLAC.
- [`com/example/audio/processing/MixDemo.cpp`](com/example/audio/processing/MixDemo.cpp) — sum two files into one, each at a chosen gain.
- [`com/example/audio/processing/ResampleDemo.cpp`](com/example/audio/processing/ResampleDemo.cpp) — change the sample rate of a file.
- [`com/example/audio/processing/TrimDemo.cpp`](com/example/audio/processing/TrimDemo.cpp) — keep a time range of a file and write it back out.

### provider

Add a format of the application's own.

- [`com/example/audio/provider/CustomAudioFormatDemo.cpp`](com/example/audio/provider/CustomAudioFormatDemo.cpp) — implementing a provider that reads a sound format of your own.

## APIs demonstrated

`Audio`, `AudioBuilder`, `AudioChannelLayout`, `AudioDecoder`, `AudioDevice`, `AudioEngine`, `AudioFileFormat`, `AudioIO`, `AudioInfo`, `AudioMedia`, `AudioMediaProvider`, `AudioMixInput`, `AudioPlaybackState`, `AudioPlayer`, `AudioPlayerNode`, `AudioProcessor`, `AudioRecorder`, `AudioStreamPlayer`, `AudioStreamPlayerState`, `AudioSystem`, `AudioWriteOptions`, `Duration`, `File`, `Integer`, `Long`, `Thread`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target AudioProbeDemo
../build/audio/AudioProbeDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/audio/AudioProbeDemo` becomes `../build/audio/Release/AudioProbeDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/audio/capabilities/ProbeDemo.cpp -o AudioProbeDemo && ./AudioProbeDemo
```
