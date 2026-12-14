# Settings shared by the Qt actors projects. The install lists are those of
# the CMake build.

PART_GROUP = actors

PART_HEADERS = \
    $$PWD/../../../common/include/mle/escapea.h \
    $$PWD/../../../common/include/mle/MleEscapeActor.h \
    $$PWD/../../../common/include/mle/3dcama.h \
    $$PWD/../../../common/include/mle/Mle3dCameraActor.h \
    $$PWD/../../../common/include/mle/2dimga.h \
    $$PWD/../../../common/include/mle/Mle2dImageActor.h

PART_WORKPRINTS = \
    $$PWD/../../../workprints/Mle3dCameraActor.wpd \
    $$PWD/../../../workprints/Mle3dCameraActor.wpa \
    $$PWD/../../../workprints/MleEscapeActor.wpd \
    $$PWD/../../../workprints/MleEscapeActor.wpa \
    $$PWD/../../../workprints/Mle2dImgActor.wpd \
    $$PWD/../../../workprints/Mle2dImgActor.wpa

include($$PWD/../../../../parts.pri)

INCLUDEPATH += \
    $$PWD/../../../common/include
