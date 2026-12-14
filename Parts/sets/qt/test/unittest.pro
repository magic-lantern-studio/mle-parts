QT += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = unittest
TEMPLATE = app

include($$PWD/../../../qtshared.pri)

# The library is in the src folder beside the build folder of this program,
# as the subdirs project arranges.
unix:!macx: LIBS += \
        -L$$OUT_PWD/../src -lqtset$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib/mle/qt -lqtstage$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib/runtime -lmlert$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib -lplayprint$$LIB_SUFFIX -ldpp$$LIB_SUFFIX -ldwp$$LIB_SUFFIX \
        -lmlmath$$LIB_SUFFIX -lmlutil$$LIB_SUFFIX

unix: QMAKE_RPATHDIR += $$OUT_PWD/../src $$MLE_ROOT/lib/mle/qt $$MLE_ROOT/lib/runtime $$MLE_ROOT/lib

INCLUDEPATH += $$PWD/../include

SOURCES += \
    main.cpp \
    rtestubs.cpp
