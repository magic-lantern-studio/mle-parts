MLE_FLAVOR = inventor
TARGET = MleEscapeActor

include(../../actors.pri)

SOURCES += \
    $$PWD/../../../../../common/src/escapea.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/escapea.h \
    $$PWD/../../../../../common/include/mle/MleEscapeActor.h
