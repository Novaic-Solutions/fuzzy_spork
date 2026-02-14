#ifndef ACTIONLISTENER_H
#define ACTIONLISTENER_H

#include <iostream>
#include <string>
#include <thread>
#include <queue>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include "Lifeskills/lifeSkillAction.hpp"

using namespace std;

#define EXIT_THREAD		1
#define ACTION_EVENT	2

struct ActionEvent;

class ActionListener
{

public:
    ActionListener(const char* threadName);
    ~ActionListener();

    bool startListener();
    void exitListener();
    void addEvent(shared_ptr<LifeSkillAction> event);

private:
    ActionListener(const ActionListener&) = delete;
    ActionListener&  operator=(const ActionListener&) = delete;

    void eventLoop();

    queue<shared_ptr<ActionEvent>> eventQueue;
    unique_ptr<thread> actionRunner;
    mutex actionMutex;
    condition_variable actionCV;
    const char* THREAD_NAME;

};

#endif // ACTIONLISTENER_H
