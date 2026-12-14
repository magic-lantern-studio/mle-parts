QT += core gui

TARGET = unittest
TEMPLATE = app

include($$PWD/../../../qtshared.pri)

# The library is in the src folder beside the build folder of this program,
# as the subdirs project arranges.
unix:!macx: LIBS += \
        -L$$OUT_PWD/../src -lqtrole$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib/mle/qt -lqtmref$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib/mle/qt -lqtset$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib/mle/qt -lqtstage$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib/runtime -lmlert$$LIB_SUFFIX \
        -L$$MLE_ROOT/lib -lplayprint$$LIB_SUFFIX -ldpp$$LIB_SUFFIX -ldwp$$LIB_SUFFIX \
        -lmlmath$$LIB_SUFFIX -lmlutil$$LIB_SUFFIX -lpng

unix: QMAKE_RPATHDIR += $$OUT_PWD/../src $$MLE_ROOT/lib/mle/qt $$MLE_ROOT/lib/runtime $$MLE_ROOT/lib

INCLUDEPATH += $$PWD/../include $$PWD/../../common/include

SOURCES += \
    main.cpp \
    rtestubs.cpp

unix {
    copyfiles.commands = cp $$PWD/wwlogo.png wwlogo.png
}

QMAKE_EXTRA_TARGETS += copyfiles
POST_TARGETDEPS += copyfiles
