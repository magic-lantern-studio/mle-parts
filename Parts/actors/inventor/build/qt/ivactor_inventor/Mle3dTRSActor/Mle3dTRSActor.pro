MLE_FLAVOR = inventor
TARGET = Mle3dTRSActor

include(../../actors.pri)

SOURCES += \
    $$PWD/../../../../../common/src/3dtrsa.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/3dtrsa.h
