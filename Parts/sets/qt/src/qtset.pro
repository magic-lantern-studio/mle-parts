#-------------------------------------------------
#
# Project created by QtCreator 2017-06-12T13:47:12
#
#-------------------------------------------------

QT       += widgets opengl

include($$PWD/../../../qtshared.pri)

TARGET = qtset$$LIB_SUFFIX
TEMPLATE = lib

DEFINES += QTSET_LIBRARY

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

INCLUDEPATH += $$PWD/../include $$PWD/../../common/include \
               $$PWD/../../../roles/common/include


SOURCES += qtset.cpp \
           qt2dset.cpp

HEADERS += $$PWD/../include/qtset.h \
           $$PWD/../include/qt2dset.h \
           $$PWD/../include/qtset_global.h

WORKPRINTS += $$PWD/../workprints/MleQt2dSet.wpf \
              $$PWD/../workprints/MleQt3dSet.wpf

# Default rules for deployment, into MLE_ROOT. As in the other libraries, no
# dependency on a Magic Lantern library is recorded: a program links with all
# that it needs.
unix {
    target.path = $$MLE_ROOT/lib/mle/qt
    headers.path = $$MLE_ROOT/include/mle/qt
    headers.files = $$HEADERS
    workprints.path = $$MLE_ROOT/include/Parts/sets/workprints
    workprints.files = $$WORKPRINTS
    INSTALLS += target headers workprints
}
