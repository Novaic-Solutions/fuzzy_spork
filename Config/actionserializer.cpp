
#include "actionserializer.hpp"


ActionSerializer::ActionSerializer(QString fileLocation, ConfigSerializer *confSerializer)
{
    //this->fileLocation = "D:\\Programming\\Projects\\BDO_BOT\\bdo_bot\\actions.json";
    this->fileLocation = fileLocation + "\\actions.json";
    this->confSerializer = confSerializer;
    this->config = this->readJsonFile();
    this->counter = 0;
    this->load();

    qDebug() << "Finished loading actions";
}

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
ActionSerializer::~ActionSerializer()
{
    for(QString setName : this->lifeskillMapping.keys())
    {

        for(MonitorSet* monSet : this->lifeskillMapping[setName]->monitorSets)
        {
            delete monSet->event;
            delete monSet->request;
            delete monSet;
        }

        for(ActionSet* aSet : this->lifeskillMapping[setName]->taskSet->actionSets)
        {
            for(Action* actn : aSet->tasks)
            {
                delete actn;
            }
            delete aSet;
        }
        delete this->lifeskillMapping[setName]->taskSet;
        delete this->lifeskillMapping[setName];
    }
}

//--------------------------------------------------------------------------------------------------------
//	Read in the actions.json file and place it into this->config
//--------------------------------------------------------------------------------------------------------
Json::Value ActionSerializer::readJsonFile()
{
    // Emit output signal.

    string line;
    string allLines;
    string errors;
    ifstream jsonFile (this->fileLocation.toStdString());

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
        // Emit output signal.
    }

    bool parsingSuccessful = reader->parse(allLines.c_str(), allLines.c_str() + allLines.size(), &root, &errors);

    if ( !parsingSuccessful )
    {
        // Emit output signal.
    }

    return root;
}

//--------------------------------------------------------------------------------------------------------
//	Loop over the Json::Value's stored in this->config   and create a mapping of actions
//	from the json.
//
//	Loop over the actions stored inside this->config.
//	Populate this->actionMappings with a key, and the vector of values for every action
//	that belongs under that given key (processing, batering)
//--------------------------------------------------------------------------------------------------------
void ActionSerializer::load()
{
    int actionSetIdCounter = 0;
    int monitorSetIdCounter = 0;
    int lifeskillSetCounter = 0;

    auto actions = this->config;

    for(auto lifeSkillSet : actions)
    {

        LifeSkillSet* newLifeSkillSet = new LifeSkillSet();
        newLifeSkillSet->id = lifeskillSetCounter;
        newLifeSkillSet->taskSet = new TaskSet();
        //------------------------------------------------------------------------------------
        //              TASKSET
        //------------------------------------------------------------------------------------

        //------------------------------------------
        // Determine the task set name
        //------------------------------------------
        switch(lifeSkillSet["SetType"].asInt())
        {
            case TST_PROCESSING:
                newLifeSkillSet->taskSet->name = "Processing";
                newLifeSkillSet->taskSet->type = 0;
                break;

            case TST_BARTERING:
                newLifeSkillSet->taskSet->name = "Bartering";
                newLifeSkillSet->taskSet->type = 1;
                break;
        }

        //----------------------------------------------
        // Loop over TaskSet to populate ActionSets
        //----------------------------------------------
        for(auto actSet : lifeSkillSet["TaskSet"])
        {
            ActionSet* newActSet = new ActionSet();
            newActSet->id = actionSetIdCounter;
            newActSet->name = QString::fromStdString(actSet["Name"].asString());

            //--------------------------------------
            //  Populate actions
            //--------------------------------------
            for(auto action : actSet["ActionSet"])
            {
                //----------------------------------
                // Add the actions to the action set
                //----------------------------------
                newActSet->tasks.append(this->filterAction(action));
            }

            newLifeSkillSet->taskSet->actionSets.append(newActSet);
            actionSetIdCounter++;
        }


        //------------------------------------------------------------------------------------
        //              MONITOR SET
        //------------------------------------------------------------------------------------
        //----------------------------------------------
        // Loop over MonitorSet to create the monitors
        //----------------------------------------------
        for(auto monitorSet : lifeSkillSet["MonitorSet"])
        {
            //------------------------------------
            // Monitor Request
            //------------------------------------
            QString monReqImgName = QString::fromStdString(monitorSet["Monitor"]["Request"]["imageName"].asString());
            QString monReqImgType = QString::fromStdString(monitorSet["Monitor"]["Request"]["imageType"].asString());
            int monReqType = monitorSet["Monitor"]["Request"]["type"].asInt();

            MonitorRequest* newMonitorRequest = new MonitorRequest( QString::fromStdString(monitorSet["Name"].asString()),
                                                                    monReqType,
                                                                    this->confSerializer->getImage(monReqImgName, monReqImgType, true));


            //------------------------------------
            // Monitor Event
            //------------------------------------
            QString monEvtImgName = QString::fromStdString(monitorSet["Monitor"]["Event"]["imageName"].asString());
            QString monEvtName = QString::fromStdString(monitorSet["Name"].asString());
            QString monEvtDependency = QString::fromStdString(monitorSet["Monitor"]["Event"]["dependency"].asString());
            int monEvtType = monitorSet["Monitor"]["Event"]["type"].asInt();
            MonitorEvent* newMonitorEvent = new MonitorEvent(RECT(),
                                                             POINT(),
                                                             monEvtType,
                                                             monEvtImgName,
                                                             monEvtName,
                                                             monEvtDependency);

            //------------------------------------
            // Monitor Set
            //------------------------------------
            MonitorSet* newMonitorSet = new MonitorSet(newMonitorRequest,
                                                       newMonitorEvent,
                                                       monitorSetIdCounter);
            newLifeSkillSet->monitorSets[QString::fromStdString(monitorSet["Name"].asString())] = newMonitorSet;
            monitorSetIdCounter++;
        }

        //------------------------------------------------------------------------------------
        //              NEXT SET SETTINGS
        //------------------------------------------------------------------------------------
        if(lifeSkillSet.isMember("NextSet"))
        {
            newLifeSkillSet->nextSet["Type"] = QString::fromStdString(lifeSkillSet["NextSet"]["Type"].asString());
            newLifeSkillSet->nextSet["Name"] = QString::fromStdString(lifeSkillSet["NextSet"]["Name"].asString());
        }

        //------------------------------------------------------------------------------------

        this->lifeskillMapping[newLifeSkillSet->taskSet->name] = newLifeSkillSet;

        lifeskillSetCounter++;
    }

}


//--------------------------------------------------------------------------------------------------------
Action* ActionSerializer::filterAction(Json::Value actn)
{
    Action* ab = nullptr;

    //------------------------------------------------------------------------------
    //	Determine if it is a conditional action, or just a normal action
    //------------------------------------------------------------------------------
    if(actn.isMember("condition"))
    {
        ConditionalAction *cond = new ConditionalAction(actn["actionType"].asInt(),
                                                        actn["actionInfo"].asInt());
        cond->init(actn);

        for(auto const& acts : actn["Actions"])
        {
            Action* subActn = this->filterAction(acts);
            cond->addAction(subActn);
        }

        ab = cond;
    }
    else
    {
        //----------------------------------------------------------------------------------------
        // Image Action
        //----------------------------------------------------------------------------------------
        if(actn["actionType"].asInt() <= AT_FIND_IMAGE_CLICK)
        {
            ImageAction *img = nullptr;
            QString imageName = QString::fromStdString(actn["imageName"].asString());
            QString imageType = QString::fromStdString(actn["imageType"].asString());

            if(this->confSerializer->checkImageExists(imageName))
            {
                img = new ImageAction(actn["actionType"].asInt(),
                                      actn["actionInfo"].asInt(),
                                      this->confSerializer->getImage(imageName, imageType, false));
            }
            else
            {
                img = new ImageAction(actn["actionType"].asInt(),
                                      actn["actionInfo"].asInt());
            }

            img->init(actn);
            ab = img;
        }
        //----------------------------------------------------------------------------------------
        //  MonitorActions
        //----------------------------------------------------------------------------------------
        else if(actn["actionType"].asInt() == AT_WAIT_MONITOR)
        {
            MonitorAction *mon = new MonitorAction(actn["actionType"].asInt(),
                                                   actn["actionInfo"].asInt(),
                                                   QString::fromStdString(actn["monitorName"].asString()));
            ab = mon;
        }
        //----------------------------------------------------------------------------------------
        // Keyboard Action
        //----------------------------------------------------------------------------------------
        else if(actn["actionType"].asInt() >= AT_PUSH_BUTTON && actn["actionType"].asInt() <= AT_PRESS_AND_RELEASE_BUTTON )
        {
            KeyboardAction *keyb = new KeyboardAction(actn["actionType"].asInt(),
                                                      actn["actionInfo"].asInt());
            keyb->init(actn);
            ab = keyb;
        }
        //----------------------------------------------------------------------------------------
        // Mouse Action
        //----------------------------------------------------------------------------------------
        else if(actn["actionType"].asInt() >= AT_MOVE_MOUSE && actn["actionType"].asInt() <= AT_SCROLL )
        {
            MouseAction *mactn = new MouseAction(actn["actionType"].asInt(),
                                                 actn["actionInfo"].asInt());
            mactn->init(actn);
            ab = mactn;
        }
    }

    return ab;
}

//--------------------------------------------------------------------------------------------------------
//	Return the LifeskillSet
//--------------------------------------------------------------------------------------------------------
LifeSkillSet* ActionSerializer::getLifeSkillSet(QString lifeSkillName)
{
    LifeSkillSet* newSet = new LifeSkillSet();
    TaskSet* newTaskSet = new TaskSet();

    LifeSkillSet* tempLifeSet = this->lifeskillMapping[lifeSkillName];

    //------------------------------------------------------------
    // Create new copies of every pointer object within
    // the LifeSkillSet object.
    //------------------------------------------------------------

    //----------------------------------------------
    //  TASK SET
    //----------------------------------------------
    // This might have been a bit of overkill as well.
    newTaskSet->name = tempLifeSet->taskSet->name;
    newTaskSet->type = tempLifeSet->taskSet->type;

    for(ActionSet* aSet : tempLifeSet->taskSet->actionSets)
    {
        ActionSet* newActionSet = new ActionSet();
        newActionSet->name = aSet->name;
        newActionSet->id = aSet->id;

        for(Action* act : aSet->tasks)
        {
            Action* newAct = nullptr;
            // Conditional Actions
            if(act->getInfo() == AI_CONDITIONAL)
            {
                ConditionalAction* condTmp = dynamic_cast<ConditionalAction*>(act);
                newAct = new ConditionalAction(*condTmp);
            }
            // Monitor Actions
            else if(act->getType() == AT_WAIT_MONITOR)
            {
                MonitorAction* monTmp = dynamic_cast<MonitorAction*>(act);
                newAct = new MonitorAction(*monTmp);
            }
            // Image Actions
            else if(act->getType() <= AT_FIND_IMAGE_CLICK)
            {
                ImageAction* imgTmp = dynamic_cast<ImageAction*>(act);
                newAct = new ImageAction(*imgTmp);
            }

            // Keyboard Actions
            else if(act->getType() >= AT_PUSH_BUTTON && act->getType() <= AT_PRESS_AND_RELEASE_BUTTON)
            {
                KeyboardAction* keyTmp = dynamic_cast<KeyboardAction*>(act);
                newAct = new KeyboardAction(*keyTmp);
            }

            // Mouse Actions
            else if(act->getType() >=AT_MOVE_MOUSE && act->getType() <=AT_SCROLL)
            {
                MouseAction* mouseTmp = dynamic_cast<MouseAction*>(act);
                newAct = new MouseAction(*mouseTmp);
            }
            newActionSet->tasks.append(newAct);
        }

        newTaskSet->actionSets.append(newActionSet);
    }

    //----------------------------------------------
    // MONITOR SET
    //----------------------------------------------
    for(QString mSetName : tempLifeSet->monitorSets.keys())
    {
        MonitorRequest* newMonReq = new MonitorRequest(*tempLifeSet->monitorSets[mSetName]->request);
        MonitorEvent* newMonEvt = new MonitorEvent(*tempLifeSet->monitorSets[mSetName]->event);
        MonitorSet* newMonitorSet = new MonitorSet(newMonReq, newMonEvt, 0);
        newSet->monitorSets[mSetName] = newMonitorSet;
    }

    newSet->taskSet = newTaskSet;
    newSet->nextSet = tempLifeSet->nextSet;
    return newSet;
}

//--------------------------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------------------------
TaskSet* ActionSerializer::getTaskSet(QString tSet)
{
    return this->lifeskillMapping[tSet]->taskSet;
}

//--------------------------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------------------------
QMap<QString, QString> ActionSerializer::getNextSetCond(QString workType)
{
    //  NOTE: Make sure there is a way to leave this empty in the json

    return this->lifeskillMapping[workType]->nextSet;
}
