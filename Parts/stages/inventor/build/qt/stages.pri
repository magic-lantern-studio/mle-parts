# Settings shared by the Qt stages projects. The install lists are those of
# the CMake build.

PART_GROUP = stages

PART_HEADERS = \
    $$PWD/../../include/mle/MleIvStage.h \
    $$PWD/../../include/mle/ivstage.h \
    $$PWD/../../include/mle/MleIvStageInterface.h
PART_HEADERS += $$PWD/../../include/mle/QtStageWindow.h

include($$PWD/../../../../parts.pri)

INCLUDEPATH += \
    $$PWD/../../include \
    $$PWD/../../../../roles/inventor/include \
    $$PWD/../../../../roles/common/include \
    $$PWD/../../../../sets/inventor

QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-parameter -Wno-unused-but-set-parameter
