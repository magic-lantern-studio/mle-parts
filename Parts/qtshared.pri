# Settings shared by the Qt libraries that are not loaded at run time (qtmref,
# qtrole, qtset and qtstage) and by their test programs. There is no CMake
# build of these. Build and install the Magic Lantern core libraries and the
# Qt Runtime Engine before them.

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# These libraries are for the Qt variant of the playprint Runtime Engine.
DEFINES += MLE_QT MLE_DIGITAL_PLAYPRINT

DEFINES += \
    MLE_NOT_UTIL_DLL MLE_NOT_MATH_DLL MLE_NOT_DWP_DLL MLE_NOT_DPP_DLL \
    MLE_NOT_RUNTIME_DLL MLE_NOT_PROPERTY_DLL MLE_NOT_2DROLE_DLL

# The Debug libraries are named with a "d".
CONFIG(debug, debug|release) {
    DEFINES += MLE_DEBUG
    LIB_SUFFIX = d
}

# MLE_ROOT, /opt/MagicLantern if not set, has the other libraries and takes
# the install.
MLE_ROOT = $$(MLE_ROOT)
isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

INCLUDEPATH += $$MLE_ROOT/include /usr/local/include
