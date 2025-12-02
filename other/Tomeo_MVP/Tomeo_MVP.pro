QT       += core gui multimedia multimediawidgets widgets

CONFIG += c++17 console  # MSVC 调试输出

TARGET = Tomeo_MVP
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    camerawidget.cpp \
    photomanager.cpp \
    historydialog.cpp

HEADERS += \
    mainwindow.h \
    camerawidget.h \
    photomanager.h \
    historydialog.h

FORMS += \
    mainwindow.ui \
    historydialog.ui

RESOURCES += resources.qrc

# RC_ICONS += images/app.ico

# 修复资源 .o 失败
QMAKE_CLEAN += *.o *.obj debug/Release
