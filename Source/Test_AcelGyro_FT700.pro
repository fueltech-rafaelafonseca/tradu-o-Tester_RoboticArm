include(Utils/Utils.pro)

TEMPLATE = subdirs

SUBDIRS += \
    Devices \
    Interface \
    Utils

QT += core gui qml quick
CONFIG += c++17


TRANSLATIONS = \
    translations/FTTraduz_pt.ts \
    translations/FTTraduz_en.ts \
    translations/FTTraduz_es.ts
