#include <actions.hpp>

Actions::Actions(Ui_Output *uiOutput)
{
    this->uiOutput = uiOutput;
    this->processing.setUiOutput(uiOutput);
    this->bartering.setUiOutput(uiOutput);
    this->barterGui = BarterGui(uiOutput);
    this->check = 0;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//  Determine which options were selected on the GUI, gather the needed data
//  from those UI objects, then call the proper generator classes for
//  the action that is being requested.
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Actions::startAction(Ui::MainWindow *ui, ActionListener *manager, BotSettings *conf)
{
    string currentTabText = ui->choiceTabs->tabText(ui->choiceTabs->currentIndex()).toStdString();

    cout << "Start Action " << endl;

    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //      PROCESSING
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    if(currentTabText == "Processing")
    {
        this->procAction(ui, manager, conf);
    }

    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //      BARTERING
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    if(currentTabText == "Bartering")
    {
        this->bartAction(ui,manager,conf);
    }
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888

void Actions::procAction(Ui::MainWindow *ui, ActionListener *manager, BotSettings *conf)
{
    cout << "PROC ACTION " << endl;
    this->processing.accessStorage();
    this->processing.setConfig(conf);
    this->processing.populateUiImages();
    Processing *procPtr = &this->processing;

    //88888888888888888888888888888888888888888888888888
    // Initialize the processing generator
    //88888888888888888888888888888888888888888888888888
    this->procGenerator.init(manager, procPtr, conf);

    //88888888888888888888888888888888888888888888888888
    // Get the processing type from the dropdown menu
    // item that is selected
    //88888888888888888888888888888888888888888888888888
    string procType = ui->lifeskillAction->currentText().toStdString();

    if(procType == "Heating")
    {
            //8888888888888888888888888888888888888888888888888888888888888888
            // Because heating has combination materials, that is
            // 2 different materials that must be processed together
            // in order to make another material, we get both types here
            //8888888888888888888888888888888888888888888888888888888888888888
            QList<QCheckBox *> singleMats = ui->singleMaterials->findChildren<QCheckBox *>();
            QList<QCheckBox *> comboMats = ui->comboMaterials->findChildren<QCheckBox *>();
            this->procGenerator.initProcessing(procType, singleMats, comboMats);
    }

    if(procType == "Chopping")
    {
        QList<QCheckBox *> singleMats = ui->choppingMaterials->findChildren<QCheckBox *>();
        this->procGenerator.initProcessing(procType, singleMats);
    }
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888

void Actions::bartAction(Ui::MainWindow *ui, ActionListener *manager, BotSettings *conf)
{
    int *initCheck = &this->check;

    //8888888888888888888888888888888888888888888888888888888
    // Get the optional check boxes values
    //8888888888888888888888888888888888888888888888888888888
    QList<QCheckBox *> itemGrades = ui->barterGradeOptions->findChildren<QCheckBox *>();
    QList<QCheckBox *> barterOptions = ui->barterOptions->findChildren<QCheckBox *>();

    for(int x=0; x<itemGrades.size(); x++)
    {
        if(itemGrades.at(x)->isChecked())
        {
            string grade=itemGrades.at(x)->text().toStdString();
            int tierNum = this->barterGui.getBarterGradeTiers()[grade];
            conf->barterItemTiers.push_back(tierNum);
        }
    }

    //  ToDo--> check if its going to sell shit with the bot settings option, then go through and
    //          have it calculate the remaining parlay, and once it gets down to 0 check if continuous
    //          is checked, if so reset parlay and start again.
    //          Also add in updated display for remaining parlay and the current item being traded.
    for(int x=0; x<barterOptions.size(); x++)
    {
        if(barterOptions.at(x)->isChecked())
        {
            conf->barterOptionalChoices[barterOptions.at(x)->text().toStdString()] = true;
        }
        else
        {
            conf->barterOptionalChoices[barterOptions.at(x)->text().toStdString()] = false;
        }
    }

    //88888888888888888888888888888888888888888888888888888888888888888888
    // Pass the pointer to the BotSettings object to the Bartering object
    //88888888888888888888888888888888888888888888888888888888888888888888
    this->bartering.setConfig(conf);
    this->barterGui.initialize(conf, initCheck);

    while(this->check == 0)
    {
        Sleep(1000);
    }

    //88888888888888888888888888888888888888888888888888888888888888888888
    // Create a pointer to the Bartering object so we dont have to create
    // one per action and be wasteful.
    //88888888888888888888888888888888888888888888888888888888888888888888
    BarterGui *bGuiPtr = &this->barterGui;
    this->bartering.setBarterGui(bGuiPtr);

    Bartering *barterPtr = &this->bartering;

    //88888888888888888888888888888888888888888888888888888888888888888888
    // Initialize the Bartering Generator object, passing over the manager
    // pointer which will allow it to place actions on to the queue,
    // bartering pointer to call the functions that perform the automation
    // and config pointer to get the data defined in the json file
    //88888888888888888888888888888888888888888888888888888888888888888888
    this->barterGenerator.init(manager, barterPtr, conf, bGuiPtr, this->uiOutput);
    this->barterGenerator.barterInit();
}

