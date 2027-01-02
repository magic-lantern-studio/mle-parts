# Settings shared by the Qt sets projects. The install lists are those of
# the CMake build.

PART_GROUP = sets

PART_HEADERS = \
    $$PWD/../../mle/iv2dset.h \
    $$PWD/../../mle/iv3dset.h \
    $$PWD/../../mle/Mle2dSet.h \
    $$PWD/../../mle/Mle3dSet.h \
    $$PWD/../../mle/MleIv3dSetInterface.h

PART_WORKPRINTS = \
    $$PWD/../../workprints/MleIv2dSet.wpf \
    $$PWD/../../workprints/MleIv3dSet.wpf

include($$PWD/../../../../parts.pri)

# The sources come before MLE_ROOT, which may have the headers of an older install.
INCLUDEPATH = \
    $$PWD/../.. \
    $$PWD/../../../../stages/inventor/include \
    $$PWD/../../../../roles/inventor/include \
    $$PWD/../../../../roles/common/include \
    $$INCLUDEPATH
