#ifndef MONITORACTION_HPP
#define MONITORACTION_HPP

#include "Actions/action.hpp"
#include "DataObjects.hpp"


class MonitorAction : public Action
{
    private:
        QString monitorEventName;
        StateObj keepWaiting;

    public:
        MonitorAction(int type, int info, QString monitorEventName);
        MonitorAction(const MonitorAction &other);

        QString getMonitorEventName();
        void setState(StateObj waiting);

        void init(Json::Value actn) override;
        void displayInfo() override;
        void execute() override;
};

#endif // MONITORACTION_HPP
