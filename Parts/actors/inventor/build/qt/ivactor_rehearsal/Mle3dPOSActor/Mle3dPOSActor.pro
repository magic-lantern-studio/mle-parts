MLE_FLAVOR = rehearsal
TARGET = Mle3dPOSActor

include(../../actors.pri)

SOURCES += \
    $$PWD/../../../../../common/src/3dposa.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/3dposa.h
