/*
 * Create BarterAction objects and place them on to the queue
 * for the action event loop to handle them.
 *
 * Do 1 action per set of outgoing and incoming items, pass in the bartering
 * class object pointer to each action for use.
 *
 * copy the same gist from the processing generator.
 *
 *
 * bartering action class probably needs to be cleared up and cleaned.
 * t
*/
#include "Lifeskills/Bartering/barterGen.hpp"

//88888888888888888888888888888888888888888888888888888888888888888888888888888888888
// Initialize the barter generator
//88888888888888888888888888888888888888888888888888888888888888888888888888888888888
void BarterGen::init(ActionListener *eventListener, Bartering *barterFuncs, BotSettings *conf, BarterGui *bGuiPtr, Ui_Output *uiOutput)
{
    // ActionListener is used for access to the event queue
    // and placing items on it.
    this->eventListener = eventListener;
    // This is the point to the bartering class that will
    // actually perform the automated functions
    this->barter = barterFuncs;
    // This is the pointer to the bot settings object
    this->config = conf;
    this->bGuiPtr = bGuiPtr;
    // Passes the config pointer over to the bartering class object
    this->barter->setConfig(conf);
    this->uiOutput = uiOutput;
}

//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//
// Populates the event queue with barter action items to be executed one after
// the other.
//
//888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void BarterGen::barterInit()
{
    this->uiOutput->addTaskOutput("Initializing Generator\n");

    this->bGuiPtr->openBarterMenu();

    map<string,string> foundItems;
    vector<array<BarterImage, 2>> transactions;

    for(int gradeIndex=0; gradeIndex < 4; gradeIndex++)
    {
        //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        // Check to see if the current grade index is inside of the config->barterItemTiers vector. If not, skip to the next
        //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        if ( std::find(this->config->barterItemTiers.begin(), this->config->barterItemTiers.end(), gradeIndex) == this->config->barterItemTiers.end() )
        {
            continue;
        }

        string outgoingGrade = this->bGuiPtr->getBarteringGrades()[gradeIndex];
        string incomingGrade = this->bGuiPtr->getBarteringGrades()[gradeIndex+1];

        this->bGuiPtr->accessDropdownMenu("level_choice", "level_choice_"+outgoingGrade);

        int itemsFound=0;
        while(true)
        {

            for(int x=0; x<5; x++)
            {
                //888888888888888888888888888888888888888888888888888888888888888888888888
                // loop over outgoingGrade images
                //888888888888888888888888888888888888888888888888888888888888888888888888
                bool outgoingFound = false;
                bool incomingFound = false;

                array<BarterImage,2> transaction;

                auto outGoing = this->bGuiPtr->getBarterItems()[outgoingGrade];

                for(string itemName : outGoing)
                {
                    if( foundItems.find(itemName) != foundItems.end() )
                    {
                        continue;
                    }
                    GameImage secondImage = GameImage(this->bGuiPtr->getBarterMenuItemRows(x, "second_section"),
                                                        this->bGuiPtr->getItemImage(outgoingGrade,itemName).getImageName(),
                                                        0.025);
                    // Set the image location with getStorageItem as its coming out of ilya
                    if(LifeSkill::imgSearch.checkImage(secondImage))
                    {
                        outgoingFound = true;
                        transaction[0] = BarterImage(this->bGuiPtr->getBarterMenuItemRows(x, "second_section"),
                                                        this->bGuiPtr->getStorageItem(outgoingGrade,itemName).getImageName(),
                                                        0.025,
                                                        outgoingGrade,
                                                        itemName);
                        itemsFound++;
                        break;
                    }
                }

                //888888888888888888888888888888888888888888888888888888888888888888888888
                // No sense in looping over the 3rd section
                // if nothing was found in the outgoing section
                //888888888888888888888888888888888888888888888888888888888888888888888888
                if(outgoingFound)
                {
                    auto inComing = this->bGuiPtr->getBarterItems()[incomingGrade];
                    for(string itemName : inComing)
                    {
                        GameImage thirdImage = GameImage(this->bGuiPtr->getBarterMenuItemRows(x, "third_section"),
                                                            this->bGuiPtr->getItemImage(incomingGrade,itemName).getImageName(),
                                                            0.025);
                        //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
                        // Set the image location with getShipStorageItem as its supposed to come out of the ship storage
                        //88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
                        if(LifeSkill::imgSearch.checkImage(thirdImage))
                        {
                            incomingFound = true;
                            transaction[1] = BarterImage(this->bGuiPtr->getBarterMenuItemRows(x, "third_section"),
                                                            this->bGuiPtr->getShipStorageItem(incomingGrade,itemName).getImageName(),
                                                            0.025,
                                                            incomingGrade,
                                                            itemName);
                            break;
                        }
                    }

                    //8888888888888888888888888888888888888888888888888888888888888
                    // if both are found, add it to the grade queue
                    //8888888888888888888888888888888888888888888888888888888888888
                    if(incomingFound)
                    {
                        string msg = "--- Bartering --- Adding Transaction ---\n grade: " +
                                        outgoingGrade + "\ngive: " +
                                        transaction[0].getItemName() + "\ntake: " +
                                        transaction[1].getItemName() + "\n";
                        this->uiOutput->addTaskOutput(QString::fromStdString(msg));

                        //888888888888888888888888888888888888888888888888888888888888888888888888
                        // We can add this here without checking because the outgoing loop looks
                        // to see if an item has been added, and if not then it breaks out, thus
                        // making it so outgoingFound is not true and we wont get to this spot.
                        //888888888888888888888888888888888888888888888888888888888888888888888888
                        foundItems[transaction[0].getItemName()] = transaction[1].getItemName();
                    }
                }

                //888888888888888888888888888888888888888888888888888888888888888888888888
                //  If both are found and the transaction is created with both
                //  we can place it on the queue
                //888888888888888888888888888888888888888888888888888888888888888888888888
                if(outgoingFound && incomingFound)
                {
                    transactions.push_back(transaction);
                }
            }

            Sleep(4000);
            if(itemsFound != 5 || itemsFound == 0)
            {
                break;
            }
            //88888888888888888888
            // Scroll down 5
            //88888888888888888888
            this->bGuiPtr->scrollBarterItems();
            itemsFound = 0;
        }
    }

    this->bGuiPtr->accessDropdownMenu("level_choice", "level_choice_white");
    Sleep(2000);
    LifeSkill::mouse.moveMouse(50,50);
    Sleep(1000);
    LifeSkill::keybd.pressReleaseKey("esc",500);

    //888888888888888888888888888888888
    // Push the events to the queue
    //888888888888888888888888888888888
    BarterImage bImage;

    for( array<BarterImage, 2> event : transactions )
    {
        shared_ptr<LifeSkillAction> lifeAction(new BarterAction(this->barter, bImage, event[0]));
        this->eventListener->addEvent(lifeAction);
        bImage = event[1];
    }
}
