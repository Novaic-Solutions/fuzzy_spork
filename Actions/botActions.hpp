#ifndef BOTACTIONS_HPP
#define BOTACTIONS_HPP

#include <QObject>


class BotAction
{
    private:
        const QString actionType;


    public:
        BotAction(QString aType):actionType(aType) {};

        virtual void startAction()=0;
        virtual void stopAction()=0;
        virtual ~BotAction() {};

        QString getActionType(){return actionType;};
};

/*
 * each action object should be a single run through for a type
 *
 * so bartering is after it sorts through all the items and shit
 *  it starts to run to the wharf manager and ends once it returns to ilya
 *
 *  processing will be one action for each material and material type
 *
 *
 *
 *  sub actions for most actions:
 *  find image
 *  find image and click
 *  wait for image
 *  press button
 *  press buttons
 *
 */
#endif // BOTACTIONS_HPP
