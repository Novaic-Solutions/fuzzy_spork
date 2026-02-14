#ifndef DATACREATE_HPP
#define DATACREATE_HPP


#include <QList>
#include <QMap>
#include <QDebug>
#include "ui_mainwindow.h"
#include "Items/transaction.hpp"
#include "DataObjects.hpp"
//#include "Data/workerset.hpp"
#include "Config/configserializer.hpp"
#include "Config/actionserializer.hpp"
#include "Inputs/keyboard.hpp"
#include "Inputs/mouse.hpp"
#include "Imaging/imageSearch.hpp"
//#include "Actions/Action.hpp"
#include "Actions/ImageAction.hpp"
#include "Actions/MouseAction.hpp"
#include "Actions/KeyboardAction.hpp"
#include "Actions/ConditionalAction.hpp"
#include "Actions/monitoraction.hpp"


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE



class DataCreate
{
    private:
        ConfigSerializer *confSerializer;
        ActionSerializer *actnSerializer;
        KeyboardFunctions *keybd;
        MouseFunctions *mouse;
        ImageSearch *imgSearch;

        void populateProcActionImage(ProcItem* procItem, Action* setActn);
        void populateBarterActionImage(BarterItem* barterItem, Action* setActn);
        void populateActionsImages(Action* actn, Item* item);
        void loadAvailableBarters(QList<Transaction*> &items, QString grade);
        void createBarterTransactions(QList<Transaction*> &items, QList<QString> grade, QString workType);

    public:
        DataCreate(){};
        DataCreate(ConfigSerializer *confSerializer, ActionSerializer *actnSerializer);

        void setNextTasksetCondition(QMap<QString, QString> &nextTask, QString workType);
        void populateTaskSet(Item* items, TaskSet* tSet);

        // May need to go back and rework copyActions to accept Transactions for Bartering rather than Item*
        void copyActions(const ActionSet &from, ActionSet* to, Item* item);
        void copyMonitorSets(QMap<QString,MonitorSet*> &monSets, QMap<QString, StateObj> &monStates, QString workType);
        void populateTransactions(QList<Transaction*> &items, QList<QString> itemNames, QString workType);


        void createTransactions();
        void adjustBarterConfig();
};



#endif // DATACREATE_HPP
