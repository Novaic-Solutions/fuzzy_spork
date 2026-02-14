#include "Lifeskills/Bartering/barterGui.hpp"

BarterGui::BarterGui(Ui_Output *uiOutput)
{
    this->uiOutput = uiOutput;
    //8888888888888888888888888888888888888888888888888888888
    // Used for navigating the item and image mappings
    //8888888888888888888888888888888888888888888888888888888
    this->barterOrder = {"white","green","blue","yellow"};
    this->barterGrades = {"white","green","blue","yellow","orange"};
    this->barterGradeTiers["Green"] = 0;
    this->barterGradeTiers["Blue"] = 1;
    this->barterGradeTiers["Yellow"] = 2;
    this->barterGradeTiers["Orange"] = 3;
}

void BarterGui::initialize(BotSettings *conf, int *initCheck)
{
    this->uiOutput->addTaskOutput(QString::fromStdString("BarterGUI Initilizing the UI Objects"));
    this->config = conf;
    auto configItem = this->config->config["barter"];
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //				SET IMAGE / FILE LOCATIONS FOR BARTERING
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //	FILE LOCATIONS
    //8888888888888888888888888888
    auto fileLocations = configItem["file_locations"];
    for (auto const& id : fileLocations.getMemberNames())
    {
        this->barterImages["file_locations"][id] = fileLocations[id].asString();
    }
    //8888888888888888888888888888
    //  LEVEL CHOICES
    //8888888888888888888888888888
    auto choiceOptions = configItem["level_choice"];
    for (auto const& id : choiceOptions.getMemberNames())
    {
        this->barterImages["level_choices"][id] = choiceOptions[id].asString();
    }
    //8888888888888888888888888888
    //  AMOUNT CHOICES
    //8888888888888888888888888888
    auto amountOptions = configItem["amount_choice"];
    for (auto const& id : amountOptions.getMemberNames())
    {
        this->barterImages["amount_choices"][id] = amountOptions[id].asString();
    }
    //8888888888888888888888888888
    //  GRADE CHOICES
    //8888888888888888888888888888
    auto gradeOptions = configItem["grade_choice"];
    for (auto const& id : gradeOptions.getMemberNames())
    {
        this->barterImages["grade_choices"][id] = gradeOptions[id].asString();
    }
    //8888888888888888888888888888
    //  BARTER ITEMS
    //8888888888888888888888888888
    auto barteringItems = configItem["barter_items"];
    for (auto const& itemGrade : barteringItems.getMemberNames())
    {
        for (auto const& itemName : barteringItems[itemGrade])
        {
            this->barterItems[itemGrade].push_back(itemName.asString());
        }
    }



    //8888888888888888888888888888
    // Location Strings
    //8888888888888888888888888888
    this->barterMenuArea = this->config->getLocation("barter_window");
    this->barterImagesLoc = this->config->getImagesLocation();
    this->barterGradeChoicesLoc = this->barterImagesLoc + this->barterImages["file_locations"]["barter_grade_images"];
    this->barterAmountChoicesLoc =  this->barterImagesLoc + this->barterImages["file_locations"]["barter_amount_images"];
    this->barterLevelChoicesLoc =  this->barterImagesLoc + this->barterImages["file_locations"]["barter_level_images"];
    this->barterStorageItemsLoc =  this->barterImagesLoc + this->barterImages["file_locations"]["storage_items"];
    this->barterMenuItemsLoc =  this->barterImagesLoc + this->barterImages["file_locations"]["barter_items"];

    this->uiImages["barterWindowImage"] = GameImage(this->barterImagesLoc+this->barterImages["file_locations"]["barterWindowImage"], 0.1);

    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //				Set the proper coords for the bartering menu window
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    // Record where the top left corner of the bartering menu window is
    // Open the menu window so we can search for the top left.
    this->openBarterMenu();

    POINT windowTopLeft = LifeSkill::imgSearch.findImage(this->uiImages["barterWindowImage"], false);
    if(windowTopLeft.x == 0 && windowTopLeft.y == 0)
    {
        this->uiOutput->addTaskOutput(QString::fromStdString("ERROR: Could not locate the Barter Menu Window"));
        return;
    }
    this->barterMenuArea.left = windowTopLeft.x;
    this->barterMenuArea.top = windowTopLeft.y;
    this->uiImages["barterWindowImage"].setSearchArea(this->barterMenuArea);
    // Add the windo to the ui locations
    this->config->addUiLocation("barter_window", this->barterMenuArea);

    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //				Set the drop down menu coordinates
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    POINT clickCoords;
    clickCoords.x = windowTopLeft.x + 427;
    clickCoords.y = windowTopLeft.y + 166;
    this->menuCoords["amount_choice"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 378;
    clickCoords.y = windowTopLeft.y + 195;
    this->menuCoords["amount_choice_1"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 378;
    clickCoords.y = windowTopLeft.y + 230;
    this->menuCoords["amount_choice_2"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 378;
    clickCoords.y = windowTopLeft.y + 265;
    this->menuCoords["amount_choice_3"] = clickCoords;


    clickCoords.x = windowTopLeft.x + 523;
    clickCoords.y = windowTopLeft.y + 166;
    this->menuCoords["level_choice"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 518;
    clickCoords.y = windowTopLeft.y + 230;
    this->menuCoords["level_choice_white"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 518;
    clickCoords.y = windowTopLeft.y + 263;
    this->menuCoords["level_choice_green"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 518;
    clickCoords.y = windowTopLeft.y + 297;
    this->menuCoords["level_choice_blue"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 518;
    clickCoords.y = windowTopLeft.y + 332;
    this->menuCoords["level_choice_yellow"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 631;
    clickCoords.y = windowTopLeft.y + 115;
    this->menuCoords["grade_choice"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 631;
    clickCoords.y = windowTopLeft.y + 151;
    this->menuCoords["grade_choice_white"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 631;
    clickCoords.y = windowTopLeft.y + 183;
    this->menuCoords["grade_choice_green"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 631;
    clickCoords.y = windowTopLeft.y + 218;
    this->menuCoords["grade_choice_blue"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 631;
    clickCoords.y = windowTopLeft.y + 251;
    this->menuCoords["grade_choice_yellow"] = clickCoords;

    clickCoords.x = windowTopLeft.x + 631;
    clickCoords.y = windowTopLeft.y + 286;
    this->menuCoords["grade_choice_orange"] = clickCoords;

    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //				Set all of the GUI image objects in the mapping
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    this->uiImages["ilya_shop_inventory"] = GameImage(this->config->getLocation("ilya_shop_inventory"), this->barterImagesLoc+"Bartering/shop_inventory.png", 0.1);
    this->uiImages["cargo_window"] = GameImage(this->config->getLocation("cargo_window"), this->barterImagesLoc+"Bartering/load_cargo_window.png", 0.1);
    this->uiImages["fav_wharf"] = GameImage(this->config->getLocation("favorites_window"), this->barterImagesLoc+"Bartering/ilya_wharf_manager.png", 0.1);
    this->uiImages["fav_boat"] = GameImage(this->config->getLocation("favorites_window"), this->barterImagesLoc+"Bartering/ilya_boat.png", 0.1);
    this->uiImages["fav_ilya_island"] = GameImage(this->config->getLocation("favorites_window"), this->barterImagesLoc+"Bartering/ilya_island.png", 0.1);
    this->uiImages["board_ship"] = GameImage(this->config->getLocation("ship_icon"), this->barterImagesLoc+"Bartering/board_ship.png", 0.15);
    this->uiImages["barter_button"] = GameImage(this->config->getLocation("barter_button"), this->barterImagesLoc+"Bartering/barter_button.png", 0.1);
    this->uiImages["cont_exchange"] = GameImage(this->config->getLocation("cont_exchange_button"), this->barterImagesLoc+"Bartering/cont_exchange.png", 0.1);
    this->uiImages["anchor_icon"] = GameImage(this->config->getLocation("barter_anchor_icon"), this->barterImagesLoc+"Bartering/anchor_icon.png", 0.1);
    this->uiImages["fav_path_icon"] = GameImage(this->config->getLocation("favorites_menu"), this->barterImagesLoc+"Bartering/favorites_path_icon.png", 0.1);
    this->uiImages["carrack_checked_in"] = GameImage(this->config->getLocation("wharf_menu"), this->barterImagesLoc+"Bartering/carrack_checked_in.png", 0.1);
    this->uiImages["carrack_checked_out"] = GameImage(this->config->getLocation("wharf_menu"), this->barterImagesLoc+"Bartering/carrack_checked_out.png", 0.1);
    this->uiImages["mount_icon"] = GameImage(this->config->getLocation("mount_icon"), this->barterImagesLoc+"Bartering/mount_icon.png", 0.1);
    this->uiImages["wharf_manager_interact"] = GameImage(this->config->getLocation("wharf_manager_interact"), this->barterImagesLoc+"Bartering/wharf_manager_interact.png", 0.075);

    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //				Configure the area of the bartering menu window that holds the 5 different
    //              item rows
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    RECT menuItemSearchArea = this->barterMenuArea;
    menuItemSearchArea.left += 13;
    menuItemSearchArea.top += 191;
    menuItemSearchArea.right += 743;
    menuItemSearchArea.bottom += 300;

    for(const string &id : this->barterGrades)
    {
        for(string itemName : this->barterItems[id])
        {
            //888888888888888888888888888888888888888888888888888888888888888888
            // barter menu images  grade - itemName
            //888888888888888888888888888888888888888888888888888888888888888888
            //  This might be overkill, as this is set to have each item
            //  set to a game image whos search area is the entire item row
            //  area of the bartering window
            this->itemImages[id][itemName] = GameImage(menuItemSearchArea, this->barterMenuItemsLoc + itemName + ".png", 0.1);
            //888888888888888888888888888888888888888888888888888888888888888888
            // Items held in the Ilya Storage
            //888888888888888888888888888888888888888888888888888888888888888888
            this->storageItemImages[id][itemName] = GameImage(this->config->getLocation("ilya_storage"), this->barterStorageItemsLoc + itemName +".png", 0.1);
            //888888888888888888888888888888888888888888888888888888888888888888
            // Ship's Storage held Items
            //888888888888888888888888888888888888888888888888888888888888888888
            this->shipStorageItems[id][itemName] = GameImage(this->config->getLocation("ship_inventory"), this->barterStorageItemsLoc + itemName + ".png", 0.1);
            //888888888888888888888888888888888888888888888888888888888888888888
            // if the item is orange grade, the only use the bot
            // has for it is to sell the thing when it returns from bartering
            //888888888888888888888888888888888888888888888888888888888888888888
            if(id == "orange")
            {
                this->sellItems[itemName] = GameImage(this->config->getLocation("ilya_shop_inventory"), this->barterStorageItemsLoc + "inv_" + itemName + ".png", 0.1);
            }
        }
    }

    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    //  Sets the RECT items for each item row on the bartering menu.
    //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
    int topStart = 191;
    for(unsigned long  i=0; i < this->barterMenuItemRows.size(); i++)
    {
        this->barterMenuItemRows[i]["total_area"] = 	this->createRect(this->barterMenuArea.left + 13, this->barterMenuArea.top + topStart, 743, 60);
        this->barterMenuItemRows[i]["first_section"] = 	this->createRect(this->barterMenuArea.left + 13, this->barterMenuArea.top + topStart, 237, 60);
        this->barterMenuItemRows[i]["second_section"] = this->createRect(this->barterMenuArea.left + 238, this->barterMenuArea.top + topStart, 259, 60);
        this->barterMenuItemRows[i]["third_section"] = 	this->createRect(this->barterMenuArea.left + 497, this->barterMenuArea.top + topStart, 263, 60);
        topStart += 64;
    }

    this->accessDropdownMenu("amount_choice", "amount_choice_3");

    LifeSkill::keybd.pressReleaseKey("esc",500);

    *initCheck = 1;

    this->uiOutput->addTaskOutput(QString::fromStdString("BarterGUI Initialization Completed"));
}


//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
// Access Game UI
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
void BarterGui::accessDropdownMenu(string menu, string choice)
{
    LifeSkill::mouse.moveMouse(this->menuCoords[menu]);
    this->uiOutput->setCurrentTask("Accessing Dropdown Menus");
    Sleep(1000);
    LifeSkill::mouse.mouseEvent("left_down", this->menuCoords[menu], 1);
    Sleep(500);
    LifeSkill::mouse.mouseEvent("left_up", this->menuCoords[menu], 1);
    Sleep(1000);
    LifeSkill::mouse.moveMouse(this->menuCoords[choice]);
    Sleep(1000);
    LifeSkill::mouse.mouseEvent("left_down", this->menuCoords[choice], 1);
    Sleep(500);
    LifeSkill::mouse.mouseEvent("left_up", this->menuCoords[choice], 1);
    Sleep(1000);
    LifeSkill::mouse.moveMouse(50,50);
    Sleep(1000);
}

void BarterGui::openBarterMenu()
{
    this->uiOutput->setCurrentTask("Accessing Barter Menu");
    Sleep(3000);
    LifeSkill::keybd.pressReleaseKey("esc",500);
    Sleep(2000);
    LifeSkill::keybd.pressReleaseKey('3',500);
    Sleep(1000);
}

void BarterGui::scrollBarterItems()
{
    //cout << "Scrolling" << endl;
    POINT windowCenter;
    windowCenter.x = this->barterMenuArea.left + this->barterMenuArea.right / 2;
    windowCenter.y = this->barterMenuArea.top + this->barterMenuArea.bottom / 2;

    LifeSkill::mouse.moveMouse(windowCenter);
    Sleep(1000);

    for(int x=0;x<5;x++)
    {
        LifeSkill::mouse.mouseEvent("scroll", windowCenter, -1);
        Sleep(1000);
    }

    LifeSkill::mouse.moveMouse(50,50);
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
// Generic Functionality
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
RECT BarterGui::createRect(int x, int y, int w, int h)
{
    RECT newRect;
    newRect.left = x;
    newRect.top = y;
    newRect.right = w;
    newRect.bottom = h;
    return newRect;
}

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
// Getters
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
string BarterGui::getBarterImagesLoc()
{
    return this->barterImagesLoc;
}

array<string,5> BarterGui::getBarteringGrades()
{
    return this->barterGrades;
}

array<string,4> BarterGui::getBarteringOrder()
{
    return this->barterOrder;
}

array<map<string, RECT>, 5> BarterGui::getBarterItemRows()
{
   return this->barterItemRows;
}

map<string,vector<string>> BarterGui::getBarterItems()
{
    return this->barterItems;
}

vector<string> BarterGui::getBarterItems(string grade)
{
    return this->barterItems[grade];
}

string BarterGui::getBarterImageLocation(string imgType,string imageName)
{
    return this->barterImages[imgType][imageName];
}

map<string,string> BarterGui::getBarterImages(string imgType)
{
    return this->barterImages[imgType];
}

POINT BarterGui::getMenuCoord(string menu)
{
    return this->menuCoords[menu];
}

GameImage BarterGui::getStorageItem(string grade,string name)
{
    return this->storageItemImages[grade][name];
}

GameImage BarterGui::getShipStorageItem(string grade, string name)
{
    return this->shipStorageItems[grade][name];
}

GameImage BarterGui::getSellItems(string name)
{
    return this->sellItems[name];
}

GameImage BarterGui::getUiImage(string name)
{
    return this->uiImages[name];
}

GameImage BarterGui::getItemImage(string grade, string name)
{
    return this->itemImages[grade][name];
}

RECT BarterGui::getBarterMenuItemRows(int index, string name)
{
    return this->barterMenuItemRows[index][name];
}

map<string,int> BarterGui::getBarterGradeTiers()
{
    return this->barterGradeTiers;
}
