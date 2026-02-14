
#include "procitem.hpp"


ProcItem::ProcItem(QString itemName,
                   GameImage* image,
                   QString type,
                   QList<GameImage*> storageMats,
                   QList<GameImage*> invMats,
                   int mat) : Item(itemName,image,type)
{
    this->procMaterialType = mat;
    this->storageMats = storageMats;
    this->invMats = invMats;
}


ProcItem::ProcItem(const ProcItem &other) : Item(other)
{
    this->procMaterialType = other.procMaterialType;

    // Create new copies of the image items in the inventory and storage
    // materials.
    for(GameImage* i : other.storageMats)
    {
        GameImage* newImage = new GameImage(*i);
        this->storageMats.append(newImage);
    }
    for(GameImage* i : other.invMats)
    {
        GameImage* newImage = new GameImage(*i);
        this->invMats.append(newImage);
    }
}


int ProcItem::getProcMaterial()
{
    return this->procMaterialType;
}

QList<GameImage*> ProcItem::getStorageMats()
{
    return this->storageMats;
}

QList<GameImage*> ProcItem::getInvMats()
{
    return this->invMats;
}

QString ProcItem::getItemName()
{
    return this->itemName;
}

GameImage* ProcItem::getImage()
{
    return this->image;
}


/*QString ProcItem::getType()
{
    return this->type;
}*/
