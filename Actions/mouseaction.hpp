#ifndef MOUSEACTION_HPP
#define MOUSEACTION_HPP

#include "Actions/action.hpp"
#include "DataObjects.hpp"
#include "Inputs/mouse.hpp"

class MouseAction : public Action
{
    private:
        POINT mousePos;
        int delay;
        int scrolls;
        int clicks;
        QString button;
        MouseFunctions mouse;

    public:
        MouseAction(const MouseAction &other);
        MouseAction(int aType, int aInfo);
        MouseAction(int aType, int aInfo, int aDelay, int aScrolls, int aClicks, QString aButton);

        void execute() override;
        void displayInfo() override;
        void init(Json::Value actn) override;
};

#endif // MOUSEACTION_HPP
