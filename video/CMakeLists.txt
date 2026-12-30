# com::srishticpp::video -- containers, decode/encode, processing, pipelines.
# Support is capability-based: query VideoCapabilities::current() before
# assuming a codec or container. The SRV and AVI containers plus the RAW codec
# are always built in; hardware H.264 appears where the platform provides it.
#
# Every example lives in its package tree, com/example/video/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(VideoCapabilitiesDemo com/example/video/capabilities/VideoCapabilitiesDemo.cpp)
srishti_example(VideoProbeDemo        com/example/video/capabilities/VideoProbeDemo.cpp)
srishti_example(VideoReadDemo         com/example/video/decode/VideoReadDemo.cpp)
srishti_example(VideoAsyncReadDemo    com/example/video/decode/VideoAsyncReadDemo.cpp)
srishti_example(VideoWriteDemo        com/example/video/encode/VideoWriteDemo.cpp)
srishti_example(VideoConvertDemo com/example/video/processing/VideoConvertDemo.cpp
                                 com/example/video/processing/PrintProgress.cpp)
srishti_example(VideoFrameRateDemo    com/example/video/processing/VideoFrameRateDemo.cpp)
srishti_example(VideoThumbnailDemo    com/example/video/processing/VideoThumbnailDemo.cpp)
srishti_example(VideoPipelineDemo     com/example/video/pipeline/VideoPipelineDemo.cpp)
srishti_example(VideoSyncDemo         com/example/video/pipeline/VideoSyncDemo.cpp)
srishti_example(VideoZeroCopyDemo     com/example/video/performance/VideoZeroCopyDemo.cpp)
srishti_example(VideoCustomFormatDemo com/example/video/provider/CustomVideoFormatDemo.cpp
                                      com/example/video/provider/GreyVideo.cpp
                                      com/example/video/provider/GreyVideoProvider.cpp)
