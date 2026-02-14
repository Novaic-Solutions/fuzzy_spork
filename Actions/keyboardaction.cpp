#include "keyboardaction.hpp"

KeyboardAction::KeyboardAction(int aType, int aInfo)
    : Action(aType, aInfo)
{
    keyboard = KeyboardFunctions();
    key = "";
    delay = 0;
}

//---------------------------------------------------------------------------------------------
KeyboardAction::KeyboardAction(int aType, int aInfo, QString aKey, int aDelay)
    : Action(aType, aInfo)
{
    keyboard = KeyboardFunctions();
    key = aKey;
    delay = aDelay;
}

//---------------------------------------------------------------------------------------------
KeyboardAction::KeyboardAction(const KeyboardAction &other)
    : Action(other)
{
    this->key = other.key;
    this->delay = other.delay;
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------
void KeyboardAction::execute()
{
    if(actionType==AT_PUSH_BUTTON)
    {
        keyboard.pressKey(key);
        Sleep(delay);
        keyboard.releaseKey(key);
    }
    else if(actionType==AT_PUSH_HOLD_BUTTON)
    {
        keyboard.pressKey(key);
    }
    else if(actionType==AT_RELEASE_BUTTON)
    {
        Sleep(delay);
        keyboard.releaseKey(key);
    }
    else if(actionType==AT_PRESS_AND_RELEASE_BUTTON)
    {
        keyboard.pressReleaseKey(key, delay);
    }

    Sleep(250);
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------
void KeyboardAction::displayInfo()
{
    qDebug() <<  "----------------- Keyboard Action ---------------";
    qDebug() << "Key: " << key;
    qDebug() << "Delay: " << delay;
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------
void KeyboardAction::init(Json::Value actn)
{

    if(actn.isMember("delay"))
    {
        this->delay = actn["delay"].asInt();
    }
    if(actn.isMember("button"))
    {
        this->key = QString::fromStdString(actn["button"].asString());
    }
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------v
QString KeyboardAction::getKey()
{
    return this->key;
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------
int KeyboardAction::getDelay()
{
    return this->delay;
}
