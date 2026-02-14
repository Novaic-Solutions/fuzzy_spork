#ifndef PROCESSCONFIG_HPP
#define PROCESSCONFIG_HPP

#include <QString>
#include <QMap>
#include "json/json.h"
#include "Items/item.hpp"
#include "Items/procitem.hpp"



class ProcessConfig
{
    private:
        QMap<QString, Item*> processItems;
        QMap<QString, GameImage*> imageObjects;

        QString fileLocation;
        QString currentFolder;


    public:
        ProcessConfig(){};
        ProcessConfig(QString fileLocation);

        void loadProcessConfig(Json::Value config);
        bool checkImageExists(QString imageName);
        GameImage* getImage(QString imageName, bool copy);
        Item* getItem(QString itemName, bool copy);
};

#endif // PROCESSCONFIG_HPP
