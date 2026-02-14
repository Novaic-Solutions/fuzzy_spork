#ifndef CONDITIONALACTION_HPP
#define CONDITIONALACTION_HPP


#include "json/value.h"
#include "json/reader.h"
#include "Actions/action.hpp"
#include "Actions/imageaction.hpp"
#include "Actions/mouseaction.hpp"
#include "Actions/keyboardaction.hpp"
#include "Items/item.hpp"
#include "Items/procitem.hpp"
#include "Items/barteritem.hpp"
#include "DataObjects.hpp"


class ConditionalAction : public Action
{
    private:
        QString checkType;
        QString name;
        QList<int> checks;
        QString oper;
        QList<Action*> actionObjs;
        Item* actionItem;

    public:
        void init(Json::Value actn) override;
        void displayInfo() override;
        void execute() override;


        void addAction(Action* actn);
        void setItem(Item* actionItem);
        QList<Action*> getActions();
        bool compare();

        ConditionalAction(int type, int info);
        ConditionalAction(const ConditionalAction &other); // copy constructor
        ~ConditionalAction();
};

#endif // CONDITIONALACTION_HPP
