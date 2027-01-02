# Settings shared by the Qt actors projects. The install lists are those of
# the CMake build.

PART_GROUP = actors

PART_HEADERS = \
    $$PWD/../../../common/include/mle/escapea.h \
    $$PWD/../../../common/include/mle/MleEscapeActor.h \
    $$PWD/../../../common/include/mle/3dcama.h \
    $$PWD/../../../common/include/mle/Mle3dCameraActor.h \
    $$PWD/../../../common/include/mle/2dimga.h \
    $$PWD/../../../common/include/mle/Mle2dImageActor.h \
    $$PWD/../../../common/include/mle/3dmodela.h \
    $$PWD/../../../common/include/mle/3dtransa.h \
    $$PWD/../../../common/include/mle/3dposa.h \
    $$PWD/../../../common/include/mle/3dtrsa.h

PART_WORKPRINTS = \
    $$PWD/../../../workprints/Mle3dCameraActor.wpd \
    $$PWD/../../../workprints/Mle3dCameraActor.wpa \
    $$PWD/../../../workprints/MleEscapeActor.wpd \
    $$PWD/../../../workprints/MleEscapeActor.wpa \
    $$PWD/../../../workprints/Mle2dImgActor.wpd \
    $$PWD/../../../workprints/Mle2dImgActor.wpa \
    $$PWD/../../../workprints/Mle3dModelActor.wpd \
    $$PWD/../../../workprints/Mle3dModelActor.wpa \
    $$PWD/../../../workprints/Mle3dTransformActor.wpd \
    $$PWD/../../../workprints/Mle3dTransformActor.wpa \
    $$PWD/../../../workprints/Mle3dPOSActor.wpd \
    $$PWD/../../../workprints/Mle3dPOSActor.wpa \
    $$PWD/../../../workprints/Mle3dTRSActor.wpd \
    $$PWD/../../../workprints/Mle3dTRSActor.wpa

include($$PWD/../../../../parts.pri)

# The sources come before MLE_ROOT, which may have the headers of an older install.
INCLUDEPATH = \
    $$PWD/../../../common/include \
    $$INCLUDEPATH
