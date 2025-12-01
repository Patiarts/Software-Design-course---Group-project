QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

INCLUDEPATH += src/view src/model src/controller

# Build directory configuration
DESTDIR = build
OBJECTS_DIR = build/obj
MOC_DIR = build/moc
RCC_DIR = build/rcc
UI_DIR = build/ui

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/view/datechoicewidget.cpp \
    src/view/linegraph.cpp \
    src/view/main.cpp \
    src/view/mainwindow.cpp \
    src/view/racergraph.cpp \
    src/view/racerwidget.cpp \
    src/model/http-client.cpp \
    src/model/traffic.cpp \
    src/model/weather.cpp \
    src/controller/app_controller.cpp \

HEADERS += \
    src/view/datechoicewidget.h \
    src/view/linegraph.h \
    src/view/mainwindow.h \
    src/view/racergraph.h \
    src/view/racerwidget.h \
    src/model/http-client.h \
    src/model/traffic.h \
    src/model/weather.h \
    src/controller/app_controller.h \

FORMS += \
    src/view/mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
