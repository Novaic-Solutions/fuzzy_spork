#include "Lifeskills/Processing/processingAction.hpp"
#include "ActionQueue/actionQueue.hpp"

ProcessAction::ProcessAction(Processing *procFuncs, bool comboMaterial, int flag, GameImage matStoreOne, GameImage matStoreTwo, GameImage matInvOne, GameImage matInvTwo)
{
    this->procFunctions = procFuncs;
    this->comboMaterial = comboMaterial;
    this->flag = flag;
    this->materialStorage_one = matStoreOne;
    this->materialStorage_two = matStoreTwo;
    this->materialInventory_one = matInvOne;
    this->materialInventory_two = matInvTwo;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888

void ProcessAction::startAction()
{
    cout << "Start action for --> " << this->materialInventory_one.getImageName() << endl;
    cout << "Flag -> " << this->flag << endl;
    //this->procFunctions->accessStorage();
    this->procFunctions->beginProcessing(this->flag,this->materialStorage_one, this->materialStorage_two, this->materialInventory_one, this->materialInventory_two);
    cout << "Leaving start action" << endl;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888

void ProcessAction::stopAction()
{

}
