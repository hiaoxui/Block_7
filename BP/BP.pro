#-------------------------------------------------
#
# Project created by QtCreator 2015-12-12T10:17:22
#
#-------------------------------------------------

QT       += core

QT       -= gui

TARGET = BP
CONFIG   += console
CONFIG   -= app_bundle

TEMPLATE = app


SOURCES += main.cpp \
    deal.cpp \
    evalue.cpp \
    play.cpp \
    table.cpp \
    process.cpp \
    neuron.cpp

HEADERS += \
    card.h \
    deal.h \
    evalue.h \
    play.h \
    table.h \
    process.h \
    neuron.h \
    base.h

QMAKE_CXXFLAGS += -std=c++0x
