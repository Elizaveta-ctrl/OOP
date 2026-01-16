TEMPLATE = app
TARGET = CourseWorkQT
QT += core gui widgets sql
CONFIG += c++17
# Пути для инклюдов
INCLUDEPATH += .
SOURCES += \
    DBaseManager.cpp \
    main.cpp \
    mainwindow.cpp \
    BirthDate.cpp \
    Contact.cpp \
    ContactManager.cpp

HEADERS += \
    DBaseManager.h \
    mainwindow.h \
    BirthDate.h \
    Contact.h \
    ContactManager.h

FORMS += \
    mainwindow.ui

TRANSLATIONS += \
    PhoneBook_ru_RU.ts

CONFIG += lrelease
CONFIG += embed_translations

# Флаги компилятора
QMAKE_CXXFLAGS += -std=c++17 -Wall -Wextra

# Настройки отладки
CONFIG(debug, debug|release) {
    TARGET = $$join(TARGET,,,debug)
    QMAKE_CXXFLAGS += -g
} else {
    QMAKE_CXXFLAGS += -O2
}
