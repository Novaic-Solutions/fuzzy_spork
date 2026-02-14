#include "datacreate.hpp"


//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
DataCreate::DataCreate(ConfigSerializer *confSerializer, ActionSerializer *actnSerializer)
{
    this->confSerializer = confSerializer;
    this->actnSerializer = actnSerializer;
    this->keybd = new KeyboardFunctions();
    this->mouse = new MouseFunctions();
    this->imgSearch = new ImageSearch();
}


//----------------------------------------------------------------------------------------------------------
//  Populates a Processing Action Image Object with the correct GameImage objects.
//----------------------------------------------------------------------------------------------------------
void DataCreate::populateProcActionImage(ProcItem* procItem, Action* setActn)
{
    ImageAction* imageAction = dynamic_cast<ImageAction*>(setActn);
    GameImage* newGameImage;


    if( imageAction->getImageName() == "storage_material_1" )
    {
        auto storageMats = procItem->getStorageMats();
        newGameImage = new GameImage(*storageMats[0]);
        imageAction->setImage(newGameImage);
    }

    if( imageAction->getImageName() == "storage_material_2" )
    {
        auto storageMats = procItem->getStorageMats();
        newGameImage = new GameImage(*storageMats[1]);
        imageAction->setImage(newGameImage);
    }

    if( imageAction->getImageName() == "inventory_material_1" )
    {
        auto invMats = procItem->getInvMats();
        newGameImage = new GameImage(*invMats[0]);
        imageAction->setImage(newGameImage);
    }

    if( imageAction->getImageName() == "inventory_material_2" )
    {
        auto invMats = procItem->getInvMats();
        newGameImage = new GameImage(*invMats[1]);
        imageAction->setImage(newGameImage);
    }

}

//----------------------------------------------------------------------------------------------------------
// Populates a Bartering Action Image Object with the correct GameImage objects.
//----------------------------------------------------------------------------------------------------------
void DataCreate::populateBarterActionImage(BarterItem* barterItem, Action* setActn)
{
    ImageAction* imageAction = dynamic_cast<ImageAction*>(setActn);
    GameImage* newGameImage;

    //TODO: Need to add in a set of actions for the initial barter item
    //      Also need to add in the actions to unload the ship.

    if( imageAction->getImageName() == "outgoing_storage_item" )
    {
        newGameImage = this->confSerializer->getImage(barterItem->getItemName()+",storage","Bartering", true);
        imageAction->setImage(newGameImage);
    }
    if(imageAction->getImageName() == "outgoing_menu_item")
    {
        newGameImage = this->confSerializer->getImage(barterItem->getItemName()+",menu","Bartering", true);
        imageAction->setImage(newGameImage);
    }
    if(imageAction->getImageName() == "incoming_ship_item")
    {
        newGameImage = this->confSerializer->getImage(barterItem->getItemName()+",shipStorage","Bartering", true);
        imageAction->setImage(newGameImage);
    }



}

//----------------------------------------------------------------------------------------------------------
//  Create copies of MonitorSet pointers from the action serializer.
//----------------------------------------------------------------------------------------------------------
void DataCreate::copyMonitorSets(QMap<QString,MonitorSet*> &monSets, QMap<QString, StateObj> &monStates, QString workType)
{
    LifeSkillSet* tmpSet = this->actnSerializer->getLifeSkillSet(workType);

    for(QString key : tmpSet->monitorSets.keys())
    {
        MonitorSet* newSet = new MonitorSet(*tmpSet->monitorSets[key]);
        monSets.insert(key, newSet);
        std::shared_ptr<QString> stateString ( new QString("CONT"));
        StateObj newState = StateObj(stateString);
        monStates[key] = newState;
    }
}

//----------------------------------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------------------------------
void DataCreate::populateTransactions(QList<Transaction*> &items, QList<QString> itemNames, QString workType)
{
    if(workType == "Processing")
    {
        for(QString itemName: itemNames)
        {
            //----------------------------------------------------------------------------------------------
            // Create a new processing item object from the config serializer
            //----------------------------------------------------------------------------------------------
            ProcItem* newItem = dynamic_cast<ProcItem*>(this->confSerializer->getItemObject(workType, itemName, true));

            //----------------------------------------------------------------------------------------------
            // Create a new Task Set that will use the newly created processing item object
            //----------------------------------------------------------------------------------------------
            TaskSet* newTaskSet = new TaskSet();
            newTaskSet->name = this->actnSerializer->getTaskSet(workType)->name;
            newTaskSet->type = this->actnSerializer->getTaskSet(workType)->type;

            //----------------------------------------------------------------------------------------------
            // Create new ActionSet object that will be used inside the new new TaskSet object
            //----------------------------------------------------------------------------------------------
            for(ActionSet* aSet : this->actnSerializer->getTaskSet(workType)->actionSets)
            {
                ActionSet* newSet = new ActionSet();
                newSet->name = aSet->name;
                this->copyActions(*aSet, newSet, newItem);
                newTaskSet->actionSets.append(newSet);
            }

            //----------------------------------------------------------------------------------------------
            // Populate the processing item object with the correct GameImage objects.
            // Should go through and take the item for storage and inventory and populate the GameImage
            // with the correct game image object.
            //----------------------------------------------------------------------------------------------
            this->populateTaskSet(newItem, newTaskSet);

            // set the pixmap for the transaction?
            //Transaction<ProcItem*>* newTransaction = new Transaction<ProcItem*>(workType, newItem, newTaskSet);
            Transaction* newTransaction = new Transaction(workType, QMap<QString, Item*>{{itemName, newItem}}, newTaskSet);
            items.append(newTransaction);
        }
    }

    else if (workType == "Bartering")
    {

        // For bartering, itemNames is just the incoming grades to get. So blue, green, etc
        this->createBarterTransactions(items, itemNames, workType);

    }
}


//----------------------------------------------------------------------------------------------------------
//  Set the Next TaskSet Condition for the worker and a given taskset
//----------------------------------------------------------------------------------------------------------
void DataCreate::setNextTasksetCondition(QMap<QString, QString> &nextTask, QString workType)
{
    nextTask = this->actnSerializer->getNextSetCond(workType);
}

//----------------------------------------------------------------------------------------------------------
//  Copy the Action object pointers to a new ActionSet.
//  Also takes the item and sets it in the conditional actions.
//----------------------------------------------------------------------------------------------------------
void DataCreate::copyActions(const ActionSet &from, ActionSet* to, Item* item)
{
    for(Action* act : from.tasks)
    {
        Action* newAct = nullptr;

        //-----------------------------------------------------------------
        // Conditional Actions
        //-----------------------------------------------------------------

        //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        //! This may neede to change in the future for
        //! lifeskills that are not processing.
        //! With Processing,  just using the compare()
        //! function is enough to determine if the
        //! action should be copied.
        //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        if(act->getInfo() == AI_CONDITIONAL)
        {
            ConditionalAction* condTmp = dynamic_cast<ConditionalAction*>(act);
            condTmp->setItem(item);

            //-----------------------------------
            //  Use the comparison function
            //  in the conditional action
            //  to check and see if thee
            //  item meets the requirements.
            //  If not then there is no
            //  need to include this action
            //-----------------------------------
            if(condTmp->compare())
            {
                newAct = new ConditionalAction(*condTmp);
            }
            else
            {
                continue;
            }
        }

        //-----------------------------------------------------------------
        // Monitor Actions
        //-----------------------------------------------------------------
        else if(act->getType() == AT_WAIT_MONITOR)
        {
            MonitorAction* monTmp = dynamic_cast<MonitorAction*>(act);
            newAct = new MonitorAction(*monTmp);
        }

        //-----------------------------------------------------------------
        // Image Actions
        //-----------------------------------------------------------------
        else if(act->getType() <= 2)
        {
            ImageAction* imgTmp = dynamic_cast<ImageAction*>(act);
            newAct = new ImageAction(*imgTmp);
        }

        //-----------------------------------------------------------------
        // Keyboard Actions
        //-----------------------------------------------------------------
        else if(act->getType() >= 4 && act->getType() <= 7)
        {
            KeyboardAction* keyTmp = dynamic_cast<KeyboardAction*>(act);
            newAct = new KeyboardAction(*keyTmp);
        }

        //-----------------------------------------------------------------
        // Mouse Actions
        //-----------------------------------------------------------------
        else if(act->getType() >=8 && act->getType() <=13)
        {
            MouseAction* mouseTmp = dynamic_cast<MouseAction*>(act);
            newAct = new MouseAction(*mouseTmp);
        }

        to->tasks.append(newAct);
    }
}

//----------------------------------------------------------------------------------------------------------
//  Populates a TaskSet with the correct GameImage objects.
//----------------------------------------------------------------------------------------------------------
void DataCreate::populateTaskSet(Item* item, TaskSet* tSet)
{

    // loop over tset->actionSets
    for(ActionSet* aset : tSet->actionSets)
    {
        // loop over aset->tasks
        for(Action* actn : aset->tasks)
        {
            this->populateActionsImages(actn, item);
        }
    }

}

//----------------------------------------------------------------------------------------------------------
//  Loop through the actions to populate them
//----------------------------------------------------------------------------------------------------------
void DataCreate::populateActionsImages(Action* actn, Item* item)
{
    //---------------------------------------------------------------
    // Conditional actions are containers for other actions. so
    // loop over them recursively.
    //---------------------------------------------------------------
    if (actn->getType() == AT_CONDITIONAL)
    {
        ConditionalAction* cActn = dynamic_cast<ConditionalAction*>(actn);
        for(Action* subActn : cActn->getActions())
        {
            this->populateActionsImages(subActn, item);
        }
    }
    //---------------------------------------------------------------
    // check if task is imageAction and if so set the image object.
    //---------------------------------------------------------------
    else if(actn->getType() <= 2)
    {
        if(item->getType() == "Processing")
        {
            ProcItem* tmpItem = dynamic_cast<ProcItem*>(item);
            this->populateProcActionImage(tmpItem, actn);
        }
        //---- Add bartering and others.
    }
}

//----------------------------------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------------------------------
void DataCreate::loadAvailableBarters(QList<Transaction*> &items, QString grade)
{
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    //! THESE VARIABLES ARE FOR TESTING AND DEBUGGING
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    QList<QList<QString>> availableBarters;

    //------------------------------------------------------------------------------------------
    // Create temporary lists  for the items to be used in the loop.
    // This will allow for the items to be poped out as theyre found.
    //------------------------------------------------------------------------------------------
    QList<QString> outgoingItems;
    QList<QString> incomingItems = this->confSerializer->getBarterConfig()->getAllBarterItemsByGrade().value(grade.toLower());

    if(grade=="Green")
        outgoingItems = this->confSerializer->getBarterConfig()->getAllBarterItemsByGrade().value("white");
    else if(grade=="Blue")
        outgoingItems = this->confSerializer->getBarterConfig()->getAllBarterItemsByGrade().value("green");
    else if(grade=="Yellow")
        outgoingItems = this->confSerializer->getBarterConfig()->getAllBarterItemsByGrade().value("blue");
    else if(grade=="Orange")
        outgoingItems = this->confSerializer->getBarterConfig()->getAllBarterItemsByGrade().value("yellow");

    //------------------------------------
    // used to track rows and scrolling
    //------------------------------------
    int count = 0;

    Sleep(3000);
    //------------------------------------------------------------------------------------------
    // Loop over the items to find the available barters.
    //------------------------------------------------------------------------------------------
    do
    {
        count = 0;
        //--------------------------------------------------------------------------------------
        // Loop over each item row
        //--------------------------------------------------------------------------------------
        for(QString rowName : this->confSerializer->getBarterConfig()->getItemRows().keys())
        {
            //std::cout << std::endl << "Checking row: " << rowName.toStdString() << std::endl;
            qDebug() << "Checking row: " << rowName;

            //----------------------------------------------------------------------------------
            // Check to see if the path icon is in the first column. If not then there is no
            // row available here, so skip it.
            //----------------------------------------------------------------------------------
            GameImage* tempPathIcon = this->confSerializer->getBarterConfig()->getUiImage("barter_path_icon");
            tempPathIcon->setSearchArea(this->confSerializer->getBarterConfig()->getItemRow(rowName)[0]);


            if(!this->imgSearch->checkImage(*tempPathIcon))
            {
                //std::cout << "No Path Icon found for row: " << rowName.toStdString() << std::endl;
                qDebug() << "No Path Icon found for row: " << rowName;
                continue;
            }

            for(QString item : outgoingItems)
            {

                //------------------------------------------------------------------------------
                // Check to make sure that the item being checked for hasnt already been found.
                //------------------------------------------------------------------------------
                bool checker = false;
                for(QList<QString> availBarter : availableBarters)
                {
                    if(availBarter.contains(item))
                    {
                        checker=true;
                        break;
                    }
                }
                if(checker)
                    continue;

                //------------------------------------------------------------------------------
                // From here, we loop over the items to see what is found.
                //
                // To check to see if there are  no more rows and thus scrolling isnt needed,
                // can use the arrow icon next to the location in the window.
                //
                // Otherwise, check all 5 rows then scroll 5 times down.
                //
                // Since this is now a game image that is set with the search area,
                // it could be used to create a copy of itself and then placed in the
                // transaction for this round of bartering.
                //------------------------------------------------------------------------------
                GameImage* tempOutgoing = this->confSerializer->getBarterConfig()->getMenuItemImage(item);
                tempOutgoing->setSearchArea(this->confSerializer->getBarterConfig()->getItemRow(rowName)[1]);

                if(this->imgSearch->checkImage(*tempOutgoing))
                {
                    for(QString inItem : incomingItems)
                    {
                        GameImage* tempIncoming = this->confSerializer->getBarterConfig()->getMenuItemImage(inItem);
                        tempIncoming->setSearchArea(this->confSerializer->getBarterConfig()->getItemRow(rowName)[2]);

                        if(this->imgSearch->checkImage(*tempIncoming))
                        {
                            //---------------------------------------------------
                            // Creeate a new Barter Item object. The "item"
                            // represents the incoming item from the barter.
                            // So the image is the incoming item.
                            // It also holds which outgoing item was traded for.
                            //---------------------------------------------------
                            BarterItem*  newItem = dynamic_cast<BarterItem*>(this->confSerializer->getItemObject("Bartering", item+",menu", true));
                            //BarterItem* newItem =
                            newItem->setIncoming(this->confSerializer->getImage(inItem+",shipStorage", "Bartering", true));
                            newItem->setOutgoing(this->confSerializer->getImage(item+",storage", "Bartering", true));

                            //---------------------------------------------------
                            // Createe the new TaskSet for the Barter
                            //---------------------------------------------------
                            TaskSet* newTaskSet = new TaskSet();
                            newTaskSet->name = this->actnSerializer->getTaskSet("Bartering")->name;
                            newTaskSet->type = this->actnSerializer->getTaskSet("Bartering")->type;

                            //---------------------------------------------------
                            // Create the Actionset for thee taskset
                            //---------------------------------------------------
                            for(ActionSet* aSet : this->actnSerializer->getTaskSet("Bartering")->actionSets)
                            {
                                ActionSet* newSet = new ActionSet();
                                newSet->name = aSet->name;
                                this->copyActions(*aSet, newSet, newItem);
                                newTaskSet->actionSets.append(newSet);
                            }

                            this->populateTaskSet(newItem, newTaskSet);

                            // set the pixmap for the transaction?
                            //Transaction<ProcItem*>* newTransaction = new Transaction<ProcItem*>(workType, newItem, newTaskSet);
                            Transaction* newTransaction = new Transaction("Bartering", QMap<QString, Item*>{{inItem, newItem}}, newTaskSet);
                            items.append(newTransaction);

                            availableBarters.append({item, inItem});
                            //---------------------------------------------------
                            // Add the item to the list of available barters.
                            //---------------------------------------------------
                            outgoingItems.removeOne(item);
                            incomingItems.removeOne(inItem);
                            count++;
                            break;
                        }
                    }
                }
            }
        }

        if (count==5)
        {
            QList<RECT> scrollRow = this->confSerializer->getBarterConfig()->getItemRow("third_row");
            POINT scrollPoint = { ((scrollRow[1].left + scrollRow[1].right)/2)+this->confSerializer->getBarterConfig()->getWindowTopLeft().x,
                                 ((scrollRow[1].top + scrollRow[1].bottom)/2)+this->confSerializer->getBarterConfig()->getWindowTopLeft().y};

            // Scroll down 5 times.
            for(int i=0; i<=5; i++)
            {
                this->mouse->mouseEvent("down", scrollPoint ,-1,1);
            }
        }
    }
    while(count==5);


    qDebug() << "------------------------------------------------------";
    qDebug() << "GRADE: " << grade;

    for(QList<QString> barter : availableBarters)
    {
        //std::cout<<"Outgoing - " << barter[0].toStdString() << "  Incoming - " << barter[1].toStdString()<<std::endl;
        qDebug() << "Outgoing - " << barter[0] << "  Incoming - " << barter[1];
    }
    //}
}

//----------------------------------------------------------------------------------------------------------
//
//----------------------------------------------------------------------------------------------------------
void DataCreate::createBarterTransactions(QList<Transaction*> &items, QList<QString> itemNames, QString workType )
{
    Sleep(5000);

    //------------------------------------------------------------------------------------------
    // Add some output to the  UI stating   that i ts l  oading available barters.
    //------------------------------------------------------------------------------------------
    this->keybd->pressReleaseKey("esc", 2000);
    this->keybd->pressReleaseKey('3', 2000);

    //------------------------------------------------------------------------------------------
    // Locate the barter window top left point.
    //------------------------------------------------------------------------------------------
    POINT barterWindowTopLeft = this->imgSearch->findImage(*this->confSerializer->getImage("barterWindow", "Ui", false), false);

    if(barterWindowTopLeft.x == 0 && barterWindowTopLeft.y == 0)
    {
        // Add some output to the UI stating that it could not locate the barter window.
        //std::cout<<"Couldnt locate the barter window" << std::endl;
        qDebug() << "Couldnt locate the barter window";
        return;
    }

    //------------------------------------------------------------------------------------------
    // Sets the barter window top left point in the config file.
    // Adjusts all of the UI points in the barter config.
    //------------------------------------------------------------------------------------------
    this->confSerializer->getBarterConfig()->setBarterWindow(barterWindowTopLeft);

    Sleep(2000);
    // select  more than 3
    this->mouse->click("left", this->confSerializer->getBarterConfig()->getUiPoint("amount_dropdown","drop"), 1);
    Sleep(1000);
    this->mouse->click("left", this->confSerializer->getBarterConfig()->getUiPoint("amount_dropdown","three_plus"), 1);
    Sleep(1000);
    this->mouse->moveMouse(50,50);
    Sleep(1000);
    //for(QString grade : allItems.keys())
    //{



    for(QString grade : itemNames)
    {
        QList<QString> barterOptions = {"Green","Blue","Yellow","Orange"};

        // Bartering is going to require a different way of passing in the item names,
        // because it isnt just a stacked list, instead its going to end but being pairs.
        // itemNames - Green, Blue, Yellow, Orange
        if(!barterOptions.contains(grade))
            continue;

        //------------------------------------------------------------------------------------------
        // Select tier from dropdown
        //------------------------------------------------------------------------------------------
        Sleep(1000);
        this->mouse->click("left", this->confSerializer->getBarterConfig()->getUiPoint("barter_levels", "drop"), 1);
        Sleep(1000);
        this->mouse->click("left", this->confSerializer->getBarterConfig()->getGradeToLevelTier(grade), 1);
        Sleep(1000);
        this->mouse->moveMouse(50,50);
        Sleep(1000);


        this->loadAvailableBarters(items, grade);
    }

    this->keybd->pressReleaseKey("esc", 2000);
}
