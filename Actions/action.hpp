#ifndef ACTION_HPP
#define ACTION_HPP


#include "json/value.h"
#include "Items/item.hpp"
#include "Items/procitem.hpp"


class Action
{
    protected:
        int actionType;
        int actionInfo;

    public:
        int getType();
        int getInfo();

        virtual void init(Json::Value actn)=0;
        virtual void displayInfo()=0;
        virtual void execute()=0;

        Action(int type, int info);
        Action(const Action &other); // copy constructor
        virtual ~Action(){};
};


#endif // ACTION_HPP
