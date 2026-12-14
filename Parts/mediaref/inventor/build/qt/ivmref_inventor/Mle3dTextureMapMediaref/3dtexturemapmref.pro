MLE_FLAVOR = inventor
TARGET = Mle3dTextureMapMediaRef

include(../../mediaref.pri)

SOURCES += \
    $$PWD/../../../../MleIv3dTextureMapMediaRef.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/3dtexmpm.h \
    $$PWD/../../../../../common/include/mle/Mle3dTextureMapMediaRef.h
