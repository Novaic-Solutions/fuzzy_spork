/*
 *  This class is used to create an item object.
 *
 *  itemName - Name of the item that also corresponds to an image name for a given item.
 *  image - A pointer to a GameImage object that has been loaded via the config file.
 *  type - The name of the lifeskill that this item is used with.
 *
*/

#ifndef ITEM_HPP
#define ITEM_HPP

#include <windows.h>
#include <QString>
#include "Imaging/gameImage.hpp"
#include "Items/workitem.hpp"

class Item : public WorkItem
{

    protected:
        QString itemName;
        GameImage* image;
        //QString type;

    public:
        Item(const Item &other); // copy constructor
        Item(QString iName, GameImage* image, QString workItemType);

        virtual ~Item(){};
        virtual QString getItemName()=0;
        virtual GameImage* getImage()=0;
};

#endif // ITEM_HPP
