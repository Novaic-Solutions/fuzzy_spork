#ifndef BARTERACTION_HPP
#define BARTERACTION_HPP

#include <windows.h>
#include <iostream>
#include <array>
#include "barteringImage.hpp"
#include "Lifeskills/lifeSkillAction.hpp"
#include "Lifeskills/Bartering/bartering.hpp"


class BarterAction : public LifeSkillAction
{

    private:
        Bartering *barterFunctions;
        BarterImage incomingItem;// shipStorageItems
        BarterImage outgoingItem;// storageItemImages

    public:
        BarterAction(Bartering *barterFuncs, BarterImage inc, BarterImage out);
        void startAction() override;
        void stopAction() override;
};

#endif // BARTERACTION_HPP

