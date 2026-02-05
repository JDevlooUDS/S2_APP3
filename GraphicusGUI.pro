TEMPLATE = vcapp
TARGET = GraphicusGUI
CONFIG += warn_on qt debug windows console
HEADERS += ./header/canevas.h ./header/vecteur.hpp ./header/couche.h ./header/forme.h ./header/coordonnee.h ./header/carre.h ./header/cercle.h ./header/rectangle.h
SOURCES += graphicus-03.cpp ./src/couche.cpp ./src/canevas.cpp ./src/forme.cpp ./src/carre.cpp ./src/cercle.cpp ./src/rectangle.cpp
INCLUDEPATH += ./lib ./header ./src
LIBS += ./lib/graphicusGUI.lib
QT += widgets