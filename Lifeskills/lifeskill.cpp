#include <Lifeskills/lifeskill.hpp>

//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
// 				CLASS MEMBER FUNCTIONS
//8888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888
LifeSkill::LifeSkill()
{
    //this->keybd = KeyboardFunctions();
    //this->mouse = MouseFunctions();
    this->imgSearch = ImageSearch();
    this->minimapArea.left = 2425;
    this->minimapArea.top = 115;
    this->minimapArea.right = 50;
    this->minimapArea.bottom = 45;
}

void LifeSkill::setUiOutput(Ui_Output *uiOutput)
{
    this->uiOutput = uiOutput;
    this->imgSearch.setUiOutput(uiOutput);
}

void LifeSkill::setConfig(BotSettings *config)
{
    this->botConfig = config;
}

void LifeSkill::setType(string type)
{
    this->type = type;
}

void LifeSkill::accessFavoritesMenu(GameImage selection)
{
    //	Open the favorites menu
    Sleep(1000);
    this->keybd.comboPress("alt", 'f');
    Sleep(1000);

    POINT favIcon = this->imgSearch.findImage(selection, false);

    RECT favIconClickArea;
    favIconClickArea.left = favIcon.x;
    favIconClickArea.top = favIcon.y;
    favIconClickArea.right = 343;
    favIconClickArea.bottom = 37;

    GameImage autopathIcon = GameImage(favIconClickArea, this->botConfig->getImagesLocation()+"Bartering/favorites_path_icon.png",0.1);
    this->clickImage(autopathIcon, "left_down", 1000, false);

    Sleep(1000);
    this->keybd.pressReleaseKey("esc", 500);
    Sleep(1000);
    this->keybd.pressReleaseKey('t', 500);
}

void LifeSkill::clickImage(GameImage imgObject, string mouseAction, int delay, bool search)
{
    const int MAX_SCROLLS = 16;
    int currentScrolls = 0;
    bool found = false;

    while(currentScrolls < MAX_SCROLLS)
    {
        POINT imageClickLocation = this->imgSearch.findImage(imgObject, true);
        if (imageClickLocation.x != 0 && imageClickLocation.y != 0)
        {
            found = true;
            string nextAction = "right_up";
            if(mouseAction == "left_down")
            {
                nextAction = "left_up";
            }

            this->mouse.moveMouse(imageClickLocation.x, imageClickLocation.y);
            Sleep(1000);

            this->mouse.mouseEvent(mouseAction, imageClickLocation, 0);
            Sleep(delay);
            this->mouse.mouseEvent(nextAction, imageClickLocation, 0);
            //cout << "Image " << imgObject.getImageName() << " Clicked" << endl;
            this->uiOutput->addTaskOutput(QString::fromStdString("Image " + imgObject.getImageName() + " Clicked"));
            Sleep(1000);
            break;
        }

        else
        {
            if(search)
            {
                this->uiOutput->addTaskOutput(QString::fromStdString("Scrolling to search for the image "+imgObject.getImageName()));
                POINT scrollPos = imgObject.getCenterPoint();
                this->mouse.moveMouse(50,50);
                Sleep(1000);
                this->mouse.moveMouse(scrollPos.x,scrollPos.y);

                for(int i=0; i<2; i++)
                {
                    this->mouse.mouseEvent("scroll", scrollPos, -1);
                    Sleep(500);
                    currentScrolls++;
                }
                Sleep(1000);
                this->mouse.moveMouse(50,50);
            }
            else
            {
                break;
            }
        }

    }

    if(!found)
    {
        //cout << "Could not find image  --- " << imgObject.getImageName() << "---" << endl;
        this->uiOutput->addTaskOutput(QString::fromStdString("Could not find image  --- " + imgObject.getImageName() + "---"));
    }
}

bool LifeSkill::stuckCheck(int delay)
{
    int totalChecks = 0;

    for(int i=0; i<=3 ; i++)
    {
        if(imgSearch.compareChanges(this->minimapArea, delay, 0.01))
        {
            totalChecks++;
        }
    }
    if(totalChecks >= 3)
    {
        return true;
    }
    return false;
}

RECT LifeSkill::createRect(int x, int y, int w, int h)
{
    RECT newRect;
    newRect.left = x;
    newRect.top = y;
    newRect.right = w;
    newRect.bottom = h;
    return newRect;
}
