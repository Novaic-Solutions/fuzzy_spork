#include "workitem.hpp"

WorkItem::WorkItem(QString workItemType)
{
    this->workItemType = workItemType;
}

WorkItem::WorkItem(const WorkItem &other)
{
    this->workItemType = other.workItemType;
}


QString WorkItem::getType()
{
    return this->workItemType;
}
