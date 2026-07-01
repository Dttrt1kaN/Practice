QT += testlib core
QT -= gui

TEMPLATE = app
TARGET = test_inter


CONFIG += console testcase
CONFIG -= app_bundle

win32:CONFIG += console

SOURCES += tst_test_int.cpp \
           ../TEST/TEST.cpp

HEADERS += ../TEST/CLass.h

INCLUDEPATH += $$PWD/../TEST

QMAKE_LFLAGS += -mconsole
