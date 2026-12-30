# video examples

## Module purpose

Video containers, frames, processing and playback

## Required installation feature

Install the SDK with the `video` feature selected; these examples are then staged under `<version>/examples/video/`.

## Primary namespace

`com::srishticpp::video`

## Start here

[`com/example/video/capabilities/VideoCapabilitiesDemo.cpp`](com/example/video/capabilities/VideoCapabilitiesDemo.cpp) — what this runtime's video stack supports.

## Examples by capability

### capabilities

Ask what the platform supports before depending on it.

- [`com/example/video/capabilities/VideoCapabilitiesDemo.cpp`](com/example/video/capabilities/VideoCapabilitiesDemo.cpp) — what this runtime's video stack supports.
- [`com/example/video/capabilities/VideoProbeDemo.cpp`](com/example/video/capabilities/VideoProbeDemo.cpp) — read a container's header without decoding any media.

### decode

Read an encoded stream into frames or samples.

- [`com/example/video/decode/VideoAsyncReadDemo.cpp`](com/example/video/decode/VideoAsyncReadDemo.cpp) — queue reads on a worker thread, collect futures in order.
- [`com/example/video/decode/VideoReadDemo.cpp`](com/example/video/decode/VideoReadDemo.cpp) — decode a file frame by frame and print timing.

### encode

Write frames or samples into an encoded stream.

- [`com/example/video/encode/VideoWriteDemo.cpp`](com/example/video/encode/VideoWriteDemo.cpp) — synthesize a moving gradient and write an SRV clip.

### performance

Avoid the copy, or the work, when it is not needed.

- [`com/example/video/performance/VideoZeroCopyDemo.cpp`](com/example/video/performance/VideoZeroCopyDemo.cpp) — adopt caller-owned arrays and read planes without copies.

### pipeline

Chain stages into one processing run.

- [`com/example/video/pipeline/VideoPipelineDemo.cpp`](com/example/video/pipeline/VideoPipelineDemo.cpp) — compose per-frame processing once, apply it per frame.
- [`com/example/video/pipeline/VideoSyncDemo.cpp`](com/example/video/pipeline/VideoSyncDemo.cpp) — drive presentation decisions from a manual clock.

### processing

Transform the data: convert, trim, mix, resample, scale.

- [`com/example/video/processing/VideoConvertDemo.cpp`](com/example/video/processing/VideoConvertDemo.cpp) — one-call transcoding with progress reporting.
- [`com/example/video/processing/VideoFrameRateDemo.cpp`](com/example/video/processing/VideoFrameRateDemo.cpp) — retime a clip onto a different output grid.
- [`com/example/video/processing/VideoThumbnailDemo.cpp`](com/example/video/processing/VideoThumbnailDemo.cpp) — seek into a file and save one frame as a PNG.

### provider

Add a format of the application's own.

- [`com/example/video/provider/CustomVideoFormatDemo.cpp`](com/example/video/provider/CustomVideoFormatDemo.cpp) — implementing a provider that reads a video format of your own.

## APIs demonstrated

`AsyncVideoReader`, `Duration`, `File`, `FrameRate`, `FrameRateConversionMethod`, `ImageIO`, `Long`, `MediaClock`, `MediaSynchronizer`, `SyncDecision`, `TimeBase`, `VideoCapabilities`, `VideoCodec`, `VideoContainer`, `VideoFrame`, `VideoIO`, `VideoMedia`, `VideoMediaInput`, `VideoMediaProvider`, `VideoMediaSink`, `VideoMetadata`, `VideoPipeline`, `VideoPixelFormat`, `VideoProcessor`, `VideoProgressListener`, `VideoReader`, `VideoSource`, `VideoTime`, `VideoTrack`, `VideoTranscodeOptions`, `VideoTranscoder`, `VideoWriterBuilder`

## Dependencies

These examples also use: [`audio`](../audio/), [`collection`](../collection/), [`compute`](../compute/), [`concurrent`](../concurrent/), [`image`](../image/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target VideoCapabilitiesDemo
../build/video/VideoCapabilitiesDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/video/VideoCapabilitiesDemo` becomes `../build/video/Release/VideoCapabilitiesDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/video/capabilities/VideoCapabilitiesDemo.cpp -o VideoCapabilitiesDemo && ./VideoCapabilitiesDemo
```
