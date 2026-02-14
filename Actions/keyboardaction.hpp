#ifndef KEYBOARDACTION_HPP
#define KEYBOARDACTION_HPP

#include "DataObjects.hpp"
#include "Actions/action.hpp"
#include "Inputs/keyboard.hpp"


class KeyboardAction : public Action
{
    private:
        KeyboardFunctions keyboard;
        QString key;
        int delay;

    public:
        KeyboardAction(const KeyboardAction &other);
        KeyboardAction(int aType, int aInfo);
        KeyboardAction(int aType, int aInfo, QString aKey, int aDelay);

        QString getKey();
        int getDelay();

        void execute() override;
        void displayInfo() override;
        void init(Json::Value actn) override;
};

#endif // KEYBOARDACTION_HPP
