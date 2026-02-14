/*#include <Settings/processingConfig.hpp>


ProcessingSettings::ProcessingSettings(string fileLocation): BotSettings(fileLocation)
{
    this->populateProcessing(this->readJsonFile());
}

void ProcessingSettings::populateProcessing(Json::Value config)
{
    auto configItem = config["process"];
    auto processingPriority = config["process"]["priority"];
    auto processingCombo = config["process"]["combo_materials"];

    this->processingType = configItem["type"].asString();

    for (auto const& id : processingPriority.getMemberNames())
    {
        auto prioArr = processingPriority[id];
        for (auto const& txt : prioArr)
        {
            this->processingConfig["priority"][id].push_back(txt.asString());
        }
    }

    for (auto const& id : processingCombo.getMemberNames())
    {
        auto comboArr = processingCombo[id];

        for(auto const& txt : comboArr)
        {
            this->processingConfig["combo_materials"][id].push_back(txt.asString());
        }
    }
}

string ProcessingSettings::getProcessingType()
{
    return this->processingType;
}

map<string,map<string,list<string>>> ProcessingSettings::getProcessingConfig()
{
    return this->processingConfig;
}
*/
