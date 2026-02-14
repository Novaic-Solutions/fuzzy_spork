#include <Inputs/mouse.hpp>

MouseFunctions::MouseFunctions()
{
    this->mouseEvents.insert("left_down", MOUSEEVENTF_LEFTDOWN);
    this->mouseEvents.insert("left_up", MOUSEEVENTF_LEFTUP);
    this->mouseEvents.insert("right_down", MOUSEEVENTF_RIGHTDOWN);
    this->mouseEvents.insert("right_up", MOUSEEVENTF_RIGHTUP);
    this->mouseEvents.insert("scroll", MOUSEEVENTF_WHEEL);

    this->screenSize.left = 0L;
    this->screenSize.top = 0L;
    this->screenSize.right = GetSystemMetrics(SM_CXSCREEN);
    this->screenSize.bottom = GetSystemMetrics(SM_CYSCREEN);
}

//--------------------------------------------------------------------------------------------------------
POINT MouseFunctions::getMousePos()
{
    POINT curPos;
    POINT * mousePos = &curPos;
    GetCursorPos(mousePos);
    return curPos;
}

//--------------------------------------------------------------------------------------------------------
void MouseFunctions::click(QString type, POINT pos, int clicks)
{
    DWORD eventOne, eventTwo;
    DWORD eventX = 65536 * pos.x / this->screenSize.right + 1;
    DWORD eventY = 65536 * pos.y / this->screenSize.bottom + 1;


    if(type == "left")
    {
        eventOne = this->mouseEvents["left_down"];
        Sleep(50);
        eventTwo = this->mouseEvents["left_up"];
        Sleep(50);
    }
    else if(type == "right")
    {
        eventOne = this->mouseEvents["right_down"];
        Sleep(50);
        eventTwo = this->mouseEvents["right_up"];
        Sleep(50);
    }

    this->moveMouse(pos);
    // TODO: remove the default sleep times here and have them sent in as params.
    Sleep(250);

    for(int i=0; i < clicks; i++)
    {
        mouse_event(eventOne,eventX,eventY,1,0);
        Sleep(500);
        mouse_event(eventTwo,eventX,eventY,1,0);
    }

}

//--------------------------------------------------------------------------------------------------------
void MouseFunctions::mouseEvent(QString type, POINT pos, int clicks, int eventType)
{
    DWORD eventOne;

    if(type == "left")
    {
        if(eventType == 1)
        {
            eventOne = this->mouseEvents["left_down"];
        }
        else
        {
            eventOne = this->mouseEvents["left_up"];
        }
    }
    else if(type == "right")
    {
        if(eventType == 1)
        {
            eventOne = this->mouseEvents["right_down"];
        }
        else
        {
            eventOne = this->mouseEvents["right_up"];
        }
    }
    else
    {
        eventOne = this->mouseEvents["scroll"];
    }

    this->moveMouse(pos);
    DWORD eventX = 65536 * pos.x / this->screenSize.right + 1;
    DWORD eventY = 65536 * pos.y / this->screenSize.bottom + 1;
    mouse_event(eventOne,eventX,eventY,clicks,0);
}

//--------------------------------------------------------------------------------------------------------
void MouseFunctions::moveMouse(int x, int y)
{
    SetCursorPos(x,y);
}

//--------------------------------------------------------------------------------------------------------
void MouseFunctions::moveMouse(POINT coord)
{
    SetCursorPos(coord.x, coord.y);
}
