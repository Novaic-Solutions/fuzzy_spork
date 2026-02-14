#include "mouseaction.hpp"

MouseAction::MouseAction(int aType, int aInfo)
    : Action(aType, aInfo)
{
    delay = 0;
    scrolls = 0;
    clicks = 0;
    button = "left";
    mouse = MouseFunctions();
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
MouseAction::MouseAction(int aType, int aInfo, int aDelay, int aScrolls, int aClicks, QString aButton)
    : Action(aType, aInfo)
{
    delay = aDelay;
    scrolls = aScrolls;
    clicks = aClicks;
    button = aButton;
    mouse = MouseFunctions();
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
MouseAction::MouseAction(const MouseAction &other)
    : Action(other)
{
    this->delay = other.delay;
    this->scrolls = other.scrolls;
    this->clicks = other.clicks;
    this->button = other.button;
    this->mouse = MouseFunctions();
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void MouseAction::execute()
{
    if(actionType == AT_MOVE_MOUSE)
    {
        mouse.moveMouse(mousePos);
        Sleep(delay);
    }
    else if(actionType == AT_CLICK)
    {
        mouse.click(button, mousePos, clicks);
        Sleep(delay);
    }
    else if(actionType == AT_CLICK_AND_HOLD)
    {
        mouse.mouseEvent(button, mousePos, clicks, 1);
        Sleep(delay);
    }
    else if(actionType == AT_RELEASE)
    {
        mouse.mouseEvent(button, mousePos, clicks, 2);
        Sleep(delay);
    }
    else if(actionType == AT_MOVE_MOUSE_CLICK)
    {
        mouse.click(button, mousePos, clicks);
        Sleep(delay);
    }
    else if(actionType == AT_SCROLL)
    {
        mouse.mouseEvent("scroll", mouse.getMousePos(), clicks, 3);
    }
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void MouseAction::displayInfo()
{
    qDebug() << "Mouse Action";
    qDebug() << "Delay: " << delay;
    qDebug() << "Scrolls: " << scrolls;
    qDebug() << "Clicks: " << clicks;
    qDebug() << "Button: " << button;
    qDebug() << "Mouse Pos: " << mousePos.x << ", " << mousePos.y;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void MouseAction::init(Json::Value actn)
{
    if(actn.isMember("delay"))
    {
        this->delay = actn["delay"].asInt();
    }
    if(actn.isMember("scrolls"))
    {
        this->scrolls = actn["scrolls"].asInt();
    }
    if(actn.isMember("clicks"))
    {
        this->clicks = actn["clicks"].asInt();
    }
    if(actn.isMember("button"))
    {
        this->button = QString::fromStdString(actn["button"].asString());
    }
    if(actn.isMember("coords"))
    {
        this->mousePos.x = actn["coords"][0].asInt();
        this->mousePos.y = actn["coords"][1].asInt();
    }
}
