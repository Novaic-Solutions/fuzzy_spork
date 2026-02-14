
#include "barteritem.hpp"


BarterItem::BarterItem(     QString workItemType,
                           QString itemName,
                           GameImage* image,
                           int itemGrade,
                           int status,
                           int sellable,
                           QString location) : Item(itemName, image, workItemType)
{
    this->itemGrade = itemGrade;
    this->status = status;
    this->sellable = sellable;
    this->location = location;
}

BarterItem::BarterItem(const BarterItem &other) : Item(other)
{
    this->itemGrade = other.itemGrade;
    this->status = other.status;
    this->sellable = other.sellable;
    this->location = other.location;
    this->incoming = other.incoming;
    this->outgoing = other.outgoing;

}

int BarterItem::getItemGrade()
{
    return this->itemGrade;
}

int BarterItem::getStatus()
{
    return this->status;
}

int BarterItem::getSellable()
{
    return this->sellable;
}

QString BarterItem::getLocation()
{
    return this->location;
}

QString BarterItem::getItemName()
{
    return this->itemName;
}

GameImage* BarterItem::getIncoming()
{
    return this->incoming;
}

GameImage* BarterItem::getOutgoing()
{
    return this->outgoing;
}

GameImage* BarterItem::getImage()
{
    return this->image;
}


void BarterItem::setItemGrade(int grade)
{
    this->itemGrade = grade;
}

void BarterItem::setStatus(int status)
{
    this->status = status;
}

void BarterItem::setSellable(int sellable)
{
    this->sellable = sellable;
}

void BarterItem::setIncoming(GameImage* incoming)
{
    this->incoming = incoming;
}

void BarterItem::setOutgoing(GameImage* outgoing)
{
    this->outgoing = outgoing;
}

void BarterItem::setLocation(QString location)
{
    this->location = location;
}

