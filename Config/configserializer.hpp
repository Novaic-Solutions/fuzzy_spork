
#ifndef CONFIGSERIALIZER_H
#define CONFIGSERIALIZER_H

#include <iostream>
#include "json/value.h"
#include "json/reader.h"
#include <sstream>
#include <fstream>
#include <QMap>
#include <QVector>
#include <QString>
#include <QDir>
#include "DataObjects.hpp"
#include "Imaging/gameImage.hpp"
#include "Items/item.hpp"
#include "Items/procitem.hpp"
#include "Imaging/imageSearch.hpp"
#include "Inputs/mouse.hpp"
#include "Inputs/keyboard.hpp"
#include "processconfig.hpp"
#include "barterconfig.hpp"

/*
 * Images to add:
 *  Ash_Plywood
 *  Birch_Plywood
 *  Brass
 *  Bronze
 *  Cedar_Plywood
 *  Fir_Plywood
 *  Inv_Maple_Plank
 *  Inv_Maple_Plywood
 *  Inv_Pine_Plank
 *  Inv_Pine_Plywood
 *  Maple_Plywood
 *  Pine_Plywood
 *
 *
 */

class ConfigSerializer : public QObject
{
    Q_OBJECT

    private:
        //--------------------------------------------------------------
        // Not sure if it would be beneficial to make the different
        // objects into shared pointers or not.
        //--------------------------------------------------------------
        //QMap<QString, QMap<QString, Item*>>     itemObjects;
        //QMap<QString, QMap<QString, GameImage>> barterImages;

        //-----------------------------------------------
        // All GameImage objects that are preloaded
        //-----------------------------------------------
        QMap<QString, GameImage*>               imageObjects;

        //-----------------------------------------------
        // Set of RECT objects for window locations
        //-----------------------------------------------
        QMap<QString, RECT>                     locations;
        QMap<QString, POINT>                    clickPoints;

        //----------------------------------------------------
        // These are set up after the config file is loaded,
        // not from data held in the config
        //----------------------------------------------------
        QString                                 fileLocation;
        QString                                 currentDirectory;
        Json::Value                             configFileJson;

        ProcessConfig*                           processConfig;
        BarterConfig*                            barterConfig;


        void loadObjects();
        //void loadProcessing();
        //void loadBartering();
        //void loadBarterImages();

    public:
        ConfigSerializer(QString fileLocation);
        ~ConfigSerializer();

        void load();
        void reload();

        GameImage* getImage(QString imageName, QString type, bool copy);
        bool    checkImageExists(QString imageName);
        Item*   getItemObject(QString taskSetType, QString itemName, bool copy);
        RECT    getLocation(QString locationName);
        RECT    createNewRect(int left, int top, int right, int bottom);
        BarterConfig* getBarterConfig();
        ProcessConfig* getProcessConfig();

    signals:
        void sendOutput(QString output);
};

#endif // CONFIGSERIALIZER_H
