#ifndef DATAOBJECTS_HPP
#define DATAOBJECTS_HPP

#include <QString>
#include <QList>
#include <QPixmap>
#include <QMap>
#include <QMetaType>

#include "Items/item.hpp"
#include "Imaging/gameImage.hpp"
#include "Actions/action.hpp"
#include "Monitors/monitorevent.hpp"
#include "Monitors/monitorrequest.hpp"


//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
struct StateObj
{
    StateObj(){};
    StateObj(std::shared_ptr<QString> i)
    {
        state = i;
    }

    std::shared_ptr<QString> state;

    bool operator==(const QString other) const
    {
        return (*state == other);
    }

    void setState(QString newState)
    {
        *state = newState;
    }
};

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
struct MonitorSet
{
        MonitorSet(MonitorRequest *r, MonitorEvent *e, int m)
        {
            request=r;
            event=e;
            id=m;
        }
        MonitorSet(const MonitorSet &other)
        {
            this->request =  other.request;
            this->event = other.event;
            this->id = other.id;
        }
        MonitorSet(){};


        MonitorRequest *request;
        MonitorEvent *event;
        int id = 0;
};

//--------------------------------------------------------------------------------------------------------
// Made up of single actions
//--------------------------------------------------------------------------------------------------------
struct ActionSet
{
        ActionSet(){};
        ActionSet(QList<Action*> i, QString m, int p){tasks=i; name=m; id=p;}

        QList<Action*> tasks;
        QString name;
        int id = 0;
};

//--------------------------------------------------------------------------------------------------------
// Made up of ActionSets.  The highest level of the json file.
//--------------------------------------------------------------------------------------------------------
struct TaskSet
{
        TaskSet(){};
        TaskSet(QList<ActionSet*> i, QString m, int p){actionSets=i; name=m; type=p;}

        QList<ActionSet*> actionSets;
        QString name;
        int type;
};

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
struct TaskResult
{
        TaskResult(QString t, QString a, int at, int ai, std::shared_ptr<void> r)
        {
            taskSetName = t;
            actionSetName = a;
            actionType = at;
            actionInfo = ai;
            result = r;
        }

        QString taskSetName;
        QString actionSetName;
        int actionType;
        int actionInfo;
        std::shared_ptr<void> result;
};

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
struct LifeSkillSet
{
        LifeSkillSet(){};
        LifeSkillSet(const LifeSkillSet &other)
        {
            this->monitorSets = other.monitorSets;
            this->taskSet = other.taskSet;
            this->id = other.id;
        }

        // Key is the Name value in the json file.
        QMap<QString, MonitorSet*> monitorSets;
        QMap<QString, QString> nextSet;
        TaskSet* taskSet;
        int id = 0;
};

//--------------------------------------------------------------------------------------------------------
// Links an Item Object to a TaskSet
//
//  workType = the name of the lifeskill being requested
//  items = strings of the boxes that are checked on the UI for the given lifeskill
//--------------------------------------------------------------------------------------------------------
struct TaskRequest
{
        TaskRequest(){};
        //TaskRequest(QList<Item*> itemObjects, LifeSkillSet* tasks, QString workType)
        TaskRequest(QString workType, QList<QString> itemObjects)
        {
            this->items=itemObjects;
            //this->requestSet=tasks;
            this->workType=workType;
        }

        QList<QString> items;
        //LifeSkillSet* requestSet;
        QString workType;
};

//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
struct ManageRunner
{
        ManageRunner(QString t, bool s)
        {
            type = t;
            state = s;
        }

        QString type;
        bool state;
};


//--------------------------------------------------------------------------------------------------------
// Used in the Worker thread. Item may not be needed inside of this structure, in fact a QList<TaskSet*>
// variable type might work better. but for now its there.
// One idea could be to use the item object inside of it to display in the UI which item is being
// worked on.
//--------------------------------------------------------------------------------------------------------

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//! NOTE: This might be able to be reeplaced with just the transaction
//! class directly.  Maybe move the TaskSet*, QString name, and Pixmap
//! as members of the Transaction class.
//! !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
/*struct WorkerSet
{
    WorkerSet(){};
    WorkerSet(Item* i, TaskSet* t)
    {
        item=i;
        taskSet=t;
    }
    WorkerSet(Transaction* i, TaskSet* t)
    {
        workItem = i;
        taskSet = t;
    }

    WorkerSet(Transaction* i, TaskSet* t, QString name, QPixmap img)
    {
        workItem = i;
        taskSet = t;
        currentItem = name;
        itemImage = img;
    }

    TaskSet* taskSet;
    Transaction* workItem;

    QString currentItem;
    QPixmap itemImage;

    //TaskSet* taskSet;
    // should make this a template
    //Item* item;
};*/





//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//              ENUMERATORS
//
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
// Corresponds to "actionInfo" key in json
// Used to tell the bot what exactly the action is doing
enum ACTION_INFO
{
    AI_PROCESSING_ITEM,
    AI_BARTERING_ITEM,
    AI_IMAGE_ITEM,
    AI_INPUT_ITEM,
    AI_CONDITIONAL,
    AI_ACTION_OBJ
};

// Corresponds to "SetType" for Task Sets in json
enum TASK_SET_TYPE{
    TST_PROCESSING,
    TST_BARTERING,
    TST_GATHERING,
    TST_MISC
};

enum RESULT_USE{
    RU_TOP_LEFT,
    RU_CLICK_POINT,
    RU_CHECK_EXIST,
    RU_IMAGE_SEARCH
};

enum RESULT_TYPE{
    RT_POINT_RESULT,
    RT_RECT_RESULT,
    RT_INT_RESULT,
    RT_BOOLEAN_RESULT,
    RT_STRING_RESULT
};

// Corresponds to "actionType" for Tasks in json
enum ACTION_TYPE{
    AT_CHECK_IMAGE,
    AT_FIND_IMAGE,
    AT_FIND_IMAGE_CLICK,
    AT_WAIT_MONITOR,
    AT_PUSH_BUTTON,
    AT_PUSH_HOLD_BUTTON,
    AT_RELEASE_BUTTON,
    AT_PRESS_AND_RELEASE_BUTTON,
    AT_MOVE_MOUSE,
    AT_CLICK,
    AT_CLICK_AND_HOLD,
    AT_RELEASE,
    AT_MOVE_MOUSE_CLICK,
    AT_SCROLL,
    AT_LOOP,
    AT_CONDITIONAL
};

enum PROC_MATERIAL
{
    PM_SINGLE_DOUBLE,
    PM_SINGLE_SINGLE,
    PM_DOUBLE_SINGLE,
    PM_DOUBLE_DOUBLE
};

enum BARTER_ITEM_STATUS
{
    BIS_INCOMING,
    BIS_OUTGOING
};

enum BARTER_ITEM
{
    BI_WHITE,
    BI_GREEN,
    BI_BLUE,
    BI_YELLOW,
    BI_ORANGE
};

enum RUNNER_STATE
{
    START,
    STOP,
    PAUSE,
    RESUME
};

enum MONITOR_EVENT_TYPE
{
    MET_NEXT_TASK_SET,
    MET_NEXT_TASK,
    MET_NEXT_ACTION,
    MET_NEXT_ACTION_SET,
    MET_NEXT_MONITOR,
    MET_LOOP_TASK_SET,
    MET_MONITOR_TRUE,
    MET_MONITOR_FALSE,
    MET_PAUSE_RUNNER,
    MET_STOP_RUNNER
};


Q_DECLARE_METATYPE(MonitorSet);
Q_DECLARE_METATYPE(TaskSet);

#endif // DATAOBJECTS_HPP
