#ifndef MONITORREQUEST_HPP
#define MONITORREQUEST_HPP


#include <windows.h>
#include <QMetaType>
#include <QString>
//#include "DataObjects.hpp"
#include "Monitors/monitorevent.hpp"
#include "Imaging/gameImage.hpp"
#include "Imaging/imageSearch.hpp"

enum MONITOR_REQUEST_TYPE
{
    MREQ_IMAGE_APPEARED,
    MREQ_IMAGE_DISAPPEARED,
    MREQ_IMAGE_MOVED
};

class MonitorRequest
{

    public:
        MonitorRequest();
        ~MonitorRequest();
        MonitorRequest(const MonitorRequest &other);
        MonitorRequest(QString name, int type, GameImage* image);


        // This will all be replaced with GameImage objects, etc.
        int getType();
        QString getName();
        GameImage* getImage();

        // Might cause an issue since it isnt constant
        bool performCheck(MonitorEvent* evnt);


    private:
        ImageSearch imgSearch = ImageSearch();
        GameImage* m_image;
        int m_type;
        QString m_name;

        bool checkImageAppeared();
        bool checkImageDisappeared();
        bool checkImageMoved();
};


Q_DECLARE_METATYPE(MonitorRequest);

#endif // MONITORREQUEST_HPP
