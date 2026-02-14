#ifndef ACTIONSPAWNER_HPP
#define ACTIONSPAWNER_HPP

#include <QString>
#include <QMap>
#include <QVector>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "Imaging/imageSearch.hpp"
#include "Config/botSettings.hpp"
#include "Actions/actionmanager.hpp"

//nclude "procaction.hpp"
#include "imageaction.hpp"
#include "inputaction.hpp"

#include "json/value.h"
#include "json/reader.h"



using namespace std;



class actionspawner
{
    private:
        // Variables
        ActionManager* actnMgr;
        BotSettings* config;
        ImageSearch* imgSearch;
        MouseFunctions* mouse;
        KeyboardFunctions* keybd;
        Ui::MainWindow* ui;
        QQueue<std::shared_ptr<ActionResult>>* resultQueue;

        // Internal Variables
        Json::Value actionsObj;
        map<QString,Json::Value> Actions;

        // Functions
        Json::Value readActionFile();

        void readActions();
        void sortActions(Json::Value actions);

        void createEventAction(Json::Value actn, QString checkBoxText);


        void spawnImageAction(int type, int subType, bool wait, bool getCoords, bool result, string button, GameImage img);
        void spawnImageAction(int type, int subType, int scroll, bool getCoords, bool result, string button, GameImage img);
        void spawnMouseAction(int type, int subType, string button, POINT coord, int delay, int clicks);
        void spawnMouseAction(int type, int subType, POINT coord);
        void spawnKeyboardAction(KeyboardRequest<char> req);
        void spawnKeyboardAction(KeyboardRequest<string> req);

    public:
        actionspawner(ActionManager *actnMgr, BotSettings* config, ImageSearch* imgSearch, MouseFunctions* mouse, KeyboardFunctions* keybd, Ui::MainWindow *ui, QQueue<std::shared_ptr<ActionResult>> *resQ);

        void initActions();
        void spawnProcessing();
        void spawnBartering();

};

#endif // ACTIONSPAWNER_HPP
