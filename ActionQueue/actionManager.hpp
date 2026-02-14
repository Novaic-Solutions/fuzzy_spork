/*
 * Class for managing the event queue as well as adding any items
 * to it for execution
*/
#ifndef ACTIONMANAGER_HPP
#define ACTIONMANAGER_HPP

#include <iostream>
#include <queue>
#include <thread>
#include <ActionQueue/actionQueue.hpp>
#include <Lifeskills/lifeSkillAction.hpp>

using namespace std;

//  Performs the actual management of the queue as well as
//  the placing of items on to it.
class ActionManager
{
    private:
        queue<LifeSkillAction *> lskillActionEvents;
        int killLoop =0;
        thread eventQueue;
        ActionQueue eventLoop;

    public:
        ActionManager(){};
        void startEventQueue();
        void stopEventQueue();
        void addItem(LifeSkillAction *item);
};

#endif // ACTIONMANAGER_HPP
