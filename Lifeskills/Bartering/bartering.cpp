#include <Lifeskills/Bartering/bartering.hpp>

void Bartering::setBarterGui(BarterGui *bGuiPtr)
{
    this->bGuiPtr = bGuiPtr;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//				Functions for Initializing Bartering
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//void Bartering::initBartering(vector<array<BarterImage,2>> *transactPtr)
void Bartering::initBartering()
{
    // Takes the pointer to a vector for the transaction pairs and populates it
    // so that the generator class can use them to populate the event queue
    this->uiOutput->setCurrentTask("Initializing Bartering");

    this->CONTINUE_BARTERING=botConfig->barterOptionalChoices["Continuous"];
    this->BARTER_SELLING=botConfig->barterOptionalChoices["Sell Tier 5"];
    this->PROBLEM=false;

    // Sends the BotSettings object over to the BarterSettings class object
    this->setType("Bartering");
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
//				Functions for performing Bartering
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::loadCargo(BarterImage outgoing, BarterImage incoming)
{
    this->uiOutput->setCurrentTask("Loading Cargo");
    this->uiOutput->addTaskOutput("Loading Cargo\n");
    POINT loadCargoCoord = this->wharfInteraction("load_cargo");
    //cout << "loadCargo 1" << endl;
    Sleep(1000);
    //this->mouse.moveMouse(loadCargoCoord);
    this->mouse.click("left", loadCargoCoord, 2);
    Sleep(1000);
    this->mouse.moveMouse(50,50);
    Sleep(2000);

    // THIS IS WHERE THE SELLING OF THE T5 MATS WILL HAPPEN RATHER THAN STORING THEM

    // check if an item is coming into storage, i.e. returning from a barter
    // if so then stash it
    if(incoming.initialized)
    {
        if(incoming.getItemGrade()=="Orange" && this->BARTER_SELLING)
        {
            this->uiOutput->addTaskOutput("Selling Tier 5 Items");
            POINT cargoWindowTopLeft = this->imgSearch.findImage(this->bGuiPtr->getUiImage("cargo_window"), false);
            RECT cargoTabArea = this->createRect(cargoWindowTopLeft.x, cargoWindowTopLeft.y, 700, 90);

            // change to inventory tab instead of storage tab
            this->clickImage(GameImage(cargoTabArea, this->bGuiPtr->getBarterImagesLoc()+"Bartering/wharf_inventory.png", 0.1), "left_down", 1000, false);
            Sleep(1000);
            // loop to place each item in inventory
            for(int x=0; x<=3; x++)
            {
                this->clickImage(this->bGuiPtr->getShipStorageItem(incoming.getItemGrade(),incoming.getItemName()), "right_down", 1000, true);
                Sleep(1000);
            }
            // change back to the storage tab
            this->clickImage(GameImage(cargoTabArea, this->bGuiPtr->getBarterImagesLoc()+"Bartering/ilya_inventory.png", 0.1), "left_down", 1000, false);
            Sleep(1000);


            // open shop window from wharf manager
            this->keybd.pressReleaseKey("esc",500);
            Sleep(500);
            this->keybd.pressReleaseKey("esc", 500);
            Sleep(500);
            this->keybd.pressReleaseKey('1',500);
            Sleep(2000);

            // set the search area of the incoming item to the shop inventory area
            POINT shopInvWindowTopLeft = this->imgSearch.findImage(this->bGuiPtr->getUiImage("ilya_shop_inventory"), false);
            RECT shopInvArea = this->createRect(shopInvWindowTopLeft.x, shopInvWindowTopLeft.y, 375, 490);
            incoming.setSearchArea(shopInvArea);

            // loop to find each item in inventory and sell it
            for(int x=0; x<=3; x++)
            {
                // find item in inventory
                // right click
                // sell
                this->clickImage(this->bGuiPtr->getShipStorageItem(incoming.getItemGrade(),incoming.getItemName()), "right_down", 1000, true);
                Sleep(2000);
            }

            // Re-open the Load Cargo window
            this->keybd.pressReleaseKey("esc",500);
            Sleep(2000);
            this->keybd.pressReleaseKey('3',500);
            Sleep(1000);
            this->mouse.click("left", loadCargoCoord, 2);
            Sleep(1000);
            this->mouse.moveMouse(50,50);
            Sleep(2000);
        }
        else
        {
            //stash the item
            this->uiOutput->addTaskOutput("Stashing Ship Items from Barter");
            //cout << "Stashing items from barter" << endl;
            this->clickImage(this->bGuiPtr->getShipStorageItem(incoming.getItemGrade(),incoming.getItemName()), "right_down", 1000, false);
            Sleep(2000);
            this->keybd.pressReleaseKey('f', 500);
            Sleep(1000);
            this->keybd.pressReleaseKey("enter",500);
            Sleep(2000);
        }
    }

    // find the item that is next on the list of shit to go out.
    // remove from storage and place into the ships cargo
    this->uiOutput->addTaskOutput("CARGO LOAD ITEM INFO");
    this->clickImage(this->bGuiPtr->getStorageItem(outgoing.getItemGrade(),outgoing.getItemName()), "right_down", 1000, true);
    Sleep(2000);
    this->keybd.pressReleaseKey(this->totalToGive(outgoing.getItemGrade()),500);
    Sleep(2500);
    this->keybd.pressReleaseKey("enter",500);
    Sleep(1000);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::ilyaActions(BarterImage outgoing, BarterImage incoming)
{
    this->uiOutput->setCurrentTask("Ilya Actions");
    Sleep(1000);
    this->accessFavoritesMenu(this->bGuiPtr->getUiImage("fav_wharf"));

    //888888888888888888888888888888888888888888888888888888
    // WALKING TO THE WHARF MANAGER
    //888888888888888888888888888888888888888888888888888888
    this->walkToWharf();

    //888888888888888888888888888888888888
    //	Opening Wharf Menu
    //888888888888888888888888888888888888
    this->keybd.pressReleaseKey('r', 500);
    Sleep(1500);
    this->keybd.pressReleaseKey('3', 500);
    Sleep(1500);

    //888888888888888888888888888888888888
    // Resupply Ship
    //888888888888888888888888888888888888
    this->uiOutput->setCurrentTask("Resuppling Ship");
    POINT resuppCoord = this->wharfInteraction("resupply");
    Sleep(3000);
    this->mouse.click("left", resuppCoord, 1);
    Sleep(1000);
    this->mouse.moveMouse(50,50);
    Sleep(2000);
    this->keybd.pressReleaseKey("enter", 500);
    Sleep(1500);

    //888888888888888888888888888888888888
    // Check Ship into Wharf
    //888888888888888888888888888888888888
    this->uiOutput->setCurrentTask("Checking Ship into Wharf");
    this->keybd.pressReleaseKey('r', 500);
    Sleep(1500);
    this->keybd.pressReleaseKey('3', 500);
    Sleep(1500);
    POINT checkinCoord = this->wharfInteraction("check_in");
    Sleep(3000);
    this->mouse.click("left", checkinCoord, 1);
    Sleep(1000);
    this->mouse.moveMouse(50,50);
    Sleep(2000);

    //888888888888888888888888888888888888
    // Check out Ship
    //888888888888888888888888888888888888
    this->uiOutput->setCurrentTask("Checking Out Ship");
    POINT takeOutCoord = this->wharfInteraction("take_out");
    Sleep(3000);
    this->mouse.click("left", takeOutCoord, 1);
    Sleep(1000);
    this->mouse.moveMouse(50,50);
    Sleep(2000);

    //888888888888888888888888888888888888
    // Load Cargo
    //888888888888888888888888888888888888
    this->uiOutput->setCurrentTask("Loading Cargo");
    this->keybd.pressReleaseKey("esc", 500);
    Sleep(1500);
    this->keybd.pressReleaseKey('3', 500);
    Sleep(1500);
    //888888888888888888888888888888888888
    //call load cargo
    //888888888888888888888888888888888888
    this->loadCargo(outgoing, incoming);
    Sleep(2000);

    //888888888888888888888888888888888888
    // Exit the Wharf Manager Menus
    //888888888888888888888888888888888888
    this->uiOutput->setCurrentTask("Exiting the Wharf Manager");
    this->keybd.pressReleaseKey("esc", 500);
    Sleep(1500);
    this->keybd.pressReleaseKey("esc", 500);
    Sleep(1500);
    this->keybd.pressReleaseKey("esc", 500);
    Sleep(1500);

    //888888888888888888888888888888888888
    // Back up so you can board the boat
    //888888888888888888888888888888888888
    this->uiOutput->setCurrentTask("Stepping back to board the ship");
    this->keybd.pressKey('d');
    Sleep(250);
    this->keybd.pressKey("space");
    Sleep(1000);
    this->keybd.releaseKey("space");
    this->keybd.releaseKey('d');
    Sleep(2000);

    //888888888888888888888888888888888888
    // Board the boat
    //888888888888888888888888888888888888
    this->uiOutput->setCurrentTask("Boarding the boat");
    this->keybd.pressReleaseKey("ctrl", 500);
    Sleep(1000);

    POINT boardShipCoord = this->imgSearch.findImage(this->bGuiPtr->getUiImage("board_ship"), true);
    Sleep(2000);
    this->mouse.moveMouse(boardShipCoord);
    Sleep(1000);
    this->mouse.click("left", boardShipCoord,1);
    Sleep(500);
    this->mouse.click("left", boardShipCoord,1);
    Sleep(2000);
    this->mouse.moveMouse(50,50);
    Sleep(2000);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
POINT Bartering::findCarrackIcon()
{
    POINT menuCoord = this->imgSearch.findImage(this->bGuiPtr->getUiImage("carrack_checked_in"), false);

    if(menuCoord.x == 0 && menuCoord.x == 0)
    {
        menuCoord = this->imgSearch.findImage(this->bGuiPtr->getUiImage("carrack_checked_out"), false);
        if(menuCoord.x == 0 && menuCoord.x == 0)
        {
            string errorMsg = "ERROR --- Could not locate the carrack icon in the wharf manager menu.";
            this->uiOutput->addTaskOutput(QString::fromStdString(errorMsg));
            //cout << errorMsg << endl;
            //exit(1);
            return menuCoord;
        }
    }

    Sleep(1000);

    POINT clickIcon;
    clickIcon.x = menuCoord.x + 180;
    clickIcon.y = menuCoord.y + 30;

    this->mouse.moveMouse(clickIcon);
    Sleep(1000);
    this->mouse.click("left", clickIcon, 1);
    Sleep(1000);

    this->uiOutput->addTaskOutput(QString::fromStdString("--- Bartering --- Carrack Icon Location ---> " +
                                                         std::to_string(menuCoord.x) + "," +
                                                         std::to_string(menuCoord.y)));

    return menuCoord;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::performBarter(BarterImage outgoing)
{
    this->uiOutput->addTaskOutput("Attempting to find the item going out then click the autopath icon.");
    bool foundItem = false;

    this->bGuiPtr->openBarterMenu();
    Sleep(1000);
    this->bGuiPtr->accessDropdownMenu("level_choice", "level_choice_"+outgoing.getItemGrade());
    Sleep(1000);

    for(int x=0;x<5;x++)
    {
        for(int i=0;i<5;i++)
        {

            if(this->imgSearch.checkImage(GameImage(this->bGuiPtr->getBarterMenuItemRows(i,"second_section"), this->bGuiPtr->getItemImage(outgoing.getItemGrade(),outgoing.getItemName()).getImageName(), 0.1)))
            {
                this->clickImage(GameImage(this->bGuiPtr->getBarterMenuItemRows(i,"first_section"), this->bGuiPtr->getBarterImagesLoc()+"Bartering/barter_path_icon.png", 0.1), "left_down", 500, false);
                foundItem = true;
                break;
            }
        }

        if(foundItem)
        {
            break;
        }
        this->bGuiPtr->scrollBarterItems();
    }

    this->uiOutput->addTaskOutput("Beginning to sail to the barter");
    this->uiOutput->setCurrentTask("Sailing");

    this->keybd.pressReleaseKey("esc",500);
    Sleep(3000);
    this->keybd.pressReleaseKey('t', 500);
    Sleep(10000);

    this->sailingWaitLoop();

    //88888888888888888888888888888888888888888888888888888888888888888888888
    //				Arrived at the Barter NPC
    //88888888888888888888888888888888888888888888888888888888888888888888888
    this->keybd.pressReleaseKey("ctrl", 500);
    Sleep(2000);

    this->interactWithBarterNpc();

    this->backupShip();

    this->accessFavoritesMenu(this->bGuiPtr->getUiImage("fav_ilya_island"));

    this->keybd.pressReleaseKey('t', 500);
    Sleep(10000);

    this->sailingWaitLoop();

    Sleep(4000);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::sailingWaitLoop()
{
    //88888888888888888888888888888888888888888888888888888888888888888888888
    //					Wait loop for Sailing
    //88888888888888888888888888888888888888888888888888888888888888888888888
    bool breakLoop = false;
    int anchorCount = 0;

    while(!breakLoop)
    {
        if(this->imgSearch.checkImage(this->bGuiPtr->getUiImage("anchor_icon")))
        {
            this->uiOutput->setCurrentTask("Icon Appeared");
            anchorCount++;
        }
        else
        {
            anchorCount = 0;
        }

        Sleep(10000);

        if(anchorCount==3)
        {
            breakLoop = true;
        }
    }
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::interactWithBarterNpc()
{
    this->uiOutput->setCurrentTask("Trading the barter goods");
    Sleep(2000);
    POINT anchorIcon = this->imgSearch.findImage(this->bGuiPtr->getUiImage("anchor_icon"), true);
    Sleep(1000);
    this->mouse.click("left", anchorIcon, 1);
    Sleep(2000);
    this->clickImage(this->bGuiPtr->getUiImage("barter_button"),"left_down",500,false);
    Sleep(1000);
    this->clickImage(this->bGuiPtr->getUiImage("cont_exchange"),"left_down",500,false);
    Sleep(1000);

    this->keybd.pressReleaseKey('f',500);
    Sleep(1000);
    this->keybd.pressReleaseKey("enter",500);
    Sleep(1000);
    this->keybd.pressReleaseKey("esc",500);
    Sleep(1000);

    this->mouse.moveMouse(50, 50);
    Sleep(2000);
    this->mouse.click("left", anchorIcon, 1);
    Sleep(2000);

    this->uiOutput->addTaskOutput("Traded the goods");

}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::backupShip()
{
    this->uiOutput->setCurrentTask("Backing the ship up");
    this->keybd.pressKey("shift");
    Sleep(200);
    this->keybd.pressKey('s');
    Sleep(14000);
    this->keybd.releaseKey('s');
    Sleep(200);
    this->keybd.releaseKey("shift");
    Sleep(1000);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::disembarkShip()
{
    this->uiOutput->setCurrentTask("Attempting to get off the ship");
    Sleep(5000);
    while(!this->imgSearch.checkImage(this->bGuiPtr->getUiImage("mount_icon")))
    {
        this->keybd.pressReleaseKey('r', 1500);
        Sleep(2000);
    }
    this->keybd.pressKey('w');

    int totalJumps=0;
    for(int x=0;x<=10;x++)
    {
        // check if stuck
        bool check = this->stuckCheck(100);
        //cout << "Stuck Check -> " << check << endl;

        if(check)
        {
            this->keybd.pressReleaseKey("space", 500);
            // Should be out of the water now. So turn 45degrees to the right
            POINT currentMousePosition = this->mouse.getMousePos();
            totalJumps++;

            if(totalJumps>4)
            {
                for(int x=0; x<=180; x++)
                {
                    this->mouse.moveMouse(currentMousePosition.x+(x*2), currentMousePosition.y);
                }
            }
        }
        Sleep(1000);
    }

    this->keybd.releaseKey('w');
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::walkToWharf()
{
    bool atWharfManager = false;
    int interactCount = 0;
    int jumpCount = 0;
    auto startTime = std::chrono::system_clock::now();

    // Starts to loop and check if you get stuck on the way to the wharf manager
    while(interactCount <= 3)
    {

        std::time_t cur_time = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        cout << "Time: " << cur_time << endl;

        atWharfManager = this->imgSearch.checkImage(this->bGuiPtr->getUiImage("wharf_manager_interact"));
        if(atWharfManager)
        {
            cout << "Saw interactiong icon" << endl;
            interactCount++;
            Sleep(250);
            continue;
        }
        else
        {
            cout << "Resetting interact" << endl;
            interactCount = 0;
        }

        auto currentTime = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed_seconds = currentTime-startTime;
        // force a continue if a specific amount of time has passed
        if(elapsed_seconds.count() > 5)
            continue;

        // check if stuck. each stuck check is 4 seconds long if using 1 second delay
        bool check = this->stuckCheck(500);
        if(jumpCount < 1 && check && interactCount == 0)
        {
            cout << "Jumping" << endl;
            this->keybd.pressReleaseKey("space", 100);
            this->keybd.pressReleaseKey('w', 200);
            this->keybd.pressReleaseKey('w', 200);
            this->keybd.pressReleaseKey('t', 200);
            jumpCount++;
        }
    }
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
POINT Bartering::wharfInteraction(string action)
{
    this->uiOutput->addTaskOutput(QString::fromStdString("Wharf Interaction ---> " + action));
    POINT carrackIcon = this->findCarrackIcon();
    POINT menuPoint;

    array<int,2> menuRow = {211,34};
    array<int,2> menuStart = {404,carrackIcon.y-3};

    if(carrackIcon.y > 175)
    {
        if(action=="take_out")
        {
            menuPoint.x = menuStart[0] + menuRow[0] /2;
            menuPoint.y = menuStart[1] + menuRow[1] /2;
        }
        if(action=="repair")
        {
            menuPoint.x = menuStart[0] + menuRow[0] /2;
            menuPoint.y = menuStart[1] + ( menuRow[1] /2 ) * 3;
        }
    }
    else if (carrackIcon.y < 175)
    {
        if(action=="check_in")
        {
            menuPoint.x = menuStart[0] + menuRow[0] /2;
            menuPoint.y = menuStart[1] + menuRow[1] /2;
        }
        if(action=="load_cargo")
        {
            menuPoint.x = menuStart[0] + menuRow[0] /2;
            menuPoint.y = menuStart[1] + ( menuRow[1] /2 ) * 5;
        }
        if(action=="resupply")
        {
            menuPoint.x = menuStart[0] + menuRow[0] /2;
            menuPoint.y = menuStart[1] + ( menuRow[1] /2 ) * 7;
        }
    }
    return menuPoint;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
char Bartering::totalToGive(string grade)
{
    char total;
    if(grade=="white")
    {
        total = '2';
    }
    if(grade=="green")
    {
        total = '4';
    }
    if(grade=="blue")
    {
        total = '6';
    }
    if(grade=="yellow")
    {
        total = '4';
    }
    return total;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void Bartering::beginBarter(BarterImage outgoing, BarterImage incoming)
{
    this->uiOutput->setCurrentGrade(outgoing.getItemGrade());
    this->uiOutput->setCurrentItem(outgoing.getItemName());
    this->uiOutput->setCurrentTask("Starting Bartering");

    this->ilyaActions(outgoing, incoming);
    this->performBarter(outgoing);
    this->disembarkShip();
}

