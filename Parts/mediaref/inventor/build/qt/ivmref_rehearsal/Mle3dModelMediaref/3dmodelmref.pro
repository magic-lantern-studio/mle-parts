MLE_FLAVOR = rehearsal
TARGET = Mle3dModelMediaRef

include(../../mediaref.pri)

SOURCES += \
    $$PWD/../../../../MleIv3dModelMediaRef.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/3dmodelm.h \
    $$PWD/../../../../../common/include/mle/Mle3dModelMediaRef.h
