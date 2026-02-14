#ifndef BARTERGUI_HPP
#define BARTERGUI_HPP

#include "Windows.h"
#include "json/json.h"
#include "json/value.h"
#include "Settings/botSettings.hpp"
//#include "Imaging/imageSearch.hpp"
//#include "Inputs/keyboard.hpp"
//include "Inputs/mouse.hpp"
#include "Lifeskills/lifeskill.hpp"
#include "barteringImage.hpp"

class BarterGui
{
    private:
        BotSettings                             *config;
        Ui_Output                               *uiOutput;

        RECT createRect(int x, int y, int w, int h);

        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        // These are just used are references for locations and for
        // ordering / used for looping in specific orders.
        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        array<map<string, RECT>, 5> 			barterItemRows;
        array<string, 4> 						barterOrder;
        array<string, 5>						barterGrades;
        map<string, int>                        barterGradeTiers;
        RECT                                    barterMenuArea;

        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        // Used for file paths
        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        string                                  barterImagesLoc;
        string                                  barterGradeChoicesLoc;
        string                                  barterAmountChoicesLoc;
        string                                  barterLevelChoicesLoc;
        string                                  barterStorageItemsLoc;
        string                                  barterMenuItemsLoc;

        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        // Image mappings
        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        map<string,map<string,string>>			barterImages;
        map<string, vector<string>>				barterItems;
        array<map<string, RECT>, 5>             barterMenuItemRows;// the 5 rows visible on the bartering menu window
        map<string, map<string, GameImage>>     itemImages;
        map<string, POINT>                      menuCoords;
        map<string, map<string, GameImage>>     shipStorageItems;
        map<string, map<string, GameImage>>     storageItemImages;
        map<string, GameImage>                  sellItems;
        map<string, GameImage>                  uiImages;

    public:
        BarterGui(){};
        BarterGui(Ui_Output *uiOutput);
        void initialize(BotSettings *conf, int *initCheck);
        void loadItemHierarchy(vector<array<BarterImage,2>> *transactPtr);

        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        // Access Game UI
        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        void accessDropdownMenu(string menu, string choice);
        void openBarterMenu();
        void scrollBarterItems();

        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        // Getters
        //8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
        string                                  getBarterImagesLoc();
        string									getBarterImageLocation(string imgType,string imageName);
        map<string,string>						getBarterImages(string imgType);
        map<string,vector<string>>				getBarterItems();
        vector<string> 							getBarterItems(string grade);
        array<map<string, RECT>, 5>				getBarterItemRows();
        array<string,4> 						getBarteringOrder();
        array<string,5>							getBarteringGrades();
        map<string, int>                        getBarterGradeTiers();
        RECT                                    getBarterMenuItemRows(int index, string name);
        GameImage                               getItemImage(string grade, string name);
        POINT                                   getMenuCoord(string menu);
        GameImage                               getStorageItem(string grade,string name);
        GameImage                               getShipStorageItem(string grade,string name);
        GameImage                               getSellItems(string name);
        GameImage                               getUiImage(string name);        

        //MouseFunctions                          mouse;
        //KeyboardFunctions                       keybd;
        //ImageSearch                             imgSearch;

};

#endif // BARTERGUI_HPP
