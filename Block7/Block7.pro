#-------------------------------------------------
#
# Project created by QtCreator 2015-12-11T14:33:10
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Block7
TEMPLATE = app


SOURCES += main.cpp \
    mainwindow.cpp \
    card.cpp \
    gametable.cpp \
    cardforcopy.cpp \
    selectmode.cpp \
    view_account.cpp \
    account.cpp \
    account_manager.cpp \
    createdialog.cpp \
    deletedialog.cpp \
    expertai.cpp \
    ai.cpp \
    settingsdialog.cpp \
    neuron.cpp

HEADERS  += \
    mainwindow.h \
    base.h \
    gametable.h \
    card.h \
    cardforcopy.h \
    selectmode.h \
    view_account.h \
    account_manager.h \
    deletedialog.h \
    createdialog.h \
    account.h \
    expertai.h \
    ai.h \
    settingsdialog.h \
    neuron.h

FORMS    += \
    settingsdialog.ui

CONFIG += c++17

RESOURCES += \
    card.qrc

DISTFILES +=
