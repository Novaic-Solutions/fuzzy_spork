#include "monitorevent.hpp"

MonitorEvent::MonitorEvent()
{

}

MonitorEvent::~MonitorEvent()
{

}

MonitorEvent::MonitorEvent(const MonitorEvent &other)
{
    this->m_area = other.m_area;
    this->m_image = other.m_image;
    this->m_dependency = other.m_dependency;
    this->m_midPoint = other.m_midPoint;
    this->m_type = other.m_type;
    this->m_name = other.m_name;
}

MonitorEvent::MonitorEvent(RECT area, POINT midPoint, int type, QString image, QString name, QString dep)
{
    this->m_area = area;
    this->m_midPoint = midPoint;
    this->m_dependency = dep;
    this->m_type = type;
    this->m_image = image;
    this->m_name = name;
}

QString MonitorEvent::dependency()
{
    return this->m_dependency;
}

RECT MonitorEvent::area()
{
    return this->m_area;
}

POINT MonitorEvent::midPoint()
{
    return this->m_midPoint;
}

int MonitorEvent::type()
{
    return this->m_type;
}

QString MonitorEvent::image()
{
    return this->m_image;
}

QString MonitorEvent::name()
{
    return this->m_name;
}

QString MonitorEvent::toString()
{
    QString output = "Type: " + QString::number(this->m_type) + "\n";
    output += "Image: " + this->m_image + "\n";
    output += "Area: " + QString::number(this->m_area.left) + ", " + QString::number(this->m_area.top) + ", " + QString::number(this->m_area.right) + ", " + QString::number(this->m_area.bottom) + "\n";
    output += "Mid Point: " + QString::number(this->m_midPoint.x) + ", " + QString::number(this->m_midPoint.y) + "\n";
    return output;
}


void MonitorEvent::setArea(RECT foundArea)
{
    this->m_area = foundArea;
}

void MonitorEvent::setMidPoint(POINT midPoint)
{
    this->m_midPoint = midPoint;
}
