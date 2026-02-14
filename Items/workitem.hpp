#ifndef WORKITEM_HPP
#define WORKITEM_HPP

#include <QString>



class WorkItem
{
    protected:
        QString workItemType;

    public:
        WorkItem(const WorkItem &other); // copy constructor
        WorkItem(QString workItemType);


        QString getType();
};

#endif // WORKITEM_HPP
