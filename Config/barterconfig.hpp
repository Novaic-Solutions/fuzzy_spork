#ifndef BARTERCONFIG_HPP
#define BARTERCONFIG_HPP

#include <QString>
#include <QMap>
#include "json/json.h"
#include "Imaging/gameImage.hpp"
#include "Items/item.hpp"
#include "Items/barteritem.hpp"


class BarterConfig
{
    private:
        QString fileLocation;
        POINT BarterWindow;

        // Images of the Items from the Bartering Menu.
        // Used for determining available barters and
        // creating transactions
        QMap<QString, GameImage*> menuItemImages;

        // Images of the items held in Ilya and on the boat.
        // Used for loading  and unloading the items.
        QMap<QString, GameImage*> storageItemImages;

        // Images of the items inside of the player inventory.
        // These are used for selling the items.
        QMap<QString, GameImage*> inventoryItemImages;

        // Images used for the ship storage
        QMap<QString ,GameImage*> shipStorageImages;


        QMap<QString, GameImage*> uiImages;
        QMap<QString, QMap<QString, Item*>> barterItems;
        QMap<QString, QMap<QString, POINT>> uiPoints;
        QMap<QString, QList<RECT>> itemRows;
        QMap<QString, QList<QString>> barterItemsByGrade;

        void loadBarteringImages(Json::Value config);
        void loadBarteringUiPoints(Json::Value config);
        void loadBarteringItemRows(Json::Value config);
        void loadBarteringItems(Json::Value config);

    public:
        ~BarterConfig();
        BarterConfig(){};
        BarterConfig(QString fileLocation);

        void loadBarterConfig(Json::Value config);
        void setBarterWindow(POINT coords);

        GameImage* getMenuItemImage(QString itemName);
        GameImage* getStorageItemImage(QString itemName);
        GameImage* getInventoryItemImage(QString itemName);
        GameImage* getShipStorageImage(QString itemName);
        GameImage* getUiImage(QString imageName);
        POINT getUiPoint(QString pointName, QString selection);
        POINT getGradeToLevelTier(QString grade);
        POINT getWindowTopLeft();

        QList<RECT> getItemRow(QString rowName);
        QList<QString> getBarterItemsByGrade(QString grade);
        QMap<QString, QList<RECT>> getItemRows();
        QMap<QString, QList<QString>> getAllBarterItemsByGrade();

        bool checkImageExists(QString imageName);


        // Create copies
        GameImage* getImage(QString imageName, bool copy);
        Item* getItem(QString itemName, QString itemLocation, bool copy);
};

#endif // BARTERCONFIG_HPP
