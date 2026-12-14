MLE_FLAVOR = rehearsal
TARGET = MleIvStage

include(../stages.pri)

SOURCES += \
    $$PWD/../../../src/antirot.cxx \
    $$PWD/../../../src/CubeDragger.cxx \
    $$PWD/../../../src/CubeManip.cxx \
    $$PWD/../../../src/ivstage.cxx \
    $$PWD/../../../src/MultiSearchAction.cxx \
    $$PWD/../../../src/Nudger.cxx \
    $$PWD/../../../src/Snapper.cxx \
    $$PWD/../../../src/Source.cxx \
    $$PWD/../../../src/SpotMarker.cxx \
    $$PWD/../../../src/Target.cxx \
    $$PWD/../../../src/QtStageWindow.cxx

HEADERS += \
    $$PWD/../../../include/mle/MleIvStage.h \
    $$PWD/../../../include/mle/ivstage.h \
    $$PWD/../../../include/mle/QtStageWindow.h
