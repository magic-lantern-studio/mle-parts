#-------------------------------------------------
#
# Project created by QtCreator 2017-05-24T09:05:10
#
#-------------------------------------------------

QT += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

include($$PWD/../../../qtshared.pri)

TARGET = qtstage$$LIB_SUFFIX
TEMPLATE = lib

DEFINES += QTSTAGE_LIBRARY

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

#INCLUDEPATH += $$PWD/../include
INCLUDEPATH += $$PWD/../include

SOURCES += qtstage.cpp \
           qtstagewindow.cpp \
           qtrenderer.cpp \
           closeeventfilter.cpp

HEADERS += $$PWD/../include/qtstage.h\
           $$PWD/../include/qtstage_global.h \
           $$PWD/../include/qtstagewindow.h \
           $$PWD/../include/qtrenderer.h \
           $$PWD/../include/closeeventfilter.h

# Default rules for deployment, into MLE_ROOT. As in the other libraries, no
# dependency on a Magic Lantern library is recorded: a program links with all
# that it needs.
unix {
    target.path = $$MLE_ROOT/lib/mle/qt
    headers.path = $$MLE_ROOT/include/mle/qt
    headers.files = $$HEADERS
    INSTALLS += target headers
}
