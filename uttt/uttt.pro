QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    boardwidget.cpp \
    cellbutton.cpp \
    main.cpp \
    mainwindow.cpp \
    smallboardwidget.cpp \
    superboardwidget.cpp \
    ttt_logic.cpp \
    ult_ttt.cpp \

HEADERS += \
    boardwidget.hh \
    cellbutton.hh \
    mainwindow.hh \
    smallboardwidget.hh \
    superboardwidget.hh \
    ttt_logic.hh \
    ult_ttt.hh \

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
