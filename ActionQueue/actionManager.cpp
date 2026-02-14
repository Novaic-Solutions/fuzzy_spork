#include <ActionQueue/actionManager.hpp>

//8888888888888888888888888888888888888888888888888888888888888888888888
// Creates a pointer to the queue member object, then sends it over
// to the ActionQueue class object which will start the event loop
// thread, and return the thread object back here.
//8888888888888888888888888888888888888888888888888888888888888888888888
void ActionManager::startEventQueue()
{
    int *killFlag = &killLoop;
    queue<LifeSkillAction *> *eventsPtr = &this->lskillActionEvents;

    // Create the ActionQueue object
    this->eventLoop = ActionQueue(killFlag,eventsPtr);

    // Start the event loop thread and store it in
    this->eventQueue = this->eventLoop.startEventLoop();

}

void ActionManager::addItem(LifeSkillAction *item)
{
    // Adds item to the queue
    this->lskillActionEvents.push(item);
}

void ActionManager::stopEventQueue()
{
    this->killLoop = 1;
    this->eventQueue.join();
}
