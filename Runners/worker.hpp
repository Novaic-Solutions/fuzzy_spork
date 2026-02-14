#ifndef WORKER_HPP
#define WORKER_HPP

#include <QThread>
#include <QList>
#include <QMap>
#include <QPixmap>
#include <windows.h>
#include <stdlib.h>
#include <cstdlib>
#include <chrono>
#include "DataObjects.hpp"
#include "datacreate.hpp"
#include "Monitors/monitorevent.hpp"
#include "Monitors/monitorrequest.hpp"
#include "Runners/monitorrunner.hpp"



class Worker : public QThread
{
    Q_OBJECT

    void run() override;

    private:
        //-----------------------------
        // State Variables
        //-----------------------------
        bool running = false;
        bool pause = false;
        bool stop = false;

        //-----------------------------
        // Randomize Sleep Time
        //-----------------------------
        int createSeed();
        long getRandomTime(int min, int max);

        //-----------------------------
        // Option Flags
        //-----------------------------
        QMap<QString, bool> options;

        //-----------------------------
        // RUNNER THREADS
        //-----------------------------
        MonitorRunner *monitorRunner;

        //-----------------------------
        // Functionality Variables
        //-----------------------------
        DataCreate *dCreate;

        //-----------------------------
        // Do tasksets loop until
        // a monitor even
        //-----------------------------
        bool loopTaskSets = false;
        QMap<QString, QString> nextTaskSetCondition;

        //-----------------------------
        //  Variables
        //-----------------------------
        QString workType;
        QMap<QString, MonitorSet*> monSets;
        QMap<QString, StateObj> monStates;
        QList< Transaction* > items;

        //-----------------------------
        //  FUNCTIONS
        //-----------------------------
        bool checkReadyForNewRequest();
        void setOptions(TaskRequest* req);
        void resetMonitorStates();
        void loopOverItems(Transaction* trans);
        void cleanUpWorker();
        void cleanUpTransaction(Transaction* trans);
        void doWork();

    public:
        Worker(DataCreate* dCreator);
        ~Worker();

    signals:
        void newMonitor(MonitorSet *req); // emitted to screen monitor with a new monitor request
        void monitorEventRecieved(MonitorEvent *evnt); // emitted to the runner with a new monitor event
        void managerMonitorRunner(ManageRunner manageState); // emitted to the runner to manage the state of the runner

        // Singals for the UI
        void sendOutput(QString output); // emitted to the screen to add output to the output area
        void setCurrentTaskLabel(QString currentTask); // emitted to the screen to change the current task label
        void setCurrentItemLabel(QString currentItem); // emitted to the screen to change the current item label
        void setSearchAreaImage(QPixmap image); // emitted to the screen to change the search area image
        void setItemAreaImage(QPixmap image); // emitted to the screen to change the item area image
        void workFinished();

    public slots:
        void manageWorker(ManageRunner manageState); // slot for managing the state of the worker
        void newMonitorEvent(MonitorEvent *evnt); // slot for when a monitor event is recieved
        void newTaskRequest(TaskRequest* newReq); // slot for when a new task set is recieved

};

#endif // WORKER_HPP
