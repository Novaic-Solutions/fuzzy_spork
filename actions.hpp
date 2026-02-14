#ifndef ACTIONS_HPP
#define ACTIONS_HPP

#include <iostream>
#include "ui_mainwindow.h"
#include "Lifeskills/Bartering/bartering.hpp"
#include "Lifeskills/Bartering/barterGui.hpp"
#include "Lifeskills/Bartering/barterGen.hpp"
#include "Lifeskills/Processing/processing.hpp"
#include "Lifeskills/Processing/processingGen.hpp"
//#include "ActionQueue/actionManager.hpp"
#include "ActionQueue/actionListener.h"

using namespace std;

class Actions
{

    private:
        Processing processing;
        ProcessingGen procGenerator;

        Bartering bartering;
        BarterGui barterGui;
        BarterGen barterGenerator;

        //ActionManager *manager;

        int check;

        void procAction(Ui::MainWindow *ui, ActionListener *manager, BotSettings *config);
        void bartAction(Ui::MainWindow *ui, ActionListener *manager, BotSettings *config);

    public:
        Actions(){};
        Actions(Ui_Output *uiOutput);
        void startAction(Ui::MainWindow *ui, ActionListener *manager, BotSettings *config);

};


#endif // ACTIONS_HPP
