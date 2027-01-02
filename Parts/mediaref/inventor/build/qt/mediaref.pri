# Settings shared by the Qt mediaref projects. The install lists are those of
# the CMake build.

PART_GROUP = mediaref

PART_HEADERS = \
    $$PWD/../../../common/include/mle/3dcomapm.h \
    $$PWD/../../../common/include/mle/3dmodelm.h \
    $$PWD/../../../common/include/mle/3dtexmpm.h \
    $$PWD/../../../common/include/mle/imagmref.h \
    $$PWD/../../../common/include/mle/Mle2dImageMediaRef.h \
    $$PWD/../../../common/include/mle/Mle3dColorMapMediaRef.h \
    $$PWD/../../../common/include/mle/Mle3dModelMediaRef.h \
    $$PWD/../../../common/include/mle/Mle3dTextureMapMediaRef.h \
    $$PWD/../../../common/include/mle/Mle3dColorMapMediaRefInterface.h \
    $$PWD/../../../common/include/mle/Mle3dModelMediaRefInterface.h \
    $$PWD/../../../common/include/mle/Mle3dTextureMapMediaRefInterface.h \
    $$PWD/../../../common/include/mle/MleImageMediaRefInterface.h

include($$PWD/../../../../parts.pri)

# The sources come before MLE_ROOT, which may have the headers of an older install.
INCLUDEPATH = \
    $$PWD/../../../common/include \
    $$PWD/../.. \
    $$INCLUDEPATH
