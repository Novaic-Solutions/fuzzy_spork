#ifndef LIFESKILLACTION_HPP
#define LIFESKILLACTION_HPP


class LifeSkillAction
{
    public:
        virtual void startAction()=0;
        virtual void stopAction()=0;
        virtual ~LifeSkillAction() {};
};

#endif // LIFESKILLACTION_HPP
