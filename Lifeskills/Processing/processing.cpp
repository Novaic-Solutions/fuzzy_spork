#include <Lifeskills/Processing/processing.hpp>

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::populateUiImages()
{
    this->uiOutput->setCurrentTask("Populating Ui Images");

    this->uiImages["processing_button"] = GameImage(this->botConfig->getLocation("processing_button"),
                                                        this->botConfig->getImagesLocation() +"Processing_Button.png",
                                                        0.05);
    this->uiImages["overweight_icon"] = GameImage(this->botConfig->getLocation("overweight_icon"),
                                                        this->botConfig->getImagesLocation() +"overweight_icon.png",
                                                        0.05);
    this->uiImages["mass_proc_button"] = GameImage(this->botConfig->getLocation("mass_proc_button"),
                                                            this->botConfig->getImagesLocation() +"mass_proc_button.png",
                                                            0.05);
    this->uiImages["proccessing_bar_G"] = GameImage(this->botConfig->getLocation("progress_bar"),
                                                                this->botConfig->getImagesLocation() +"proccessing_bar_g.png",
                                                                0.05);
    this->uiImages["processing_bar_oneper"] = GameImage(this->botConfig->getLocation("progress_bar"),
                                                                this->botConfig->getImagesLocation() +"processing_bar_oneper.png",
                                                                0.05);
    this->uiImages["processing_bar"] = GameImage(this->botConfig->getLocation("progress_bar"),
                                                                this->botConfig->getImagesLocation() +"proccessing_bar.png",
                                                                0.05);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::accessStorage()
{
    this->uiOutput->setCurrentTask("Access Storage");
    this->keybd.pressReleaseKey('r',500);
    Sleep(2000);
    this->keybd.pressReleaseKey('2',500);
    Sleep(2000);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::processingWaitLoop()
{
    /*
     * loop until processing_bar_G is found
     *
     * loop until processing_bar_oneper is found
     *
     * loop until processing_bar is not found
     */
    bool processingBarG = false;
    bool processingBarOnePercent = false;
    bool processingBar = true;
    bool skip = false;
    int barChecks = 0;
    Sleep(2000);

    this->uiOutput->setCurrentTask("Waiting for Green Bar");
    do
    {
        processingBarG = this->imgSearch.checkImage(this->uiImages["proccessing_bar_G"]);
        Sleep(2000);
        barChecks++;
        if(barChecks >= 10)
        {
            skip=true;
            break;
        }
    }
    while(!processingBarG);


    this->uiOutput->setCurrentTask("Waiting for %1 Bar");
    do
    {
        if(skip)
            break;

        processingBarOnePercent = this->imgSearch.checkImage(this->uiImages["processing_bar_oneper"]);
        Sleep(2000);
    }
    while(!processingBarOnePercent);

    this->uiOutput->setCurrentTask("Waiting for Bar to disappear");
    do
    {
        if(skip)
            break;
        processingBar = this->imgSearch.checkImage(this->uiImages["processing_bar"]);
        Sleep(2000);
    }
    while(processingBar);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::setProcessingType(string type)
{
    this->processingType = type;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::beginProcessing(int flags, GameImage matStoreOne, GameImage matStoreTwo, GameImage matInvOne, GameImage matInvTwo)
{
    cout << "SINGLE DOUBLE / DOUBLE SINGLE" << endl;

    this->uiOutput->setCurrentItem(matStoreOne.getItemName());

    bool CONTINUE_PROCESSING=true;

    //this->accessStorage();

    while(CONTINUE_PROCESSING)
    {
        Sleep(1000);
        this->clickImage(this->uiImages["processing_button"], "left_down", 500, false );
        this->uiOutput->setCurrentTask("Staging");

        if(flags==SINGLE_DOUBLE || flags==SINGLE_SINGLE)
        {
            if(!matStoreOne.getInitStatus())
            {
                return;
            }
            this->clickImage(matStoreOne, "right_down", 500, true);
        }

        else
        {
            if(!matStoreOne.getInitStatus() || !matStoreTwo.getInitStatus())
            {
                return;
            }
            this->clickImage(matStoreOne, "right_down", 500, true);
            Sleep(1000);
            this->clickImage(matStoreTwo, "right_down", 500, true);
        }

        this->clickImage(this->uiImages["mass_proc_button"], "left_down", 500, false);

        //8888888888888888888888888888888888888888888888888888888888888
        // Wait loop
        //8888888888888888888888888888888888888888888888888888888888888
        this->processingWaitLoop();

        if(!this->checkOverweight())
        {
            CONTINUE_PROCESSING=false;
        }

        this->accessStorage();

        if(flags==SINGLE_DOUBLE || flags==DOUBLE_DOUBLE)
        {
            this->stashInventoryItems(matInvOne);
            Sleep(1000);
            this->keybd.pressReleaseKey("escape", 500);
            Sleep(1000);
            this->keybd.pressReleaseKey('2', 500);
            Sleep(1000);
            this->stashInventoryItems(matInvTwo);
            Sleep(1000);
        }
        else
        {
            this->stashInventoryItems(matInvOne);
            Sleep(1000);
        }
    }

    /*this->keybd.pressReleaseKey("escape", 500);
    Sleep(1000);
    this->keybd.pressReleaseKey("escape", 500);
    Sleep(1000);*/
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::addComboMaterialUiImage(string comboMat)
{
    if(comboMat.find("Coal") != string::npos || comboMat.find("Shard") != string::npos)
    {
        if(!this->uiImages.count(comboMat))
        {
            // This should add the coal and metal shards to the stack along with the storage area as the RECT
            this->uiImages[comboMat] = GameImage(this->botConfig->getLocation("storage_area"), this->botConfig->getImagesLocation() + comboMat+".png", 0.008);
        }
    }
    else
    {
        // Should add the end material, so steel or brass or w/e to the inventory area
        this->uiImages["Inv_"+comboMat] = GameImage(this->botConfig->getLocation("inventory_area"), this->botConfig->getImagesLocation() + "Inv_"+comboMat+".png", 0.008);
    }
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::addMaterialUiImage(string imgName)
{
    // counter intuitive, but in this case FALSE means it found the substring
    if (imgName.find("Timber") != string::npos || imgName.find("Ore") != string::npos)
    {
        if(!this->uiImages.count(imgName))
        {
            this->uiImages[imgName] = GameImage(this->botConfig->getLocation("storage_area"), this->botConfig->getImagesLocation() + imgName+".png", 0.008);
        }
    }
    if(!this->uiImages.count(imgName))
    {
        if(imgName.find("Ingot") != string::npos || imgName.find("Plywood") != string::npos)
        {
            this->uiImages["Inv_"+imgName] = GameImage(this->botConfig->getLocation("inventory_area"), this->botConfig->getImagesLocation() + "Inv_"+imgName+".png", 0.008);
        }
        else
        {
            this->uiImages[imgName] = GameImage(this->botConfig->getLocation("storage_area"), this->botConfig->getImagesLocation() + imgName+".png", 0.008);
            this->uiImages["Inv_"+imgName] = GameImage(this->botConfig->getLocation("inventory_area"), this->botConfig->getImagesLocation() + "Inv_"+imgName+".png", 0.008);
        }
    }
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Processing::stashInventoryItems(GameImage img)
{
    //  Set current task label text
    this->uiOutput->setCurrentTask("Stashing Items");

    this->clickImage(img, "right_down", 1000, true);
    Sleep(1000);
    this->keybd.pressReleaseKey('f',500);
    Sleep(1000);
    this->keybd.pressReleaseKey("enter",500);
    Sleep(1000);
    this->mouse.moveMouse(50,50);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
bool Processing::checkOverweight()
{
    //  Set current task label text
    this->uiOutput->setCurrentTask("Checking Overweight");

    bool overweight = false;
    for(int i=0; i<5 ; i++)
    {
        overweight = this->imgSearch.checkImage(this->uiImages["overweight_icon"]);
        if(overweight)
        {
            // Set current task label text
            this->uiOutput->setCurrentTask("OVERWEIGHT");
            break;
        }
        Sleep(1000);
    }
    return overweight;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
string Processing::getImageName(string material, string type)
{
    string actualName;

    if(type=="plank")
    {
        actualName = material + "_timber";
    }
    if(type=="plywood")
    {
        actualName = material + "_plank";
    }
    if(type=="shard")
    {
        actualName = material + "_ore";
    }
    if(type=="ingot")
    {
        actualName = material + "_shard";
    }

    return actualName;
}

