#ifndef INPUTACTION_HPP
#define INPUTACTION_HPP

#include "actionobject.hpp"
//#include "DataObjects.hpp"
#include "Inputs/keyboard.hpp"
#include "Inputs/mouse.hpp"



class inputAction : public ActionObject
{
    private:
        string mouseButton;
        // use a templated constructor for strings/char for the potential keyboard presses.
        POINT coords;
        char charKey;
        string key;
        int totalClicks;
        int delay;

        MouseFunctions* mouse;
        KeyboardFunctions* keybd;

    public:
    //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //
    //  MOUSE ACTIONS.
    //
    //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        //  CLICK, CLICK_AND_MOVE, RELEASE, MOVE_MOUSE_CLICK
        inputAction(int type, int subType, string mouseButton, POINT coords, int totalClicks, int delay, MouseFunctions* mouse)
            : ActionObject(type,subType), mouseButton(mouseButton), coords(coords), totalClicks(totalClicks), delay(delay), mouse(mouse) {};
        // MOVE_MOUSE
        inputAction(int type, int subType, POINT coords, MouseFunctions* mouse)
            : ActionObject(type,subType), coords(coords), mouse(mouse) {};

    //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //
    //  KEYBOARD ACTIONS.
    //
    //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        inputAction(int type, int subType, char key, int delay, KeyboardFunctions* keybd)
            : ActionObject(type,subType), charKey(key), delay(delay), keybd(keybd) {};

        inputAction(int type, int subType, string key, int delay, KeyboardFunctions* keybd)
            : ActionObject(type,subType), key(key), delay(delay), keybd(keybd) {};

        inputAction(int type, int subType, string keyOne, char keyTwo, int delay, KeyboardFunctions* keybd)
            : ActionObject(type,subType), charKey(keyTwo), key(keyOne), delay(delay), keybd(keybd) {};

        void executeAction() override;
};

#endif // INPUTACTION_HPP
