# Srishti Image V1 example. Backend selection (CPU/GPU) is entirely internal.
#
# This group builds against an installed SDK that provides the `image` component.
#
# Every example lives in its package tree, com/example/image/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(ImageDemo com/example/image/ImageDemo.cpp)
srishti_example(ImageBarcodeDemo com/example/image/barcode/BarcodeDemo.cpp)
