#ifndef MONITOREVENT_HPP
#define MONITOREVENT_HPP


#include <QMetaType>
#include <QString>
#include <windows.h>



class MonitorEvent
{
    public:
        MonitorEvent();
        ~MonitorEvent();
        MonitorEvent(const MonitorEvent &other);
        MonitorEvent(RECT area, POINT midPoint, int type, QString image, QString name, QString dep);

        RECT    area();
        POINT   midPoint();
        int     type();
        QString image();
        QString name();
        QString dependency();
        QString toString();

        void setArea(RECT foundArea);
        void setMidPoint(POINT midPoint);

    private:
        int m_type;
        QString m_dependency;
        QString m_image;
        QString m_name;
        RECT m_area;
        POINT m_midPoint;
};


Q_DECLARE_METATYPE(MonitorEvent);

#endif // MONITOREVENT_HPP
