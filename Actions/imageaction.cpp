#include "imageaction.hpp"

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
ImageAction::ImageAction(int aType, int aInfo)
    : Action(aType, aInfo)
{
    this->image = nullptr;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
ImageAction::ImageAction(int aType, int aInfo, GameImage* aImage)
    : Action(aType, aInfo)
{
    this->image = aImage;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
ImageAction::ImageAction(int aType, int aInfo, QString aButton)
    : Action(aType, aInfo)
{
    this->button = aButton;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
ImageAction::ImageAction(int aType, int aInfo, GameImage* aImage, QString aButton)
    : Action(aType, aInfo)
{
    this->image = aImage;
    this->button = aButton;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
ImageAction::ImageAction(const ImageAction &other)
    : Action(other)
{
    this->button = other.button;
    this->imgName = other.imgName;
    this->returnData = other.returnData;
    this->scrollAmount = other.scrollAmount;

    if(other.image)
    {
        this->image = new GameImage(*other.image);
    }
    else
    {
        this->image = other.image;
    }
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
ImageAction::~ImageAction()
{
    delete this->image;
}

//---------------------------------------------------------------------------------
// Initialize the action from the JSON object
//
// If the image in the action is a processing image, then the
// image name isnt the key in the image map, but rather a string
// telling the bot which of the storage materials to use.
//---------------------------------------------------------------------------------
void ImageAction::init(Json::Value actn)
{
    if(actn.isMember("returnData"))
    {
        this->returnData = actn["returnData"].asBool();
    }
    if(actn.isMember("mouseButton"))
    {
        this->button = QString::fromStdString(actn["mouseButton"].asString());
    }
    if(actn.isMember("imageName"))
    {
        this->imgName = QString::fromStdString(actn["imageName"].asString());
    }
    if(actn.isMember("scrollToFind"))
    {
        this->scrollAmount = actn["scrollToFind"].asInt();
    }
    else
    {
        // Throw some sort of error here stating that no image name
        // was found for the image action definition and that is required.
    }
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------

QString ImageAction::getImageName()
{
    return this->imgName;
}


//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void ImageAction::execute()
{
    if(actionType==AT_FIND_IMAGE_CLICK)
    {
        clickImage();
    }
    else if(actionType==AT_FIND_IMAGE)
    {
        findImage();
    }
    else if(actionType==AT_CHECK_IMAGE)
    {
        checkImage();
    }
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void ImageAction::displayInfo()
{
    qDebug() << "Image Action: " << actionType;
    qDebug() << "Image Name: " << imgName;
    qDebug() << "Image Dimensions: ";
    if(image == nullptr)
    {
        qDebug()<<"Image is null";
    }
    else
    {
        qDebug() << image->printDimensions();
    }
    qDebug() << "Mouse Button: " << button;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
GameImage* ImageAction::getImage()
{
    return this->image;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void ImageAction::setImage(GameImage* img)
{
    this->image = img;
}


//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void ImageAction::setButton(QString btn)
{
    this->button = btn;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
POINT ImageAction::findImage()
{
    POINT imgPoint = imgSearch.findImage(*image, false);
    qDebug() << "Returned Point: " << imgPoint.x << ", " << imgPoint.y;
    return imgPoint;
}

//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
bool ImageAction::clickScrollImage()
{
    bool found = false;
    QString mouseButton = "left";
    if (button != "")
    {
        mouseButton = button;
    }
    POINT imgPoint = imgSearch.findImage(*image, false);

    qDebug() << "Returned Point: " << imgPoint.x << ", " << imgPoint.y;

    if(imgPoint.x != 0 && imgPoint.y != 0)
    {
        found = true;
        RECT dimension = image->getDimensions();
        POINT mid;
        mid.x = (dimension.right / 2) + imgPoint.x;
        mid.y = (dimension.bottom / 2) + imgPoint.y;
        mouse.click(button, mid, 1);
    }

    Sleep(1000);
    return found;
}
//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
void ImageAction::clickImage()
{
    int counter = 0;

    if(scrollAmount != 0)
    {
        while(counter < scrollAmount)
        {
            if(this->clickScrollImage())
                break;
            // find midpoint of search area
            RECT searchArea = image->getSearchArea();
            POINT mid;
            mid.x = (searchArea.right / 2) + searchArea.left;
            mid.y = (searchArea.bottom / 2) + searchArea.top;

            mouse.moveMouse(50,50);
            Sleep(250);
            mouse.moveMouse(mid);
            Sleep(250);

            //scroll
            for(int z=0; z<=4; z++)
            {
                mouse.mouseEvent("scroll",mid,-1,1);
                counter++;
                Sleep(250);
            }
        }
    }
    else
    {
        this->clickScrollImage();
    }
}


//---------------------------------------------------------------------------------
//---------------------------------------------------------------------------------
bool ImageAction::checkImage()
{
    bool change = true;
    POINT imgPoint = imgSearch.findImage(*image, false);

    // If no image was found then the points will be 0.
    if(imgPoint.x==0 && imgPoint.y==0)
    {
        change=false;
    }
    return change;
}
