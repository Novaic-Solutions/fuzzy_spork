#ifndef MONITORRUNNER_HPP
#define MONITORRUNNER_HPP


#include <windows.h>
#include <QThread>
#include <QList>
#include "DataObjects.hpp"



class MonitorRunner : public QThread
{
    Q_OBJECT

    void run() override;

    private:
        QList<MonitorSet*> monSets;
        void checkMonitors();

        bool running = false;
        bool pause = false;

    public:
        MonitorRunner();
        ~MonitorRunner();


    public slots:
        void addNewMonitor(MonitorSet *req);
        void setState(ManageRunner manageState);
        void clearMonitors();

    signals:
        void monitorEvent(MonitorEvent *evnt);
        void sendOutput(QString output);
};

#endif // MONITORRUNNER_HPP
