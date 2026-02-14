#include "Lifeskills/Bartering/barterAction.hpp"

BarterAction::BarterAction(Bartering *barterFuncs, BarterImage inc, BarterImage out)
{
    this->barterFunctions = barterFuncs;
    this->incomingItem = inc;
    this->outgoingItem = out;
}

void BarterAction::startAction()
{
    this->barterFunctions->beginBarter(this->outgoingItem, this->incomingItem);
}

void BarterAction::stopAction()
{

}
