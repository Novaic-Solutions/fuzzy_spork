#ifndef BARTERGEN_HPP
#define BARTERGEN_HPP

#include "Lifeskills/Bartering/bartering.hpp"
#include "Lifeskills/Bartering/barterGui.hpp"
#include "Lifeskills/Bartering/barteringImage.hpp"
#include "Lifeskills/Bartering/barterAction.hpp"
#include "Lifeskills/lifeskill.hpp"
#include "ActionQueue/actionListener.h"
#include <iostream>

using namespace std;

class BarterGen
{
    private:
        ActionListener   *eventListener;
        Bartering       *barter;
        BotSettings     *config;
        BarterGui       *bGuiPtr;
        Ui_Output       *uiOutput;

    public:
        BarterGen(){};
        void init(ActionListener *eventListener, Bartering *barterFuncs, BotSettings *conf, BarterGui *bGuiPtr, Ui_Output *uiOutput);
        void barterInit();
};

#endif // BARTERGEN_HPP
