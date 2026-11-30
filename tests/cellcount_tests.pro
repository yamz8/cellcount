QT += core gui qml quick quickcontrols2 testlib dbus concurrent
CONFIG += c++20 testcase
TARGET = cellcount_tests
TEMPLATE = app

INCLUDEPATH += ../src
DEFINES += CELLCOUNT_SOURCE_DIR=\\\"$$PWD/..\\\"

HEADERS += \
    synthetic.h \
    ../src/backend.h \
    ../src/canvas.h \
    ../src/detect.h \
    ../src/filepicker.h \
    ../src/markericon.h \
    ../src/painter.h \
    ../src/session.h \
    ../src/spacekey.h \
    ../src/theme.h \
    ../src/translator.h

SOURCES += \
    cellcount_tests.cpp \
    ../src/backend.cpp \
    ../src/canvas.cpp \
    ../src/detect.cpp \
    ../src/markericon.cpp \
    ../src/painter.cpp \
    ../src/session.cpp \
    ../src/spacekey.cpp \
    ../src/theme.cpp \
    ../src/translator.cpp

RESOURCES += ../src/resources.qrc
