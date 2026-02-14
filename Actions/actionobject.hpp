#ifndef ACTIONOBJECT_HPP
#define ACTIONOBJECT_HPP


#include "DataObjects.hpp"

/*
 *
 *
 * bartering is per item, starting from walking to the wharf manager
 * until getting off the boat and arriving on land.
 *
 * processing is per item per type, and will loop on each item type until
 * the overweight icon appears
 *
 */




class ActionObject
{
    protected:
        int type;
        int subType;

    public:
        ActionObject(int type, int subType) : type(type), subType(subType) {};
        virtual ~ActionObject() {};
        virtual void executeAction()=0;
        int getSubType(){return subType;};
        int getType(){return type;};
};

#endif // ACTIONOBJECT_HPP
