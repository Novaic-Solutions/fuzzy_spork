#ifndef PROCESSINGACTION_HPP
#define PROCESSINGACTION_HPP

#include <windows.h>
#include <iostream>
#include <array>
#include "Imaging/gameImage.hpp"
#include "Lifeskills/lifeskillAction.hpp"
#include "Lifeskills/Processing/processing.hpp"

using namespace std;

class ProcessAction : public LifeSkillAction
{
    private:
        Processing *procFunctions;
        GameImage materialStorage_one;
        GameImage materialStorage_two;
        GameImage materialInventory_one;
        GameImage materialInventory_two;
        bool comboMaterial;
        int flag;

    public:
        ProcessAction(Processing *procFuncs, bool comboMaterial, int flag, GameImage matStoreOne, GameImage matStoreTwo, GameImage matInvOne, GameImage matInvTwo);
        void startAction() override;
        void stopAction() override;

};

#endif // PROCESSINGACTION_HPP
