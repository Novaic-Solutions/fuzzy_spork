#include "inputaction.hpp"

//88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
//  EXECUTE ACTIONS.
//
//88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void inputAction::executeAction()
{
    switch(this->getSubType())
    {
        // KEYBOARD
        case PUSH_BUTTON:
            if(this->key.empty())
            {
                this->keybd->pressKey(this->key);
            }
            else
            {
                this->keybd->pressKey(this->charKey);
            }
            break;

        case PUSH_HOLD_BUTTON:
            if(this->key.empty())
            {
                this->keybd->pressReleaseKey(this->key,this->delay);
            }
            else
            {
                this->keybd->pressReleaseKey(this->charKey,this->delay);
            }
            break;

        case RELEASE_BUTTON:
            if(this->key.empty())
            {
                this->keybd->releaseKey(this->key);
            }
            else
            {
                this->keybd->releaseKey(this->charKey);
            }
            break;

        // MOUSE
        case MOVE_MOUSE:
            this->mouse->moveMouse(this->coords);
            break;

        case CLICK:
            this->mouse->click(this->mouseButton, this->coords, this->totalClicks);
            break;

        case CLICK_AND_HOLD:
            if(this->mouseButton == "left")
                this->mouse->mouseEvent("left_down", this->coords,1);
            else
                this->mouse->mouseEvent("right_down", this->coords,1);
            break;

        case RELEASE:
            if(this->mouseButton == "left")
                this->mouse->mouseEvent("left_up", this->coords,1);
            else
                this->mouse->mouseEvent("right_up", this->coords,1);
            break;

        case MOVE_MOUSE_CLICK:
            this->mouse->moveMouse(this->coords);
            Sleep(this->delay);
            this->mouse->click(this->mouseButton,this->coords,this->totalClicks);
            break;
        case SCROLL:
            for(int x=0; x < this->totalClicks; x++)
            {
                this->mouse->mouseEvent("scroll", this->coords, 1);
                Sleep(this->delay);
            }
            break;
    }

    /*if(this->delay != 0)
    {
        Sleep(this->delay);
    }*/
}
