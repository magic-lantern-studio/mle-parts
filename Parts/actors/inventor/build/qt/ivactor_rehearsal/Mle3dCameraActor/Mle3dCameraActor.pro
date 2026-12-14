MLE_FLAVOR = rehearsal
TARGET = Mle3dCameraActor

include(../../actors.pri)

SOURCES += \
    $$PWD/../../../../../common/src/3dcama.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/3dcama.h \
    $$PWD/../../../../../common/include/mle/Mle3dCameraActor.h
