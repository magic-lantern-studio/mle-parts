MLE_FLAVOR = rehearsal
TARGET = Mle2dImgActor

include(../../actors.pri)

SOURCES += \
    $$PWD/../../../../../common/src/2dimga.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/2dimga.h \
    $$PWD/../../../../../common/include/mle/Mle2dImageActor.h
