#include "processconfig.hpp"

ProcessConfig::ProcessConfig(QString fileLocation)
{
    this->fileLocation = fileLocation;
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
void ProcessConfig::loadProcessConfig(Json::Value config)
{
    //------------------------------------------------------------------
    //
    // Set the Processing Images
    //
    //------------------------------------------------------------------
    for(auto const& imgObj : config["process"]["images"])
    {
        QString imageName = QString::fromStdString(imgObj["image_name"].asString());


        QString imageFile = this->fileLocation + QString::fromStdString(imgObj["path"].asString()) + imageName;
        imageName.replace(QString(".png"), QString(""));

        RECT locRect;
        locRect.left = imgObj["search_area"][0].asInt();
        locRect.top = imgObj["search_area"][1].asInt();
        locRect.right = imgObj["search_area"][2].asInt();
        locRect.bottom = imgObj["search_area"][3].asInt();

        GameImage* gameImg = new GameImage( locRect, imageFile, 0.0085);
        this->imageObjects[imageName] = gameImg;
    }

    //------------------------------------------------------------------
    //
    // Set the Processing Items
    //
    //------------------------------------------------------------------
    for(auto const& itemName : config["process"]["items"].getMemberNames())
    {
        QString procItemName = QString::fromStdString(itemName);
        QVector<GameImage*> storageMats;
        QVector<GameImage*> inventoryMats;
        int matType = config["process"]["items"][itemName]["materialType"].asInt();


        for(auto const& iname : config["process"]["items"][itemName]["storageMats"])
        {
            storageMats.append(this->imageObjects[QString::fromStdString(iname.asString())]);
        }

        for(auto const& iname : config["process"]["items"][itemName]["inventoryMats"])
        {
            inventoryMats.append(this->imageObjects[QString::fromStdString(iname.asString())]);
        }

        Item* newItem = new ProcItem(procItemName,
                                     this->imageObjects[procItemName],
                                     "Processing",
                                     storageMats,
                                     inventoryMats,
                                     matType);

        this->processItems[procItemName] = newItem;
    }
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
GameImage* ProcessConfig::getImage(QString imageName, bool copy)
{
    if(this->imageObjects.contains(imageName))
    {
        if(copy)
        {
            return new GameImage(*this->imageObjects[imageName]);
        }
        else
            return this->imageObjects[imageName];
    }
    else
        return nullptr;
}


//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
Item* ProcessConfig::getItem(QString itemName, bool copy)
{
    if(this->processItems.contains(itemName))
    {
        if(copy)
        {
            ProcItem* newItem = dynamic_cast<ProcItem*>(this->processItems[itemName]);
            return new ProcItem(*newItem);
        }
        else
            return this->processItems[itemName];
    }
    else
        return nullptr;
}

//----------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------
bool ProcessConfig::checkImageExists(QString imageName)
{
    if(this->imageObjects.contains(imageName))
    {
        return true;
    }
    else
        return false;
}
