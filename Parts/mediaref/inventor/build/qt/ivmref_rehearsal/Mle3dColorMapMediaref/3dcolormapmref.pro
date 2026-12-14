MLE_FLAVOR = rehearsal
TARGET = Mle3dColorMapMediaRef

include(../../mediaref.pri)

SOURCES += \
    $$PWD/../../../../MleIv3dColorMapMediaRef.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/3dcomapm.h \
    $$PWD/../../../../../common/include/mle/Mle3dColorMapMediaRef.h
