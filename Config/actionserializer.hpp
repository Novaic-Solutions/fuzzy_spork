/*
 *
 * File:   actionserializer.hpp
 * Author: jbolt
 * Description:   Responsible for serializing and loading the actions.json file into usable QMaps.
 *                This will hold the different task sets that are looped over for a given lifeskill.
 *
*/
#ifndef ACTIONSERIALIZER_HPP
#define ACTIONSERIALIZER_HPP

#include "json/value.h"
#include "json/reader.h"
#include <sstream>
#include <fstream>
#include <QString>
#include <QMap>
#include <QQueue>
#include <QVector>
//#include "Data/workerset.hpp"
#include "DataObjects.hpp"
#include "Config/configserializer.hpp"
#include "Actions/Action.hpp"
#include "Actions/ImageAction.hpp"
#include "Actions/MouseAction.hpp"
#include "Actions/KeyboardAction.hpp"
#include "Actions/ConditionalAction.hpp"
#include "Actions/monitoraction.hpp"



class ActionSerializer
{

    private:
        int counter;
        QString fileLocation;
        Json::Value config;
        QMap<QString, LifeSkillSet*> lifeskillMapping;
        ConfigSerializer *confSerializer;

        //-------------------
        // Functions
        //-------------------
        Json::Value readJsonFile();
        Action* filterAction(Json::Value actn);


    public:
        ActionSerializer();
        ActionSerializer(QString fileLocation, ConfigSerializer *confSerializer);
        ~ActionSerializer();

        // Load the json data into actionMapping
        void load();
        LifeSkillSet* getLifeSkillSet(QString lifeSkillSet);
        TaskSet* getTaskSet(QString tSet);
        QMap<QString, QString> getNextSetCond(QString workType);
};

#endif // ACTIONSERIALIZER_HPP
