#include "item.hpp"

Item::Item(const Item &other) : WorkItem(other.workItemType)// copy constructor
{
    this->itemName = other.itemName;
    //this->type = other.type;

    // Create a new copy of the GameImageg
    GameImage* newImage = new GameImage(*other.image);
    this->image = newImage;
}

Item::Item(QString iName, GameImage* image, QString workItemType) : WorkItem(workItemType)
{
    this->itemName = iName;
    this->image = image;
    this->workItemType = workItemType;
}


/*
GameImage* Item::getImage()
{
    return this->image;
}

QString Item::getItemName()
{
    return this->itemName;
}

QString Item::getType()
{
    return this->type;
}
*/
