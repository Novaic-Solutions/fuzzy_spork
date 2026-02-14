
#include "configserializer.hpp"

ConfigSerializer::ConfigSerializer(QString fileLocation)//, MouseFunctions *m, ImageSearch *i, KeyboardFunctions *k)
{
    this->fileLocation = fileLocation;
    this->processConfig = new ProcessConfig(fileLocation);
    this->barterConfig = new BarterConfig(fileLocation);

    this->currentDirectory = QDir::currentPath();
    this->load();
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
ConfigSerializer::~ConfigSerializer()
{
    /*for(QString key : this->itemObjects.keys())
    {
        for(QString subKey : this->itemObjects[key].keys())
        {
            delete this->itemObjects[key][subKey];
        }
    }*/

    for(QString key : this->imageObjects.keys())
    {
        delete this->imageObjects.value(key);
    }
}

//------------------------------------------------------------------------------------------------
//	Read in the actions.json file and place it into this->config
//------------------------------------------------------------------------------------------------
void ConfigSerializer::load()
{
    //cout << endl << "Reading in Config JSON" << endl;
    emit sendOutput("--- Config --- Reading in Config JSON");

    //--------------------------------------------------------------------------------
    //  Read in the config.json file
    //--------------------------------------------------------------------------------
    string line;
    string allLines;
    string errors;
    ifstream jsonFile (this->fileLocation.toStdString()+"\\config.json");

    Json::Value root;
    Json::CharReaderBuilder builder;
    Json::CharReader * reader = builder.newCharReader();

    if (jsonFile.is_open())
    {
        while ( getline (jsonFile,line) )
        {
            allLines.append(line);
        }
        jsonFile.close();
    }
    else
    {
        emit sendOutput("--- Config --- Unable to open file");
    }

    bool parsingSuccessful = reader->parse(allLines.c_str(), allLines.c_str() + allLines.size(), &root, &errors);

    if ( !parsingSuccessful )
    {
        emit sendOutput("--- Config --- Error parsing the string");
    }

    this->configFileJson = root;

    this->loadObjects();
    //return root;
}

//------------------------------------------------------------------------------------------------
void ConfigSerializer::reload()
{
    this->load();
    //this->loadBartering();
}

//------------------------------------------------------------------------------------------------
//	Loop over the Json::Value's stored in this->config   and create a mapping of actions
//	from the json.
//
//	Loop over the actions stored inside this->config.
//	Populate this->actionMappings with a key, and the vector of values for every action
//	that belongs under that given key (processing, batering)
//------------------------------------------------------------------------------------------------
void ConfigSerializer::loadObjects()
{
    QString imagesLocation = QString::fromStdString(this->configFileJson["images_location"].asString());
    imagesLocation = this->currentDirectory + imagesLocation;
    //imagesLocation.replace(QString("/"), QString("/"))

    //------------------------------------------------------------------
    //
    //  Fill the locations map
    //
    //------------------------------------------------------------------
    for(auto const& loc : this->configFileJson["locations"].getMemberNames())
    {
        QString locName = QString::fromStdString(loc);
        RECT locRect;

        locRect.left = this->configFileJson["locations"][loc][0].asInt();
        locRect.top = this->configFileJson["locations"][loc][1].asInt();
        locRect.right = this->configFileJson["locations"][loc][2].asInt();
        locRect.bottom = this->configFileJson["locations"][loc][3].asInt();

        this->locations[locName] = locRect;
    }

    //------------------------------------------------------------------
    //
    // Set the UI Images
    //
    //------------------------------------------------------------------
    for(auto const& imgObj : this->configFileJson["ui"]["images"])
    {
        QString imageName = QString::fromStdString(imgObj["image_name"].asString());
        QString imageFile = imagesLocation + imageName;
        imageName.replace(QString(".png"), QString(""));


        RECT locRect;
        locRect.left = imgObj["search_area"][0].asInt();
        locRect.top = imgObj["search_area"][1].asInt();
        locRect.right = imgObj["search_area"][2].asInt();
        locRect.bottom = imgObj["search_area"][3].asInt();

        GameImage *gameImg = new GameImage( locRect,
                                            imageFile,
                                           0.03);
        this->imageObjects[imageName] = gameImg;
    }


    //------------------------------------------------------------------
    //          Load the Lifeskill Configs
    //------------------------------------------------------------------
    this->processConfig->loadProcessConfig(this->configFileJson);
    this->barterConfig->loadBarterConfig(this->configFileJson);
    qDebug() << "Finished loading configs";
}


//------------------------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------------------------
RECT ConfigSerializer::createNewRect(int left, int top, int right, int bottom)
{
    RECT area;
    area.left = left;
    area.top = top;
    area.right = right;
    area.bottom = bottom;
    return area;

}

//------------------------------------------------------------------------------------------------
//  Check if an image object exists in any of the config objects
//------------------------------------------------------------------------------------------------
bool ConfigSerializer::checkImageExists(QString imageName)
{
    if(this->imageObjects.contains(imageName))
    {
        return true;
    }
    else if(this->barterConfig->checkImageExists(imageName))
    {
        return true;
    }
    else if(this->processConfig->checkImageExists(imageName))
    {
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------------------------
Item* ConfigSerializer::getItemObject(QString taskSetType, QString itemName, bool copy)
{
    if(taskSetType=="Processing")
        return this->processConfig->getItem(itemName, copy);

    else if(taskSetType=="Bartering")
    {
        QString item = itemName.split(",")[0];
        QString loc = itemName.split(",")[1];
        return this->barterConfig->getItem(item, loc, copy);
    }
    else
        return nullptr;
}

//------------------------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------------------------
GameImage* ConfigSerializer::getImage(QString imageName, QString type, bool copy)
{
    if(type=="Ui")
    {
        if(this->imageObjects.contains(imageName))
        {
            if(copy)
            {
                return new GameImage(*this->imageObjects[imageName]);
            }
            else
                return this->imageObjects[imageName];
        }
        return nullptr;
    }
    else if(type=="Processing")
    {

        return this->processConfig->getImage(imageName, copy);

    }
    else if(type=="Bartering")
    {

        return this->barterConfig->getImage(imageName, copy);
    }

    return nullptr;
}

//------------------------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------------------------
ProcessConfig* ConfigSerializer::getProcessConfig()
{
    return this->processConfig;
}

//------------------------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------------------------
BarterConfig* ConfigSerializer::getBarterConfig()
{
    return this->barterConfig;
}
