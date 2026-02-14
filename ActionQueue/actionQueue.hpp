#ifndef ACTIONQUEUE_HPP
#define ACTIONQUEUE_HPP

#include <iostream>
#include <thread>
#include <queue>
#include <chrono>
#include <Lifeskills/lifeskillAction.hpp>

enum ACTION_QUEUE_STATUS
{
    STOPPED,
    STARTED,
    POPQUEUE,
    PAUSE,
    KILL
};

using namespace std;

//  This is the event loop / queue object. The ActionManager class
//  is responsible for managing this object

class ActionQueue
{
    private:
        int *killLoop;
        queue<LifeSkillAction *> *eventQueue;
        void static eventLoop(int *kill, queue<LifeSkillAction *> *events);

    public:
        ActionQueue(){};
        ActionQueue(int *killFlag, queue<LifeSkillAction *> *events);
        thread startEventLoop();
};

#endif // ACTIONQUEUE_HPP
