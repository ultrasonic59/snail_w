#-------------------------------------------------
#
# Project created by QtCreator 2014-05-23T17:51:21
#
#-------------------------------------------------

QT       = core gui opengl serialport widgets network

win32: {
#    QT += winextras
#    DEFINES += WINDOWS
#    QMAKE_LFLAGS += "-Wl,--large-address-aware"
#    QMAKE_CFLAGS += -std=c11
#    QMAKE_CXXFLAGS_DEBUG += -g3 -pg -std=c++14
#    QMAKE_LFLAGS_DEBUG += -pg -lgmon
}

unix:!macx {
    DEFINES += UNIX #GL_GLEXT_PROTOTYPES
    QMAKE_LFLAGS += "-Wl,-rpath,\'\$$ORIGIN/libs\'"
}

contains(QT_CONFIG, opengles.) {
    warning("GL ES detected. VAO will be disabled.")
    DEFINES += GLES
    INSTALLS += target
    target.path = /home/pi
}

TARGET = Candle2
TEMPLATE = app
VERSION = 1.0.0
RC_ICONS += images/candle.ico

DEFINES += sNan=\"65536\"
DEFINES += APP_VERSION=\\\"$$VERSION\\\"

#TRANSLATIONS += translations/candle_en.ts translations/candle_ru.ts translations/candle_es.ts translations/candle_fr.ts translations/candle_pt.ts


INCLUDEPATH +=  ../qt_win_snail/candle \
                ../qt_win_snail/candle/drawers \
                ../qt_win_snail/candle/parser \
                ../qt_win_snail/candle/tables \
                ../qt_win_snail/candle/utils \
                ../qt_win_snail/candle/widgets \
                ../qt_win_snail/candle/interface \
                ../qt_win_snail/candle/GrIP \
                ../qt_win_snail/candle/protocol

SOURCES += ../qt_win_snail/candle/main.cpp\
        ../qt_win_snail/candle/candlemain.cpp \
    ../qt_win_snail/candle/frmsettings.cpp \
    ../qt_win_snail/candle/frmabout.cpp \
    ../qt_win_snail/candle/drawers/gcodedrawer.cpp \
    ../qt_win_snail/candle/drawers/heightmapborderdrawer.cpp \
    ../qt_win_snail/candle/drawers/heightmapgriddrawer.cpp \
    ../qt_win_snail/candle/drawers/heightmapinterpolationdrawer.cpp \
    ../qt_win_snail/candle/drawers/origindrawer.cpp \
    ../qt_win_snail/candle/drawers/shaderdrawable.cpp \
    ../qt_win_snail/candle/drawers/tooldrawer.cpp \
    ../qt_win_snail/candle/parser/arcproperties.cpp \
    ../qt_win_snail/candle/parser/gcodeparser.cpp \
    ../qt_win_snail/candle/parser/gcodepreprocessorutils.cpp \
    ../qt_win_snail/candle/parser/gcodeviewparse.cpp \
    ../qt_win_snail/candle/parser/linesegment.cpp \
    ../qt_win_snail/candle/parser/pointsegment.cpp \
    ../qt_win_snail/candle/tables/gcodetablemodel.cpp \
    ../qt_win_snail/candle/tables/heightmaptablemodel.cpp \
    ../qt_win_snail/candle/widgets/colorpicker.cpp \
    ../qt_win_snail/candle/widgets/combobox.cpp \
    ../qt_win_snail/candle/widgets/groupbox.cpp \
    ../qt_win_snail/candle/widgets/scrollarea.cpp \
    ../qt_win_snail/candle/widgets/styledtoolbutton.cpp \
    ../qt_win_snail/candle/widgets/widget.cpp \
    ../qt_win_snail/candle/widgets/glwidget.cpp \
    ../qt_win_snail/candle/widgets/slider.cpp \
    ../qt_win_snail/candle/widgets/sliderbox.cpp \
    ../qt_win_snail/candle/drawers/selectiondrawer.cpp \
    ../qt_win_snail/candle/widgets/comboboxkey.cpp \
    ../qt_win_snail/candle/protocol/grbl1_1.cpp \
    ../qt_win_snail/candle/interface/SerialInterface.cpp \
    ../qt_win_snail/candle/GrIP/CRC.c \
    ../qt_win_snail/candle/candlemain_heightmap.cpp \
    ../qt_win_snail/candle/candlemain_jogcontrol.cpp \
    ../qt_win_snail/candle/candlemain_processresponse.cpp \
    ../qt_win_snail/candle/candlemain_settings.cpp \
    ../qt_win_snail/candle/candlemain_util.cpp \
    ../qt_win_snail/candle/candlemain_event.cpp \
    ../qt_win_snail/candle/GrIP/GrIP.cpp \
    ../qt_win_snail/candle/nantmpprovider.cpp

HEADERS  += ../qt_win_snail/candle/candlemain.h \
    ../qt_win_snail/candle/frmsettings.h \
    ../qt_win_snail/candle/frmabout.h \
    ../qt_win_snail/candle/drawers/gcodedrawer.h \
    ../qt_win_snail/candle/drawers/heightmapborderdrawer.h \
    ../qt_win_snail/candle/drawers/heightmapgriddrawer.h \
    ../qt_win_snail/candle/drawers/heightmapinterpolationdrawer.h \
    ../qt_win_snail/candle/drawers/origindrawer.h \
    ../qt_win_snail/candle/drawers/shaderdrawable.h \
    ../qt_win_snail/candle/drawers/tooldrawer.h \
    ../qt_win_snail/candle/parser/arcproperties.h \
    ../qt_win_snail/candle/parser/gcodeparser.h \
    ../qt_win_snail/candle/parser/gcodepreprocessorutils.h \
    ../qt_win_snail/candle/parser/gcodeviewparse.h \
    ../qt_win_snail/candle/parser/linesegment.h \
    ../qt_win_snail/candle/parser/pointsegment.h \
    ../qt_win_snail/candle/tables/gcodetablemodel.h \
    ../qt_win_snail/candle/tables/heightmaptablemodel.h \
    ../qt_win_snail/candle/utils/interpolation.h \
    ../qt_win_snail/candle/utils/util.h \
    ../qt_win_snail/candle/widgets/colorpicker.h \
    ../qt_win_snail/candle/widgets/combobox.h \
    ../qt_win_snail/candle/widgets/groupbox.h \
    ../qt_win_snail/candle/widgets/scrollarea.h \
    ../qt_win_snail/candle/widgets/styledtoolbutton.h \
    ../qt_win_snail/candle/widgets/widget.h \
    ../qt_win_snail/candle/widgets/glwidget.h \
    ../qt_win_snail/candle/widgets/slider.h \
    ../qt_win_snail/candle/widgets/sliderbox.h \
    ../qt_win_snail/candle/drawers/selectiondrawer.h \
    ../qt_win_snail/candle/widgets/comboboxkey.h \
    ../qt_win_snail/candle/protocol/grbl1_1.h \
    ../qt_win_snail/candle/interface/SerialInterface.h \
    ../qt_win_snail/candle/GrIP/CRC.h \
    ../qt_win_snail/candle/GrIP/GrIP.h \
    ../qt_win_snail/candle/utils/safequeue.h \
    ../qt_win_snail/candle/nantmpprovider.h

FORMS    += ../qt_win_snail/candle/candlemain.ui \
    ../qt_win_snail/candle/frmsettings.ui \
    ../qt_win_snail/candle/frmabout.ui \
    ../qt_win_snail/candle/widgets/sliderbox.ui

DEFINES += _USE_MATH_DEFINES

RESOURCES += \
    ../qt_win_snail/candle/shaders.qrc \
    ../qt_win_snail/candle/images.qrc

CONFIG += c++14
