#include "worker.hpp"

Worker::Worker(DataCreate* dCreator)
{
    this->monitorRunner = new MonitorRunner();
    this->dCreate = dCreator;

    //------------------------------------
    //  Connect Signals and Slots
    //------------------------------------
    connect(this->monitorRunner, &MonitorRunner::finished, this, &QObject::deleteLater);

    //---------------------------
    //   Monitoring
    //---------------------------
    connect(this->monitorRunner, &MonitorRunner::monitorEvent, this, &Worker::newMonitorEvent);
    //connect(this->monitorRunner, &MonitorRunner::sendOutput, this, &Worker::screenOutput);
    connect(this, &Worker::newMonitor, this->monitorRunner, &MonitorRunner::addNewMonitor);
    connect(this, &Worker::managerMonitorRunner, this->monitorRunner, &MonitorRunner::setState);
    connect(this, &Worker::workFinished, this->monitorRunner, &MonitorRunner::clearMonitors);
}

//----------------------------------------------------------------------------------------------------------
//  Destructor
//----------------------------------------------------------------------------------------------------------
Worker::~Worker()
{
    this->monitorRunner->terminate();
    delete monitorRunner;

    if(! this->items.empty())
    {
        for(Transaction* trans : this->items)
        {
            for(auto obj : trans->getWorkObject())
            {
                delete obj;
            }

            delete trans;
        }
    }


    if(! this->monSets.empty())
    {
        for(QString key : this->monSets.keys())
        {
            delete this->monSets[key]->event;
            delete this->monSets[key]->request;
            delete this->monSets[key];
        }
    }
}

//----------------------------------------------------------------------------------------------------------
//  Create Seed for randomizer
//----------------------------------------------------------------------------------------------------------
int Worker::createSeed()
{
    std::chrono::milliseconds ms = std::chrono::duration_cast< std::chrono::milliseconds >(std::chrono::system_clock::now().time_since_epoch());
    int seed = ms.count() / 1000;
    return seed;
}

long Worker::getRandomTime(int min, int max)
{
    srand(this->createSeed());
    int pauseTime = rand() % max + min;
    return pauseTime;
}


//----------------------------------------------------------------------------------------------------------
//  slot for when a new TaskRequest is recieved.
//  the incoming TaskRequest should be made up of copied pointers, so they can be deleted
//  without affecting the original data.
//----------------------------------------------------------------------------------------------------------
void Worker::newTaskRequest(TaskRequest* newReq)
{
    if(this->checkReadyForNewRequest())
    {
        //------------------------------------
        //  Set the work type. Corresponds
        //  to which lifeskill is being
        //  executed.
        //------------------------------------
        this->workType = newReq->workType;

        //-------------------------------------------
        // Use DataCreate to populate the variables
        // used inside of the worker thread
        //-------------------------------------------
        this->dCreate->setNextTasksetCondition(this->nextTaskSetCondition, newReq->workType);

        //-------------------------------------------
        // All that is passed to the worker is
        // QStrings listing the items to be used
        // and the work type to be done.  The
        // Transactions are created here from
        // those strings.
        //-------------------------------------------
        this->dCreate->populateTransactions(this->items, newReq->items, newReq->workType);


        this->dCreate->copyMonitorSets(this->monSets, this->monStates, newReq->workType);

        if(this->nextTaskSetCondition["Type"] != "None")
        {
            this->loopTaskSets = true;
        }


        for(QString key : this->monSets.keys())
        {
            emit this->newMonitor(this->monSets[key]);
        }
    }

    delete newReq;
    Sleep(3000);
}

//----------------------------------------------------------------------------------------------------------
//  Loop over task request searching for option flags
//----------------------------------------------------------------------------------------------------------
void Worker::setOptions(TaskRequest* req)
{
    for(QString name : req->items)
    {
        if(req->workType == "Bartering")
        {
            if(name == "Sell_Tier_5")
                this->options["Sell_Tier_5"] = true;
            else
                this->options[name] = false;
            if(name == "Continuous")
                this->options["Continuous"] = true;
            else
                this->options[name] = false;

        }
    }
}

//------------------------------------------------------------------------------------------------  ----------
// slot for when a monitor event is recieved
//----------------------------------------------------------------------------------------------------------
void Worker::newMonitorEvent(MonitorEvent *evnt)
{
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    //! NOTE: REWORK THE MONITOR ACTIONS TO BE ABLE TO
    //! WAIT FOR MULTIPLE MONITOR EVENTS WITH AN OR STATEMENT
    //! OTHERWISE PROCESSING WONT WORK ENTIRELY.
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    if(this->monStates[evnt->name()] == "NEXT")
    {
        return;
    }
    else if(evnt->dependency() == "None")
    {
        this->monStates[evnt->name()].setState("NEXT");
        emit this->sendOutput(evnt->toString());
    }
    else if(this->monStates[evnt->dependency()] == "NEXT" )
    {
        this->monStates[evnt->name()].setState("NEXT");
        emit this->sendOutput(evnt->toString());
    }
}

//----------------------------------------------------------------------------------------------------------
void Worker::manageWorker(ManageRunner manageState)
{
    if(manageState.type == "pause")
    {
        this->pause = true;
    }
    if(manageState.type == "resume")
    {
        this->pause = false;
    }
    if(manageState.type == "stop")
    {
        this->stop = true;
    }

    emit this->managerMonitorRunner(manageState);
}

//----------------------------------------------------------------------------------------------------------
//  Function for checking if there is already a TaskSet that has been set.
//----------------------------------------------------------------------------------------------------------
bool Worker::checkReadyForNewRequest()
{
    if(this->items.isEmpty())
    {
        return true;
    }
    else
    {
        emit this->sendOutput("There is already a task set in progress. Please wait for it to finish.");
        return false;
    }
}

//----------------------------------------------------------------------------------------------------------
//  Reset the statuses of each of the monitor booleans
//----------------------------------------------------------------------------------------------------------
void Worker::resetMonitorStates()
{
    for(QString key : this->monStates.keys())
    {
        if(key == nextTaskSetCondition["Name"])
            continue;

        this->monStates[key].setState("CONT");
    }
}

//----------------------------------------------------------------------------------------------------------
//  Clean up all of the pointers in the Worker instance
//----------------------------------------------------------------------------------------------------------
void Worker::cleanUpWorker()
{
    this->loopTaskSets = false;
    this->nextTaskSetCondition.clear();
    this->workType = "";

    //-----------------------------------
    // Clean up tasks
    //-----------------------------------
    //delete this->tasks;
    //this->tasks = nullptr;

    //-----------------------------------
    // Clean up WorkerSets
    //-----------------------------------
    /*if(!this->workerSets.empty())
    {
        for(WorkerSet* wSet : this->workerSets)
        {
            this->cleanUpWorkerSet(wSet);
        }
    }
    this->workerSets.clear();
    */

    if(! this->items.empty())
    {
        for(Transaction* trans : this->items)
        {
            for(auto obj : trans->getWorkObject())
            {
                delete obj;
            }

            delete trans;
        }
    }
    this->items.clear();

    //-----------------------------------
    // Clean up Monitors
    //-----------------------------------
    for(QString key : this->monSets.keys())
    {
        delete this->monSets[key]->event;
        delete this->monSets[key]->request;
        delete this->monSets[key];
    }
    this->monSets.clear();

    this->monStates.clear();

    //-----------------------------------
    // Signal to the monitor runner to
    // clean itself up.
    //-----------------------------------
    emit this->workFinished();
}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
void Worker::doWork()
{

    while(!this->items.isEmpty())
    {

        //---------------------------------------------
        //  Check the state vvariables
        //---------------------------------------------
        while(this->pause)
        {
            Sleep(1000);
        }

        if(this->stop)
        {
            this->cleanUpWorker();
            return;
        }

        //-----------------------------------------------------------------------------
        // set current item here with a signal that connects to
        // a slot on the main window that updates the current item image and label
        //-----------------------------------------------------------------------------
        //emit this->setCurrentItemLabel(this->workerSets[0]->item->getItemName());
        //emit this->setItemAreaImage(this->workerSets[0]->item->getImage()->getPixelMap());

        //emit this->setCurrentItemLabel(this->workerSets[0]->currentItem);
        //emit this->setItemAreaImage(this->workerSets[0]->itemImage);

        //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        //! TODO   In order to set the search area label with a QPixmap of the
        //! area of the screen the program is searching for, the actions
        //! may need to all be made into QObject so they can send signals
        //! because the screenshot is taken inside of the image action itself.
        //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        if(this->loopTaskSets)
        {
            if(this->nextTaskSetCondition["Type"] == "Monitor")
            {
                /*if(this->monStates[nextTaskSetCondition["Name"]] == "NEXT")
                {
                    std::cout<<"TESTING"<<std::endl;
                }*/
                //------------------------------------------------------------
                // Whenever the monitor that is being used to determine
                // to continue looping on the item is sent, it will
                // set the state of the monitor to "NEXT".
                // So for every iteration, set it to CONT so that the
                // monitor must signal sometime within that loop.
                //------------------------------------------------------------
                do
                {
                    monStates[nextTaskSetCondition["Name"]].setState("CONT");
                    this->loopOverItems(this->items[0]);
                    //-------------------------------------------------------
                    // If the stop button is pushed, break out of the loops
                    //-------------------------------------------------------
                    if(this->stop)
                    {
                        break;
                    }
                    long sleepTime = this->getRandomTime(5,1);
                    emit this->sendOutput("Sleeping for " + QString::number(sleepTime) + " minutes.");
                    qDebug() << "Sleeping for " << sleepTime << " minutes.";
                    Sleep( sleepTime * 60000 );
                }
                while( this->monStates[nextTaskSetCondition["Name"]] == "NEXT" );
            }
        }
        else
        {
            this->loopOverItems(this->items[0]);
        }

        //------------------------------------------------------------------------------
        // Now that this WorkerSet is finished, free up the memory and move to the next.
        //------------------------------------------------------------------------------
        //WorkerSet* wSet = this->workerSets.takeFirst();
        //this->cleanUpWorkerSet(wSet);
        Transaction* tempT = this->items.takeFirst();
        delete tempT;
    }

}

//----------------------------------------------------------------------------------------------------------
//  Loop over the TaskSet
//----------------------------------------------------------------------------------------------------------
void Worker::loopOverItems(Transaction* trans)
{


    for(ActionSet* aSet : trans->getTaskSet()->actionSets)
    {
        emit this->setCurrentTaskLabel(aSet->name);

        for(Action* act : aSet->tasks)
        {
            while(this->pause)
            {
                Sleep(1000);
            }
            if(this->stop)
            {
                return;
            }

            //std::cout << std::endl << "---------- Executing Action -------------" << std::endl;
            qDebug() << "---------- Executing Action -------------";
            act->displayInfo();

            //-----------------------------------------------------------
            // If the action is a monitor action, set the state so
            // it can be tied to a monitor.
            //-----------------------------------------------------------
            if(act->getType() == AT_WAIT_MONITOR)
            {
                auto monAct = dynamic_cast<MonitorAction*>(act);
                monAct->setState( monStates[monAct->getMonitorEventName()] );
            }

            act->execute();

            Sleep(1000);

        }
    }


    //---------------------------------------------
    //  Reset the monitor states to "CONT"
    //---------------------------------------------
    this->resetMonitorStates();
}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
void Worker::run()
{
    this->running = true;

    //this->actionRunner->start();
    this->monitorRunner->start();

    while(!this->stop)
    {
        //-------------------------------------------------------
        // Wait for workerSets to be populated with something.
        // Or if pause is enabled, wait.
        //-------------------------------------------------------
        if(this->pause || this->items.empty())
        {
            qDebug("Sleeping, waiting for items to load up");
            Sleep(1000);
        }

        else
        {
            try
            {
                this->doWork();
            }
            catch(const exception& e)
            {
                qDebug() << e.what();
                this->cleanUpWorker();
                return;
            }
        }
    }

    //this->actionRunner->terminate();
    this->monitorRunner->terminate();
    return;

}
