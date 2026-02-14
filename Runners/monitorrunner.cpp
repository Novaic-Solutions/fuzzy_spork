#include "monitorrunner.hpp"

MonitorRunner::MonitorRunner()
{

}

MonitorRunner::~MonitorRunner()
{
    for(MonitorSet *mSet : this->monSets)
    {
        if(mSet != nullptr)
        {
            if(mSet->event != nullptr)
                delete mSet->event;

            if(mSet->request != nullptr)
                delete mSet->request;

            delete mSet;
        }
    }
    this->monSets.clear();
}

//--------------------------------------------------------------------------------------------------------
void MonitorRunner::setState(ManageRunner manageState)
{
    if(manageState.type == "running")
    {
        this->running = manageState.state;
    }
    if(manageState.type == "pause")
    {
        this->pause = manageState.state;
    }
    if(manageState.type == "stop")
    {
        this->running = manageState.state;
    }
}

//--------------------------------------------------------------------------------------------------------
void MonitorRunner::addNewMonitor(MonitorSet *req)
{
    monSets.append(req);
}

//--------------------------------------------------------------------------------------------------------
void MonitorRunner::checkMonitors()
{
    if(this->monSets.isEmpty())
    {
        return;
    }

    for(MonitorSet *mSet : this->monSets)
    {
        //Sleep(4000);

        bool test = mSet->request->performCheck(mSet->event);

        if(test)
        {
            emit monitorEvent(mSet->event);
        }
    }
}

//--------------------------------------------------------------------------------------------------------
void MonitorRunner::clearMonitors()
{
    for(MonitorSet *mSet : this->monSets)
    {
        delete mSet->event;
        delete mSet->request;
        delete mSet;
    }
    this->monSets.clear();
}

//--------------------------------------------------------------------------------------------------------
void MonitorRunner::run()
{
    this->running = true;

    // starting the infinite loop this way might cause
    // a blocking issue down the line when the program
    // goes to exit.
    while(this->running)
    {
        // Should cause it to loop until resumed.
        if(this->pause || this->monSets.isEmpty())
        {
            Sleep(1000);
        }
        else
        {
            checkMonitors();
            Sleep(50);
        }
    }
}
