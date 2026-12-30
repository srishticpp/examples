# com::srishticpp::audio -- decode, encode, process, play, and capture audio.
# Codec and device support is capability-based: the playback/capture examples
# degrade gracefully when no backend or device is present, and the codec
# examples check AudioIO::canRead/canWrite first.
#
# Every example lives in its package tree, com/example/audio/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(AudioProbeDemo      com/example/audio/capabilities/ProbeDemo.cpp)
srishti_example(AudioDevicesDemo    com/example/audio/capabilities/DevicesDemo.cpp)
srishti_example(AudioReadDemo       com/example/audio/decode/ReadDemo.cpp)
srishti_example(AudioWriteDemo      com/example/audio/encode/WriteDemo.cpp)
srishti_example(AudioConvertDemo    com/example/audio/processing/ConvertDemo.cpp)
srishti_example(AudioTrimDemo       com/example/audio/processing/TrimDemo.cpp)
srishti_example(AudioMixDemo        com/example/audio/processing/MixDemo.cpp)
srishti_example(AudioResampleDemo   com/example/audio/processing/ResampleDemo.cpp)
srishti_example(AudioPlayDemo       com/example/audio/playback/PlayDemo.cpp)
srishti_example(AudioStreamPlayDemo com/example/audio/playback/StreamPlayDemo.cpp)
srishti_example(AudioRecordDemo     com/example/audio/capture/RecordDemo.cpp)
srishti_example(AudioEngineDemo     com/example/audio/engine/EngineDemo.cpp)
srishti_example(AudioCustomFormatDemo com/example/audio/provider/CustomAudioFormatDemo.cpp
                                      com/example/audio/provider/ByteSound.cpp
                                      com/example/audio/provider/ByteSoundProvider.cpp)
