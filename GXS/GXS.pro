#-------------------------------------------------
#
# Project created by QtCreator 2016-01-12T21:22:06
#
#-------------------------------------------------

QT       += core

QT       -= gui

TARGET = GXS
CONFIG   += console
CONFIG   -= app_bundle

TEMPLATE = app


SOURCES += main.cpp \
    card.cpp \
    deal.cpp \
    evalue.cpp \
    gametree.cpp \
    greedy.cpp \
    neuralnet.cpp \
    play.cpp \
    process.cpp \
    statement.cpp \
    table.cpp

DISTFILES += \
    GXS.pro.user

HEADERS += \
    card.hpp \
    deal.hpp \
    evalue.hpp \
    gametree.hpp \
    greedy.hpp \
    neuralnet.hpp \
    neuron.h \
    play.hpp \
    process.hpp \
    statement.hpp \
    table.hpp

QMAKE_CXXFLAGS += -std=c++0x
