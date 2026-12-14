MLE_FLAVOR = rehearsal
TARGET = MleImageMediaRef

include(../../mediaref.pri)

SOURCES += \
    $$PWD/../../../../MleIv2dImageMediaRef.cxx

HEADERS += \
    $$PWD/../../../../../common/include/mle/imagmref.h \
    $$PWD/../../../../../common/include/mle/Mle2dImageMediaRef.h
