#include "conditionalaction.hpp"


ConditionalAction::ConditionalAction(int type,int info) : Action(type,info)
{
    this->actionItem = nullptr;
}

//---------------------------------------------------------------------------------------------
ConditionalAction::ConditionalAction(const ConditionalAction &other) : Action(other)
{
    this->checkType = other.checkType;
    this->name = other.name;
    this->checks = other.checks;
    this->oper = other.oper;

    if(other.actionItem!=nullptr)
    {
        this->actionItem = other.actionItem;
    }

    // Copy the action objects
    for(auto const& act : other.actionObjs)
    {
        // Image Actions
        if(act->getType() <= 2)
        {
            ImageAction* imgTmp = dynamic_cast<ImageAction*>(act);
            Action* newAct = new ImageAction(*imgTmp);
            this->actionObjs.push_back(newAct);
        }

        // Keyboard Actions
        else if(act->getType() >= 4 && act->getType() <= 7)
        {
            KeyboardAction* keyTmp = dynamic_cast<KeyboardAction*>(act);
            Action* newAct = new KeyboardAction(*keyTmp);
            this->actionObjs.push_back(newAct);
        }

        // Mouse Actions
        else if(act->getType() >=8 && act->getType() <=13)
        {
            MouseAction* mouseTmp = dynamic_cast<MouseAction*>(act);
            Action* newAct = new MouseAction(*mouseTmp);
            this->actionObjs.push_back(newAct);
        }
    }
    this->actionObjs = other.actionObjs;
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------
ConditionalAction::~ConditionalAction()
{
    for(auto const& act : this->actionObjs)
    {
        delete act;
    }
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------
void ConditionalAction::setItem(Item* actionItem)
{
    this->actionItem = actionItem;
}

//---------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------
void ConditionalAction::init(Json::Value actn)
{
    this->checkType = QString::fromStdString(actn["condition"]["checkType"].asString());
    this->name = QString::fromStdString(actn["condition"]["name"].asString());
    this->oper = QString::fromStdString(actn["condition"].get("operator","").asString());


    //-----------------------------------------------------
    // NOTE: There may be a way of performing different
    // check types instead of just enuymerators.
    // But for now only enumerator comparisons
    // are supported.
    //
    // In order to support multiple types for checks,
    // making this->checks into a template will probably
    // be the best way of handling it.
    //-----------------------------------------------------

    for(auto const& chk : actn["condition"]["check"])
    {
        this->checks.push_back(chk.asInt());
    }
}

//---------------------------------------------------------------------------------------------
//	Executes this action
//---------------------------------------------------------------------------------------------
void ConditionalAction::execute()
{
    // Need to design these action classes so that they have an item they are
    // performing their actions against.
    // ex: Zinc_Ore


    //--------------------------------------------
    // If the comparison fails, dont execute
    //--------------------------------------------
    if(!compare())
        return;


    //------------------------------------------------------
    // Loop over the action objects stored in the
    // vector and pass in the item point and execute
    // them.
    //------------------------------------------------------
    for(auto const& act : this->actionObjs)
    {
        qDebug() << "---------- Executing Conditional Actions -------------";
        act->displayInfo();

        act->execute();
    }
}


//---------------------------------------------------------------------------------------------
//	Performs the comparison described by the JSON
//---------------------------------------------------------------------------------------------
bool ConditionalAction::compare()
{
    bool result = false;
    int count = 0;
    vector<bool> results;

    //-----------------------------------
    //	PROCESSING
    //-----------------------------------
    if(this->actionItem->getType()=="Processing")
    {
        ProcItem* pItem = dynamic_cast<ProcItem*>(actionItem);

        //cout << "Procesing Comparison   checkType->" << this->checkType.toStdString() << endl;
        //-----------------------------------
        //	Enumerator
        //-----------------------------------
        if(this->checkType=="enum")
        {
            for(auto const& chk : this->checks)
            {
                //cout << "Checking  -- " << chk << " --   with    -- " << pItem->getProcMaterial() << " -- " << endl;
                if(chk==pItem->getProcMaterial())
                {
                    //cout << "True" << endl;
                    results.push_back(true);
                }
                else
                {
                    //cout << "False" << endl;
                    results.push_back(false);
                }
            }
        }
    }
    //-----------------------------------
    //	BARTERING
    //-----------------------------------
    else if(actionItem->getType()=="Bartering")
    {
        BarterItem* bItem = dynamic_cast<BarterItem*>(actionItem);
    }


    //-----------------------------------
    //	Check results
    //-----------------------------------
    for(bool check : results)
    {
        if(this->oper=="or")
        {
            //cout << "Or check." << endl;
            if(check)
            {
                //cout << "True" << endl;
                result = true;
            }
        }
        if(this->oper=="and")
        {
            if(check)
            {
                count++;
            }
        }
    }

    //-----------------------------------------
    // And requires all comparisons to match
    //-----------------------------------------
    int sz = results.size();

    if(this->oper=="and")
    {
        if(sz==count)
        {
            result=true;
        }
    }
    return result;
}

//---------------------------------------------------------------------------------------------
//	Place a new action pointer at the back of the actionObjs vector
//---------------------------------------------------------------------------------------------
void ConditionalAction::addAction(Action* actn)
{
    this->actionObjs.append(actn);
}

//---------------------------------------------------------------------------------------------
// Return the QVector of Actions
//---------------------------------------------------------------------------------------------
QList<Action*> ConditionalAction::getActions()
{
    return this->actionObjs;
}

//---------------------------------------------------------------------------------------------
//	Print out the contents of the object
//---------------------------------------------------------------------------------------------
void ConditionalAction::displayInfo()
{
    qDebug() << "===== Conditional Action =====";
    qDebug() << "type -> " << this->getType();
    qDebug() << "info -> " << this->getInfo();
    qDebug() << "checkType -> " << this->checkType;
    qDebug() << "name -> " << this->name;
    qDebug() << "operator -> " << this->oper;


    for(int c : this->checks)
    {
        qDebug() << "\tc-> " << c;
    }

    for(Action* c : this->actionObjs)
    {
        auto actn = dynamic_cast<Action*>(c);
        actn->displayInfo();
    }

}
