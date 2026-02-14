
#ifndef ACTIONSERIALIZER_HPP
#define ACTIONSERIALIZER_HPP

#include "json/value.h"
#include "json/reader.h"
#include <sstream>
#include <fstream>
#include "QString"
#include "QMap"
#include "QQueue"
#include "QVector"
#include "DataObjects.hpp"
#include "Actions/Action.hpp"
#include "Actions/ImageAction.hpp"
#include "Actions/MouseAction.hpp"
#include "Actions/KeyboardAction.hpp"
#include "Actions/ConditionalAction.hpp"



class ActionSerializer
{

    private:
        int counter;
        QString fileLocation;
        Json::Value config;

        QMap<QString,map<QString,QVector<ActionObj*>>> actionMapping;
        QQueue<std::shared_ptr<ActionResult>>* resultEvents;
        QQueue<std::shared_ptr<ActionResult>>* managerResults;

        // Functions
        void sortActions();
        Json::Value readJsonFile();
        ActionLink createActionLink(Json::Value linkInfo);
        ActionObj* filterAction(Json::Value actn);


    public:
        ActionSerializer();
        ActionSerializer(QQueue<std::shared_ptr<ActionResult>>* resultEvents,
                         QQueue<std::shared_ptr<ActionResult>>* managerResults);

        // Load the json data into actionMapping
        void load();
        QVector<ActionObj*> getActions(QString action);
};

#endif // ACTIONSERIALIZER_HPP
