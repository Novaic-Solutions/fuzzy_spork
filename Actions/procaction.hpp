#ifndef PROCACTION_HPP
#define PROCACTION_HPP

#include "actionobject.hpp"
#include "Windows.h"




class procAction : public ActionObject
{

    private:

    public:
        procAction(int type, int subtype) : ActionObject(type,subtype) {};

        void executeAction() override;
};

#endif // PROCACTION_HPP
