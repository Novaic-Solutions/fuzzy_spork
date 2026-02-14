#ifndef TRANSACTION_HPP
#define TRANSACTION_HPP


#include <QMap>
#include <QString>

#include "Items/workitem.hpp"
#include "Items/item.hpp"
#include "Items/barteritem.hpp"
#include "Items/procitem.hpp"
#include "DataObjects.hpp"


class Transaction : public WorkItem
{

    private:
        QMap<QString, Item*> workObject;
        TaskSet* taskSet;
        QPixmap itemImage;


    public:
        ~Transaction();
        Transaction(QString workItemType, QMap<QString, Item*> workObject);
        Transaction(QString workItemType, QMap<QString, Item*> workObject, TaskSet* taskSet);
        Transaction(QString workItemType, QMap<QString, Item*> workObject, TaskSet* taskSet, QPixmap itemImage);

        QMap<QString, Item*> getWorkObject();
        TaskSet* getTaskSet();
        QPixmap getItemImage();

        void setItemImage(QPixmap itemImage);
        void setTaskSet(TaskSet* taskSet);
};


#endif // TRANSACTION_HPP
