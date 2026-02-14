#include "monitoraction.hpp"

MonitorAction::MonitorAction(int type, int info, QString monitorEventName) :
    Action(type, info)
{
    this->monitorEventName = monitorEventName;
}

//-----------------------------------------------------------------------------------------
MonitorAction::MonitorAction(const MonitorAction &other) :
    Action(other)
{
    this->monitorEventName = other.monitorEventName;
}

//-----------------------------------------------------------------------------------------
void MonitorAction::init(Json::Value actn)
{
    this->actionType = actn["actionType"].asInt();
    this->actionInfo = actn["actionInfo"].asInt();
    this->monitorEventName = QString::fromStdString(actn["monitorName"].asString());
}

//-----------------------------------------------------------------------------------------
void MonitorAction::displayInfo()
{
 //   qDebug() << "Monitor Action: " << monitorEventName;
    qDebug() << "-------- Monitor Action ----------";
 qDebug() << "Monitor Event Name: " << monitorEventName;
}

//-----------------------------------------------------------------------------------------
void MonitorAction::setState(StateObj waiting)
{
    this->keepWaiting = waiting;
}

//-----------------------------------------------------------------------------------------
QString MonitorAction::getMonitorEventName()
{
    return this->monitorEventName;
}

//-----------------------------------------------------------------------------------------
void MonitorAction::execute()
{
    while(this->keepWaiting == "CONT")
    {
        Sleep(50);
    }

}
