#include "transaction.hpp"


Transaction::Transaction(QString workItemType, QMap<QString, Item*> workItem) : WorkItem(workItemType)
{
    this->workObject = workItem;
}

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

Transaction::Transaction(QString workItemType, QMap<QString, Item*> workItem, TaskSet* taskSet) : WorkItem(workItemType)
{
    this->workObject = workItem;
    this->taskSet = taskSet;
}

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

Transaction::Transaction(QString workItemType, QMap<QString, Item*> workItem, TaskSet* taskSet, QPixmap itemImage) : WorkItem(workItemType)
{
    this->workObject = workItem;
    this->taskSet = taskSet;
    this->itemImage = itemImage;
}


//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
Transaction::~Transaction()
{
    if(this->taskSet != nullptr)
    {
        delete this->taskSet;
    }

    if(this->workObject.size() > 0)
    {
        for(auto item : this->workObject)
        {
            delete item;
        }
    }
}

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

QMap<QString, Item*> Transaction::getWorkObject()
{
    return this->workObject;
}

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

TaskSet* Transaction::getTaskSet()
{
    return this->taskSet;
}


//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

QPixmap Transaction::getItemImage()
{
    return this->itemImage;
}

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

void Transaction::setItemImage(QPixmap itemImage)
{
    this->itemImage = itemImage;
}


//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

void Transaction::setTaskSet(TaskSet* taskSet)
{
    this->taskSet = taskSet;
}

