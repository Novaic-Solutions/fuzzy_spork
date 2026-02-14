#include "barterconfig.hpp"

BarterConfig::BarterConfig(QString fileLocation)
{
    this->fileLocation = fileLocation;
}

BarterConfig::~BarterConfig()
{
    for(QString key : this->shipStorageImages.keys())
    {
        delete this->shipStorageImages.value(key);
    }

    for(QString key : this->menuItemImages.keys())
    {
        delete this->menuItemImages.value(key);
    }

    for(QString key : this->storageItemImages.keys())
    {
        delete this->storageItemImages.value(key);
    }

    for(QString key : this->inventoryItemImages.keys())
    {
        delete this->inventoryItemImages.value(key);
    }

    for(QString key : this->uiImages.keys())
    {
        delete this->uiImages.value(key);
    }

    for(QString key : this->barterItems.keys())
    {
        for(QString subKey : this->barterItems[key].keys())
        {
            delete this->barterItems[key][subKey];
        }
    }
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
void BarterConfig::loadBarterConfig(Json::Value config)
{
    this->loadBarteringImages(config);
    this->loadBarteringUiPoints(config);
    this->loadBarteringItemRows(config);
    this->loadBarteringItems(config);
}


//----------------------------------------------------------------------------------
//          LOAD BARTERING IMAGES
//----------------------------------------------------------------------------------
void BarterConfig::loadBarteringImages(Json::Value config)
{
    QString imagesLocation = QString::fromStdString(config["images_location"].asString());
    imagesLocation = this->fileLocation + imagesLocation;

    //--------------------------
    // Load Storage Item Images
    //--------------------------
    for(auto const& imgObj : config["barter"]["images"]["items"]["storage"])
    {
        QString imageName = QString::fromStdString(imgObj["image_name"].asString());
        QString imageFile = imagesLocation + QString::fromStdString(imgObj["path"].asString())+ imageName;
        imageName.replace(QString(".png"), QString(""));

        RECT locRect;
        locRect.left = imgObj["search_area"][0].asInt();
        locRect.top = imgObj["search_area"][1].asInt();
        locRect.right = imgObj["search_area"][2].asInt();
        locRect.bottom = imgObj["search_area"][3].asInt();

        double threshold = 0.03;
        if(imgObj.isMember("threshold"))
        {
            threshold = imgObj["threshold"].asDouble();
        }

        GameImage* gameImg = new GameImage( locRect, imageFile, threshold);
        this->shipStorageImages[imageName] = gameImg;
    }

    //--------------------------
    // Load Storage Item Images
    //--------------------------
    for(auto const& imgObj : config["barter"]["images"]["items"]["shipStorage"])
    {
        QString imageName = QString::fromStdString(imgObj["image_name"].asString());
        QString imageFile = imagesLocation + QString::fromStdString(imgObj["path"].asString())+ imageName;
        imageName.replace(QString(".png"), QString(""));

        RECT locRect;
        locRect.left = imgObj["search_area"][0].asInt();
        locRect.top = imgObj["search_area"][1].asInt();
        locRect.right = imgObj["search_area"][2].asInt();
        locRect.bottom = imgObj["search_area"][3].asInt();

        double threshold = 0.03;
        if(imgObj.isMember("threshold"))
        {
            threshold = imgObj["threshold"].asDouble();
        }

        GameImage* gameImg = new GameImage( locRect, imageFile, threshold);
        this->storageItemImages[imageName] = gameImg;
    }

    //--------------------------
    // Load Menu Item Images
    //--------------------------
    for(auto const& imgObj : config["barter"]["images"]["items"]["menu"])
    {
        QString imageName = QString::fromStdString(imgObj["image_name"].asString());
        QString imageFile = imagesLocation + QString::fromStdString(imgObj["path"].asString())+ imageName;
        imageName.replace(QString(".png"), QString(""));

        RECT locRect;
        locRect.left = imgObj["search_area"][0].asInt();
        locRect.top = imgObj["search_area"][1].asInt();
        locRect.right = imgObj["search_area"][2].asInt();
        locRect.bottom = imgObj["search_area"][3].asInt();

        double threshold = 0.03;
        if(imgObj.isMember("threshold"))
        {
            threshold = imgObj["threshold"].asDouble();
        }

        GameImage* gameImg = new GameImage( locRect, imageFile, threshold);
        this->menuItemImages[imageName] = gameImg;
    }

    //--------------------------
    // Load Inventory Item Images
    //--------------------------
    for(auto const& imgObj : config["barter"]["images"]["items"]["inventory"])
    {
        QString imageName = QString::fromStdString(imgObj["image_name"].asString());
        QString imageFile = imagesLocation + QString::fromStdString(imgObj["path"].asString())+ imageName;
        imageName.replace(QString(".png"), QString(""));

        RECT locRect;
        locRect.left = imgObj["search_area"][0].asInt();
        locRect.top = imgObj["search_area"][1].asInt();
        locRect.right = imgObj["search_area"][2].asInt();
        locRect.bottom = imgObj["search_area"][3].asInt();

        double threshold = 0.03;
        if(imgObj.isMember("threshold"))
        {
            threshold = imgObj["threshold"].asDouble();
        }

        GameImage* gameImg = new GameImage( locRect, imageFile, threshold);
        this->inventoryItemImages[imageName] = gameImg;
    }

    //--------------------------
    // Load UI Images
    //--------------------------
    for(auto const& imgObj : config["barter"]["images"]["ui"])
    {
        QString imageName = QString::fromStdString(imgObj["image_name"].asString());
        QString imageFile = imagesLocation + QString::fromStdString(imgObj["path"].asString())+ imageName;
        imageName.replace(QString(".png"), QString(""));

        RECT locRect;
        locRect.left = imgObj["search_area"][0].asInt();
        locRect.top = imgObj["search_area"][1].asInt();
        locRect.right = imgObj["search_area"][2].asInt();
        locRect.bottom = imgObj["search_area"][3].asInt();

        double threshold = 0.03;
        if(imgObj.isMember("threshold"))
        {
            threshold = imgObj["threshold"].asDouble();
        }

        GameImage* gameImg = new GameImage( locRect, imageFile, threshold);
        this->uiImages[imageName] = gameImg;
    }
}

//----------------------------------------------------------------------------------
//          LOAD BARTERING CLICK POINTS
//----------------------------------------------------------------------------------
void BarterConfig::loadBarteringUiPoints(Json::Value config)
{
    for(std::string objName : config["barter"]["ui"].getMemberNames())
    {
        QString menuName = QString::fromStdString(objName);

        Json::Value pointObj = config["barter"]["ui"][objName];

        if(pointObj.size() < 3)
        {
            this->uiPoints[menuName]["click"] = {pointObj[0].asInt(), pointObj[1].asInt()};
            continue;
        }
        for(std::string pointName : pointObj.getMemberNames())
        {
            QString menuOption = QString::fromStdString(pointName);
            POINT point;
            point.x = pointObj[pointName][0].asInt();
            point.y = pointObj[pointName][1].asInt();
            this->uiPoints[menuName][menuOption] = point;
        }
    }
}


//----------------------------------------------------------------------------------
//          LOAD BARTERING ITEM ROWS
//----------------------------------------------------------------------------------
void BarterConfig::loadBarteringItemRows(Json::Value config)
{
    for(std::string const& rowNumber : config["barter"]["barter_item_rows"].getMemberNames())
    {
        QString rowName = QString::fromStdString(rowNumber);
        QList<RECT> rowList;
        for(auto const& rowRect : config["barter"]["barter_item_rows"][rowNumber])
        {
            RECT locRect;
            locRect.left = rowRect[0].asInt();
            locRect.top = rowRect[1].asInt();
            locRect.right = rowRect[2].asInt();
            locRect.bottom = rowRect[3].asInt();
            rowList.append(locRect);
        }
        this->itemRows[rowName] = rowList;
    }
}


//----------------------------------------------------------------------------------
//          LOAD BARTERING ITEMS
//----------------------------------------------------------------------------------
void BarterConfig::loadBarteringItems(Json::Value config)
{
    //------------------------------------------------------------------------------
    //      Load Item Images
    //------------------------------------------------------------------------------
    QList<QString> itemLocations = {"storage",  "menu", "inventory", "shipStorage"};
    for(std::string const& itemGrade : config["barter"]["barter_items"].getMemberNames())
    {
        for(QString loc : itemLocations)
        {
            for(auto const& itemName : config["barter"]["barter_items"][itemGrade])
            {
                QString name = QString::fromStdString(itemName.asString());
                GameImage* img = nullptr;
                int grade = 0;
                int sellable = 0;
                int status = 0;

                // Set the barterItemsByGrade list
                if(!this->barterItemsByGrade[QString::fromStdString(itemGrade)].contains(name))
                    this->barterItemsByGrade[QString::fromStdString(itemGrade)].append(name);

                if (loc == "storage")
                {
                    if ( !this->storageItemImages.contains(name) )
                        continue;
                    img = this->storageItemImages[name];
                }
                else if (loc == "menu")
                {
                    if (!this->menuItemImages.contains(name))
                        continue;
                    img = this->menuItemImages[name];
                }
                else if (loc == "inventory")
                {
                    if (!this->inventoryItemImages.contains(name))
                        continue;
                    img = this->inventoryItemImages[name];
                }
                else if(loc == "shipStorage")
                {
                    if (!this->shipStorageImages.contains(name))
                        continue;
                    img = this->shipStorageImages[name];
                }

                if (itemGrade == "white")
                    grade = 1;
                else if (itemGrade == "green")
                    grade = 2;
                else if (itemGrade == "blue")
                    grade = 3;
                else if (itemGrade == "yellow")
                    grade = 4;
                else if (itemGrade == "orange")
                    grade = 5;

                Item* newItem = new BarterItem("Bartering", name, img, grade, status, sellable, loc);
                this->barterItems[loc][name] = newItem;
            }
        }
    }

}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
void BarterConfig::setBarterWindow(POINT coords)
{
    //! @todo - Need to adjust the points to the new window for 992,495 rather than 992,450
    this->BarterWindow = coords;

    // Adjust the points to the new window
    for (auto &point : this->uiPoints)
    {
        for (auto &subPoint : point)
        {
            subPoint = {subPoint.x + coords.x, subPoint.y + coords.y};
        }
    }

    // Adjust the Item Rows
    for (auto &row : this->itemRows)
    {
        for (auto &rect : row)
        {
            rect = { rect.left + coords.x,
                    rect.top + coords.y,
                    rect.right,
                    rect.bottom};
        }
    }
}


//--------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
bool BarterConfig::checkImageExists(QString imageName)
{
    if(this->menuItemImages.contains(imageName))
        return true;
    if(this->storageItemImages.contains(imageName))
        return true;
    if(this->inventoryItemImages.contains(imageName))
        return true;
    if(this->uiImages.contains(imageName))
        return true;
    return false;
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
GameImage* BarterConfig::getMenuItemImage(QString imageName)
{
    if(this->menuItemImages.contains(imageName))
        return this->menuItemImages[imageName];
    return nullptr;
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
GameImage* BarterConfig::getStorageItemImage(QString imageName)
{
    if(this->storageItemImages.contains(imageName))
        return this->storageItemImages[imageName];
    return nullptr;
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
GameImage* BarterConfig::getUiImage(QString imageName)
{
    if(this->uiImages.contains(imageName))
        return this->uiImages[imageName];
    return nullptr;
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
GameImage* BarterConfig::getInventoryItemImage(QString imageName)
{
    if(this->inventoryItemImages.contains(imageName))
        return this->inventoryItemImages[imageName];
    return nullptr;
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
GameImage* BarterConfig::getShipStorageImage(QString imageName)
{
    if(this->shipStorageImages.contains(imageName))
        return this->shipStorageImages[imageName];
    return nullptr;
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
GameImage* BarterConfig::getImage(QString imageName, bool copy)
{
    if (imageName.contains(","))
    {
        QString img = imageName.split(",")[0];
        QString location = imageName.split(",")[1];

        if(location == "storage")
        {
            if(copy)
                return new GameImage(*this->menuItemImages[img]);
            else
                return this->menuItemImages[img];
        }
        else if(location == "menu")
        {
            if(copy)
                return new GameImage(*this->menuItemImages[img]);
            else
                return this->menuItemImages[img];
        }
        else if(location == "inventory")
        {
            if(copy)
                return new GameImage(*this->menuItemImages[img]);
            else
                return this->menuItemImages[img];
        }
        else if(location == "shipStorage")
        {
            if(copy)
                return new GameImage(*this->menuItemImages[img]);
            else
                return this->menuItemImages[img];
        }
    }
    else
    {
        if(this->uiImages.contains(imageName))
        {
            if(copy)
                return new GameImage(*this->uiImages[imageName]);
            else
                return this->uiImages[imageName];
        }
        else if(this->menuItemImages.contains(imageName))
        {
            if(copy)
                return new GameImage(*this->menuItemImages[imageName]);
            else
                return this->menuItemImages[imageName];
        }
        else if(this->storageItemImages.contains(imageName))
        {
            if(copy)
                return new GameImage(*this->storageItemImages[imageName]);
            else
                return this->storageItemImages[imageName];
        }
        else if(this->inventoryItemImages.contains(imageName))
        {
            if(copy)
                return new GameImage(*this->inventoryItemImages[imageName]);
            else
                return this->inventoryItemImages[imageName];
        }
        else if(this->shipStorageImages.contains(imageName))
        {
            if(copy)
                return new GameImage(*this->shipStorageImages[imageName]);
            else
                return this->shipStorageImages[imageName];
        }
    }

    return nullptr;
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
POINT BarterConfig::getUiPoint(QString pointName, QString selection)
{
    if (this->uiPoints.contains(pointName))
    {
        if(selection != "")
            return this->uiPoints[pointName][selection];
        else
            return this->uiPoints[pointName]["click"];
    }
    else
        return {0,0};
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
POINT BarterConfig::getGradeToLevelTier(QString grade)
{
    if(grade=="White")
        return this->uiPoints["barter_levels"]["tier1"];
    else if(grade=="Green")
        return this->uiPoints["barter_levels"]["tier1"];
    else if(grade=="Blue")
        return this->uiPoints["barter_levels"]["tier2"];
    else if(grade=="Yellow")
        return this->uiPoints["barter_levels"]["tier3"];
    else if(grade=="Orange")
        return this->uiPoints["barter_levels"]["tier4"];
    else
        return {0,0};
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
POINT BarterConfig::getWindowTopLeft()
{
    return this->BarterWindow;
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
QList<RECT> BarterConfig::getItemRow(QString rowName)
{
    if(this->itemRows.contains(rowName))
        return this->itemRows[rowName];
    return QList<RECT>();
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
QList<QString> BarterConfig::getBarterItemsByGrade(QString grade)
{
    if (this->barterItemsByGrade.contains(grade))
        return this->barterItemsByGrade[grade];
    return QList<QString>();
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
Item* BarterConfig::getItem(QString itemName, QString itemLocation, bool copy)
{

    if (copy)
    {
        BarterItem* copyItem = dynamic_cast<BarterItem*>(this->barterItems[itemLocation][itemName]);
        return new BarterItem(*copyItem);
    }
    else
        return this->barterItems[itemLocation][itemName];

}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
QMap<QString, QList<QString>> BarterConfig::getAllBarterItemsByGrade()
{
    return this->barterItemsByGrade;
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
QMap<QString, QList<RECT>> BarterConfig::getItemRows()
{
    return this->itemRows;
}



