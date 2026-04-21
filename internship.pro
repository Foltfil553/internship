QT += core gui sql xml widgets

CONFIG += c++14 console
CONFIG -= app_bundle

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    databaseworker.cpp \
    importdialog.cpp \
    main.cpp \
    mainwindow.cpp \
    recordeditdialog.cpp \
    recordtablemodel.cpp

HEADERS += \
    databaseworker.h \
    importdialog.h \
    mainwindow.h \
    recordeditdialog.h \
    recordtablemodel.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
