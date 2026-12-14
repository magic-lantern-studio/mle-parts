# Settings shared by the Qt builds of the parts that are loaded at run time.
# A project sets MLE_FLAVOR (runtime, rehearsal or inventor) and TARGET before
# including, by way of its group's file, this one. Build and install the Magic
# Lantern core libraries and the Qt Runtime Engine before building a part.

TEMPLATE = lib
# A part is a module, such as Mle3dRole.so: no "lib" prefix, no version.
CONFIG += c++11 plugin no_plugin_name_prefix

# The parts are built for the Qt variant of the Runtime Engine.
QT += widgets

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DEFINES += MLE_QT MLE_SOQT

# The linkage definitions of the libraries and the parts. They only matter to
# the headers, so every part passes all of them.
DEFINES += \
    MLE_NOT_UTIL_DLL MLE_NOT_MATH_DLL MLE_NOT_DWP_DLL MLE_NOT_RUNTIME_DLL \
    MLE_NOT_PROPERTY_DLL MLE_NOT_IVSTAGE_DLL \
    MLE_NOT_CARRIER_DLL MLE_NOT_3DTRANSFORMCARRIER_DLL MLE_NOT_3DCAMERACARRIER_DLL \
    MLE_NOT_2DROLE_DLL MLE_NOT_2DIMAGEROLE_DLL MLE_NOT_3DROLE_DLL \
    MLE_NOT_2DSET_DLL MLE_NOT_3DSET_DLL \
    MLE_NOT_2DIMAGEACTOR_DLL MLE_NOT_3DCAMERAACTOR_DLL MLE_NOT_ESCAPEACTOR_DLL \
    MLE_NOT_2DIMAGEMEDIAREF_DLL MLE_NOT_3DMODELMEDIAREF_DLL \
    MLE_NOT_3DCOLORMAPMEDIAREF_DLL MLE_NOT_3DTEXTUREMAPMEDIAREF_DLL

equals(MLE_FLAVOR, runtime): DEFINES += MLE_DIGITAL_PLAYPRINT
else: DEFINES += MLE_DIGITAL_WORKPRINT
equals(MLE_FLAVOR, rehearsal): DEFINES += MLE_REHEARSAL

# The Debug module is named with a "d", so that both can be installed.
CONFIG(debug, debug|release) {
    TARGET = $${TARGET}d
    DEFINES += MLE_DEBUG
}

# MLE_ROOT, /opt/MagicLantern if not set, has the libraries and takes the
# install.
MLE_ROOT = $$(MLE_ROOT)
isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

INCLUDEPATH += $$MLE_ROOT/include /usr/local/include

macx {
    # Set the LFLAGS so that dynamic libraries behave like Linux DSOs.
    QMAKE_LFLAGS += -undefined suppress -flat_namespace
}

# Default rules for deployment, into MLE_ROOT, where the CMake build installs
# too: install one build or the other, not both.
unix {
    target.path = $$MLE_ROOT/lib/$$MLE_FLAVOR
    headers.path = $$MLE_ROOT/include/mle
    headers.files = $$PART_HEADERS
    INSTALLS += target headers
    !isEmpty(PART_WORKPRINTS) {
        workprints.path = $$MLE_ROOT/include/Parts/$$PART_GROUP/workprints
        workprints.files = $$PART_WORKPRINTS
        INSTALLS += workprints
    }
}
