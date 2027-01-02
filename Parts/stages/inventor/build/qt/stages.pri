# Settings shared by the Qt stages projects. The install lists are those of
# the CMake build.

PART_GROUP = stages

PART_HEADERS = \
    $$PWD/../../include/mle/MleIvStage.h \
    $$PWD/../../include/mle/ivstage.h \
    $$PWD/../../include/mle/MleIvStageInterface.h
PART_HEADERS += $$PWD/../../include/mle/QtStageWindow.h

include($$PWD/../../../../parts.pri)

# The sources come before MLE_ROOT, which may have the headers of an older install.
INCLUDEPATH = \
    $$PWD/../../include \
    $$PWD/../../../../roles/inventor/include \
    $$PWD/../../../../roles/common/include \
    $$PWD/../../../../sets/inventor \
    $$INCLUDEPATH

QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-parameter -Wno-unused-but-set-parameter
