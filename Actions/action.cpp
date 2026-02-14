#include "action.hpp"

Action::Action(int type, int info)
{
    this->actionType = type;
    this->actionInfo = info;
    //this->item = nullptr;
}

Action::Action(const Action &other) // copy constructor
{
    this->actionType = other.actionType;
    this->actionInfo = other.actionInfo;
    //this->item = other.item;
}

int Action::getType()
{
    return actionType;
}

int Action::getInfo()
{
    return actionInfo;
}
