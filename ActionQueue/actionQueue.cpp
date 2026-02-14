#include <ActionQueue/actionQueue.hpp>

ActionQueue::ActionQueue(int *killFlag, queue<LifeSkillAction *> *events)
{
    this->killLoop=killFlag;
    this->eventQueue=events;
}

//  Should the loop ever really stop other than on exit?
//  How should it go about performing a pause, checking
//  to see if it is currently executing an action, etc.
void ActionQueue::eventLoop(int *kill, queue<LifeSkillAction *> *events)
{
    chrono::milliseconds timespan(100);
    chrono::milliseconds t(2000);
    int status = STOPPED;

    while(true)
    {
        int finished = 0;
        int *popqueue = &finished;

        //if(*kill==KILL)
        //{
        //    break;
        //}

        if(events->empty())
        {
            // breaks out if there has already been events placed on the queue.
            //if(status == STARTED)
            //{
            //    break;
            //}
            this_thread::sleep_for(timespan);
            continue;
        }

        //888888888888888888888888888888888888888
        // Starts the actual thread action.
        //888888888888888888888888888888888888888
        events->front()->startAction(popqueue,kill);

        //8888888888888888888888888888888888888888888888888888
        // Set the STARTED var to true, showing that if the
        // events queue is empty after this then the task is
        // completed.
        //8888888888888888888888888888888888888888888888888888
        status = STARTED;

        //888888888888888888888888888888888888888888888888888888888888888888888888
        //  Sleep until the action is completed.
        //  Since pointers are used, the object itself starts but this main loop
        //  will continue to loop without caring if the object is still running
        //888888888888888888888888888888888888888888888888888888888888888888888888
        while(finished != POPQUEUE)
        {
            cout << "SLEEPIN" << endl;
            this_thread::sleep_for(timespan);
        }

        events->front() = nullptr;
        delete events->front();
        events->pop();
        this_thread::sleep_for(t);
        cout << "POPPED, NEXTTTT" << endl;
    }

}

// ITS PRESSING 2 THEN ESCAPE NOT THE OTHER WAY AROUND

thread ActionQueue::startEventLoop()
{
    // Passes in a pointer to the kill flag, and the event queue
    thread testThread(eventLoop,this->killLoop,this->eventQueue);
    return testThread;
}
