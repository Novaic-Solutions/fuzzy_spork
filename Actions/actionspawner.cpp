     #include "actionspawner.hpp"


actionspawner::actionspawner(ActionManager *actnMgr, BotSettings* config,ImageSearch* imgSearch, MouseFunctions* mouse, KeyboardFunctions* keybd, Ui::MainWindow* ui, QQueue<std::shared_ptr<ActionResult>>* resQ)  : actnMgr(actnMgr), config(config)
{
    this->keybd = keybd;
    this->mouse = mouse;
    this->imgSearch = imgSearch;
    this->actnMgr = actnMgr;
    this->config = config;
    this->actionsObj = this->readActionFile();
    this->ui = ui;
    this->resultQueue = resQ;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//  Read in the JSON file that stores the actions for each action type.
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
Json::Value actionspawner::readActionFile()
{

    string line;
    string allLines;
    string errors;
    ifstream jsonFile ("D:\\Programming\\Projects\\BDO_BOT\\bdo_bot\\actions.json");

    Json::Value root;
    Json::CharReaderBuilder builder;
    Json::CharReader * reader = builder.newCharReader();

    if (jsonFile.is_open())
    {
        while ( getline (jsonFile,line) )
        {
            allLines.append(line);
        }
        jsonFile.close();
    }
    else
    {
        cout << "--- ActionSpawner --- Unable to open file: D:\\Programming\\Projects\\BDO_BOT\\bdo_bot\\actions.json" << endl;
    }

    bool parsingSuccessful = reader->parse(allLines.c_str(), allLines.c_str() + allLines.size(), &root, &errors);

    if ( !parsingSuccessful )
    {
        cout << "--- ActionSpawner --- Error parsing the string" << endl;
    }

    this->sortActions(root);

    return root;
}

//88888888888888888888888888888888888888888888888888888888888888888888888888888888d88888888888888888888888888888888888888888888
//
//  This is for going through and creating the actual action objects
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void actionspawner::sortActions(Json::Value actions)
{
    cout << "Sorting Actions" << endl;
    auto actnsObjs = actions;

    for(auto const& actn : actnsObjs)
    {

        cout << actn["type"].asInt() << endl;

        switch(actn["type"].asInt())
        {

            case PROCESSING:
                this->Actions["Processing"] = actn["actions"];
                break;

            case BARTERING:
                this->Actions["Bartering"] = actn["actions"];
                break;

            case GATHERING:
                this->Actions["Gathering"] = actn["actions"];
                break;

            default:
                break;

        };
    }

}


//88888888888888888888888888888888888888888888888888888888888888888888888888888888d88888888888888888888888888888888888888888888
//
//  This is for going through and creating the actual action objects
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void actionspawner::createEventAction(Json::Value actn, QString checkBoxText)
{

    bool checkPass = false;
    cout << "---- CHECK BOX TEXT ADD SCROLL TO FIND----" << checkBoxText.toStdString() << endl;

    switch(actn["actionInfo"].asInt())
    {
        case PROCESSING_ITEM:
        {
            GameImage pMat;

            cout << "Spawning Action for Processing Item" << endl;
            if(actn["imageName"].asString()=="storage_material_1")
                pMat = this->config->getProcRequest(checkBoxText).processMats[0];
            if(actn["imageName"].asString()=="inventory_material_1")
                pMat = this->config->getProcRequest(checkBoxText).productMats[0];
            if(actn["imageName"].asString()=="storage_material_2")
                pMat = this->config->getProcRequest(checkBoxText).processMats[1];
            if(actn["imageName"].asString()=="inventory_material_2")
                pMat = this->config->getProcRequest(checkBoxText).productMats[1];

            spawnImageAction( actn["eventType"].asInt(),
                                actn["subType"].asInt(),
                                actn["waitForImage"].asBool(),
                                actn["getImageCoords"].asBool(),
                                false,
                                actn["mouseButton"].asString(),
                                pMat);
            break;
        }
        case BARTERING_ITEM:
        {
            break;
        }
        case IMAGE_ITEM:
        {
            cout << "Spawning Action for Image Item" << endl;
            bool getResult = (actn.isMember("result")) ? true : false;
            string mouseButton = (actn.isMember("mouseButton")) ? actn["mouseButton"].asString() : "";
            spawnImageAction(actn["eventType"].asInt(),
                                actn["subType"].asInt(),
                                actn["waitForImage"].asBool(),
                                actn["getImageCoords"].asBool(),
                                getResult,
                                mouseButton,
                                config->getImageObject("UI", QString::fromStdString(actn["imageName"].asString())));
            break;
        }
        case INPUT_ITEM:
        {
            //888888888888888888888888888888888
            //
            // Keyboard Input
            //
            //888888888888888888888888888888888
            cout << "Spawning Action for Input Item" << endl;
            if(actn["subType"].asInt() > 2 && actn["subType"].asInt() < 7)
            {
                cout << "Spawning Keyboard Action" << endl;

                //8888888888888888888888888888888888888888888888888
                // converting the string to a vector of characters
                //8888888888888888888888888888888888888888888888888
                string buttonStr = actn["button"].asString();
                std::vector<char> buttonChars(buttonStr.begin(), buttonStr.end());

                if(buttonChars.size() > 1)
                {
                    KeyboardRequest<string> req;
                    req.type = actn["eventType"].asInt();
                    req.subType = actn["subType"].asInt();
                    req.key = actn["button"].asString();
                    req.delay = (actn.isMember("delay")) ? actn["delay"].asInt() : 200;

                    spawnKeyboardAction(req);
                }
                else
                {
                    KeyboardRequest<char> req;
                    req.type = actn["eventType"].asInt();
                    req.subType = actn["subType"].asInt();
                    req.key = buttonChars[0];
                    req.delay = (actn.isMember("delay")) ? actn["delay"].asInt() : 200;

                    spawnKeyboardAction(req);
                }


            }

            //888888888888888888888888888888888
            //
            // Mouse Input
            //
            //888888888888888888888888888888888
            else if(actn["subType"].asInt() >= 7)
            {
                cout << "Mouse Action Spawn" << endl;
                POINT coords;
                coords.x = actn["coords"][0].asInt();
                coords.y = actn["coords"][1].asInt();

                if(actn["subType"].asInt() == 7 || actn["subType"].asInt()==12)
                {
                    spawnMouseAction(actn["eventType"].asInt(),
                                        actn["subType"].asInt(),
                                        coords);
                }
                else
                {
                    spawnMouseAction(actn["eventType"].asInt(),
                                        actn["subType"].asInt(),
                                        actn["mouseButton"].asString(),
                                        coords,
                                        actn["delay"].asInt(),
                                        actn["totalClicks"].asInt());
                }
            }
            break;
        }
        case CONDITIONAL:
        {
            cout << endl << "Spawning Action for Conditional Item" << endl;
            QList<int> checks;

            //8888888888888888888888888888888888888888888888888888888888888888888888
            //
            // if its based on an ENUMERATOR, the checks will be against integers
            //
            //8888888888888888888888888888888888888888888888888888888888888888888888
            if(actn["condition"]["checkType"].asString() == "enum")
            {
                if(actn["condition"]["name"].asString() == "proc_material")
                {
                    auto condChecks = actn["condition"]["check"];

                    //8888888888888888888888888
                    //
                    // Loop over and compare
                    //
                    //8888888888888888888888888

                    for(auto const& checkItem : condChecks)
                    {
                        if(checkItem.isInt())
                        {
                            int singleCheck = checkItem.asInt();
                            if(singleCheck == this->config->getProcRequest(checkBoxText).materialType)
                                checks.append(1);
                            else
                                checks.append(0);
                        }
                    }
                }
            }

            //8888888888888888888888888888888888888888888888888888888888888888888888
            //
            //  Now that we have a QList filled with 1s and 0s (true/false)
            //  we can use that to check the "operator",  ||, &&
            //
            //8888888888888888888888888888888888888888888888888888888888888888888888
            if(actn["condition"]["operator"].asString() == "or")
            {
                if(checks.contains(1))
                    checkPass = true;
            }
            else if(actn["condition"]["operator"].asString() == "and")
            {
                if(!checks.contains(0))
                    checkPass = true;
            }

            //8888888888888888888888888888888888888888888888888888888888888888888888
            //
            //  If the checks passed
            //
            //8888888888888888888888888888888888888888888888888888888888888888888888
            if(checkPass)
            {
                for(auto const& subActn : actn["actions"])
                {
                    this->createEventAction(subActn, checkBoxText);
                }
            }
            break;
        }

    }

}


//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//  Spawn Processing Actions
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void actionspawner::spawnProcessing()
{
    // actnReq
    cout << "Spawning Processing " << endl;

    //8888888888888888888888888888888888888888888888888888888888
    //
    // Figure out which materials are checked for processing
    //
    //8888888888888888888888888888888888888888888888888888888888
    QList<QCheckBox *> matButtons = ui->processingOptions->findChildren<QCheckBox *>();

    //888888888888888888888888888888888888888888888888888888
    //
    //  Loop over each item from the processing request
    //
    //888888888888888888888888888888888888888888888888888888
    for(int i=0; i < matButtons.size(); i++)
    {

        if(matButtons.at(i)->isChecked())
        {
            QString materialName = matButtons.at(i)->text();
            materialName.replace(" ", "_");

            //8888888888888888888888888888888888888888888888888888888888888888888888888888888
            //
            //      NOTE::: In the future, Ill want to move all of this logic
            //      off into the createEventAction function.
            //
            //8888888888888888888888888888888888888888888888888888888888888888888888888888888
            for(auto const& actn : this->Actions["Processing"])
            {
                this->createEventAction(actn, materialName);
            }
        }
    }
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//  Spawn Bartering Actions
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void actionspawner::spawnBartering()
{

}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//  Read the actions from the action.json file and populate the map
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void actionspawner::spawnImageAction(int type, int subType, bool wait, bool getCoords, bool result, string button, GameImage img)
{
    std::shared_ptr<ActionObject> imgAction (new imageAction(type, subType, wait, getCoords, result, button, imgSearch, img));
    actnMgr->addEvent(imgAction);
}

void actionspawner::spawnImageAction(int type, int subType, int scroll, bool getCoords, bool result, string button, GameImage img)
{
    std::shared_ptr<ActionObject> imgAction (new imageAction(type, subType, scroll, getCoords, result, button, imgSearch, img));
    actnMgr->addEvent(imgAction);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//  Read the actions from the action.json file and populate the map
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void actionspawner::spawnMouseAction(int type, int subType, string button, POINT coord, int delay, int clicks)
{
    std::shared_ptr<ActionObject> mouseAction (new inputAction(type, subType, button, coord, delay, clicks, mouse));
    actnMgr->addEvent(mouseAction);
}

void actionspawner::spawnMouseAction(int type, int subType, POINT coord)
{
    std::shared_ptr<ActionObject> mouseAction (new inputAction(type, subType, coord, mouse));
    actnMgr->addEvent(mouseAction);
}


//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//  Read the actions from the action.json file and populate the map
//
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void actionspawner::spawnKeyboardAction(KeyboardRequest<char> req)
{
    std::shared_ptr<ActionObject> keyboardAction (new inputAction(req.type, req.subType, req.key, req.delay, keybd));
    actnMgr->addEvent(keyboardAction);
}

void actionspawner::spawnKeyboardAction(KeyboardRequest<string> req)
{
    std::shared_ptr<ActionObject> keyboardAction (new inputAction(req.type, req.subType, req.key, req.delay, keybd));
    actnMgr->addEvent(keyboardAction);
}

