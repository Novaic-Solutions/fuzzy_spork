QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Actions/action.cpp \
    Actions/conditionalaction.cpp \
    Actions/imageaction.cpp \
    Actions/keyboardaction.cpp \
    Actions/monitoraction.cpp \
    Actions/mouseaction.cpp \
    Config/barterconfig.cpp \
    Config/processconfig.cpp \
    Imaging/gameImage.cpp \
    Imaging/imageSearch.cpp \
    Imaging/screenImage.cpp \
    Inputs/keyboard.cpp \
    Inputs/mouse.cpp \
    Items/barteritem.cpp \
    Items/item.cpp \
    Items/procitem.cpp \
    Config/actionserializer.cpp \
    Config/configserializer.cpp \
    Items/transaction.cpp \
    Items/workitem.cpp \
    Monitors/monitorevent.cpp \
    Monitors/monitorrequest.cpp \
    Runners/monitorrunner.cpp \
    Runners/worker.cpp \
    datacreate.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Actions/action.hpp \
    Actions/conditionalaction.hpp \
    Actions/imageaction.hpp \
    Actions/keyboardaction.hpp \
    Actions/monitoraction.hpp \
    Actions/mouseaction.hpp \
    Config/barterconfig.hpp \
    Config/processconfig.hpp \
    DataObjects.hpp \
    Items/barteritem.hpp \
    Items/item.hpp \
    Items/procitem.hpp \
    Config/actionserializer.hpp \
    Config/configserializer.hpp \
    Items/transaction.hpp \
    Items/workitem.hpp \
    Monitors/monitorevent.hpp \
    Monitors/monitorrequest.hpp \
    Imaging/gameImage.hpp \
    Imaging/imageSearch.hpp \
    Imaging/screenImage.hpp \
    Inputs/keyboard.hpp \
    Inputs/mouse.hpp \
    Runners/monitorrunner.hpp \
    Runners/worker.hpp \
    datacreate.hpp \
    mainwindow.hpp


FORMS += \
    mainwindow.ui

INCLUDEPATH += \
    D:\Programming\libraries\QT_OpenCV\install\include \
    D:\Programming\libraries\jsoncpp\include

LIBS += D:\Programming\libraries\QT_OpenCV\bin\libopencv_core455.dll
LIBS += D:\Programming\libraries\QT_OpenCV\bin\libopencv_highgui455.dll
LIBS += D:\Programming\libraries\QT_OpenCV\bin\libopencv_imgcodecs455.dll
LIBS += D:\Programming\libraries\QT_OpenCV\bin\libopencv_imgproc455.dll
LIBS += D:\Programming\libraries\QT_OpenCV\bin\libopencv_features2d455.dll
LIBS += D:\Programming\libraries\QT_OpenCV\bin\libopencv_calib3d455.dll
LIBS += D:\Programming\libraries\jsoncpp\bin\libjsoncpp.dll
LIBS += -lGdi32



# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    .gitignore \
    actions.json \
    config.json \
    processing.json


