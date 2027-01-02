# Settings shared by the Qt roles projects. The install lists are those of
# the CMake build.

PART_GROUP = roles

PART_HEADERS = \
    $$PWD/../../../common/include/mle/2dimgd.h \
    $$PWD/../../../common/include/mle/2drole.h \
    $$PWD/../../../common/include/mle/3danimd.h \
    $$PWD/../../../common/include/mle/3danimrc.h \
    $$PWD/../../../common/include/mle/3dbboxc.h \
    $$PWD/../../../common/include/mle/3dcamarc.h \
    $$PWD/../../../common/include/mle/3dcamc.h \
    $$PWD/../../../common/include/mle/3dcamclc.h \
    $$PWD/../../../common/include/mle/3dcamfvc.h \
    $$PWD/../../../common/include/mle/3dcamtc.h \
    $$PWD/../../../common/include/mle/3dcharrc.h \
    $$PWD/../../../common/include/mle/3dcomapc.h \
    $$PWD/../../../common/include/mle/3dgeomrc.h \
    $$PWD/../../../common/include/mle/3dgeorwc.h \
    $$PWD/../../../common/include/mle/3dltac.h \
    $$PWD/../../../common/include/mle/3dltdc.h \
    $$PWD/../../../common/include/mle/3dltic.h \
    $$PWD/../../../common/include/mle/3dltsc.h \
    $$PWD/../../../common/include/mle/3dlttc.h \
    $$PWD/../../../common/include/mle/3dmatlrc.h \
    $$PWD/../../../common/include/mle/3dmodelc.h \
    $$PWD/../../../common/include/mle/3dnodetc.h \
    $$PWD/../../../common/include/mle/3dpickc.h \
    $$PWD/../../../common/include/mle/3drendc.h \
    $$PWD/../../../common/include/mle/3drgeomc.h \
    $$PWD/../../../common/include/mle/3drstylc.h \
    $$PWD/../../../common/include/mle/3dscenec.h \
    $$PWD/../../../common/include/mle/3dtexmpc.h \
    $$PWD/../../../common/include/mle/3dtextrc.h \
    $$PWD/../../../common/include/mle/3dtranrc.h \
    $$PWD/../../../common/include/mle/3dtransc.h \
    $$PWD/../../../common/include/mle/Mle2dImageRole.h \
    $$PWD/../../../common/include/mle/Mle2dRole.h \
    $$PWD/../../../common/include/mle/Mle3dRole.h \
    $$PWD/../../../common/include/mle/Mle3dColorMapCarrier.h \
    $$PWD/../../../common/include/mle/Mle3dModelCarrier.h \
    $$PWD/../../../common/include/mle/Mle3dTextureMapCarrier.h \
    $$PWD/../../../common/include/mle/Mle3dTransformCarrier.h \
    $$PWD/../../../common/include/mle/Mle3dCameraCarrier.h \
    $$PWD/../../../common/include/mle/paletted.h \
    $$PWD/../../../common/include/mle/Mle2dRoleInterface.h \
    $$PWD/../../../common/include/mle/Mle2dImgRoleInterface.h \
    $$PWD/../../../common/include/mle/Mle2dSetInterface.h \
    $$PWD/../../../common/include/mle/Mle3dRoleInterface.h \
    $$PWD/../../../common/include/mle/Mle3dSetInterface.h \
    $$PWD/../../include/mle/MleIv3dRole.h \
    $$PWD/../../include/mle/MleIv3dRoleInterface.h

PART_WORKPRINTS = \
    $$PWD/../../../workprints/Mle3dRole.wpd \
    $$PWD/../../../workprints/Mle2dImgRole.wpd

include($$PWD/../../../../parts.pri)

# The sources come before MLE_ROOT, which may have the headers of an older install.
INCLUDEPATH = \
    $$PWD/../../../common/include \
    $$PWD/../../include \
    $$PWD/../../../../sets/inventor \
    $$PWD/../../../../mediaref/common/include \
    $$PWD/../../../../stages/inventor/include \
    $$PWD/../../../../actors/common/include \
    $$INCLUDEPATH
