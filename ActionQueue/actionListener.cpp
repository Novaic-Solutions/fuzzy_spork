#include "actionListener.h"

struct ActionEvent
{
    ActionEvent(int i, shared_ptr<void> m)
    {
        id = i;
        event = m;
    }

    int id;
    shared_ptr<void> event;
};

ActionListener::ActionListener(const char* threadName) : THREAD_NAME(threadName)
{
}

ActionListener::~ActionListener()
{
    exitListener();
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888
//	Creates a new thread of itself and stores it in its own private variable.
//	I guess its a way of putting itself into a thread and storing a pointer
//	of its threaded self in a variable it can access.
//888888888888888888888888888888888888888888888888888888888888888888888888888888
bool ActionListener::startListener()
{
    if(!actionRunner)
    {
        actionRunner = unique_ptr<thread>(new thread(&ActionListener::eventLoop, this));
    }
    return true;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888
//	Put a message on the queue signaling that the thread is going to exit
//888888888888888888888888888888888888888888888888888888888888888888888888888888
void ActionListener::exitListener()
{
    if(!actionRunner)
        return;
    shared_ptr<ActionEvent> actionEvent(new ActionEvent(EXIT_THREAD,0));
    {
        lock_guard<mutex> lock(actionMutex);
        eventQueue.push(actionEvent);
        actionCV.notify_one();
    }

    actionRunner->join();
    actionRunner = nullptr;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888
//	Creates a new ActionEvent object that stores the Action parameter plus
//	an identifier, then places it on the event queue.
//888888888888888888888888888888888888888888888888888888888888888888888888888888
void ActionListener::addEvent(shared_ptr<LifeSkillAction> event)
{
    shared_ptr<ActionEvent> actionEvent (new ActionEvent(ACTION_EVENT, event));
    unique_lock<mutex> lk(actionMutex);
    eventQueue.push(actionEvent);
    actionCV.notify_one();
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888
//	Function that is executed in the loop thread
//888888888888888888888888888888888888888888888888888888888888888888888888888888
void ActionListener::eventLoop()
{
    while(1)
    {
        //88888888888888888888888888888888888888888888888888888888888888
        //	Get an event off of the Queue and place it into --aEvent--
        //	If the queue is currently empty, this blocks and waits
        //	until an item is placed on the queue.
        //88888888888888888888888888888888888888888888888888888888888888
        shared_ptr<ActionEvent> aEvent;
        {
            unique_lock<mutex> lk(actionMutex);

            while(eventQueue.empty())
            {
                actionCV.wait(lk);
            }

            if(eventQueue.empty())
            {
                continue;
            }

            cout << "Recieved new event" << endl;

            aEvent = eventQueue.front();
            eventQueue.pop();
        }

        switch (aEvent->id)
        {
            case ACTION_EVENT:
            {
                auto userData = static_pointer_cast<LifeSkillAction>(aEvent->event);
                cout << "Executing new event" << endl;
                userData->startAction();
                cout << "Finished executing" << endl;
                break;
            }

            //	Kill the event listener loop
            case EXIT_THREAD:
            {
                //exitListener();
                cout << "Exit thread event" << endl;
                return;
            }

            default:
                //ASSERT();
                cout << "Nothing" << endl;
                break;
        }

    }
}
