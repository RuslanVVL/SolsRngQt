QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    gearsdialog.cpp \
    inventorydialog.cpp \
    main.cpp \
    mainwindow.cpp \
    potionsdialog.cpp

HEADERS += \
    gearsdialog.h \
    inventorydialog.h \
    mainwindow.h \
    potionsdialog.h \
    sols_core.hpp

FORMS += \
    gearsdialog.ui \
    inventorydialog.ui \
    mainwindow.ui \
    potionsdialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
win32-msvc*: QMAKE_CXXFLAGS += /utf-8
