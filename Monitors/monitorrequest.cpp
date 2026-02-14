#include "monitorrequest.hpp"

MonitorRequest::MonitorRequest()
{
    this->m_type = -1;
    this->m_image = nullptr;
    this->m_name = "";

}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
MonitorRequest::MonitorRequest(const MonitorRequest &other)
{
    this->m_image = new GameImage(*other.m_image);
    this->m_type = other.m_type;
    this->m_name = other.m_name;
}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
MonitorRequest::MonitorRequest(QString name, int type, GameImage* image)
{
    this->m_name = name;
    this->m_type = type;
    this->m_image = image;
}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
MonitorRequest::~MonitorRequest()
{
    delete this->m_image;
}



//----------------------------------------------------------------------------------------------------------
//  Performs the check for the monitor request.
//----------------------------------------------------------------------------------------------------------
bool MonitorRequest::performCheck(MonitorEvent* evnt)
{
    /*
     *  Would need a switch statement or a series of if statements here
     *  to check the m_type of the request to determine exactly what it is supposed
     *  to be looking for.
     */


    // CHECK THE MONITOR_REQUEST_TYPE enumerator
    // and determine what needs to tbe done here.
    //
    // appear -> just wait until it appears.
    // disappear -> wait for it to show up then go bye bye.
    // moved -> find it, then wait for it to move locations.
    bool check = false;
    POINT coords;
    switch (this->m_type)
    {
        case MREQ_IMAGE_APPEARED:
            coords = this->imgSearch.findImage(*this->m_image, false);
            if(coords.x != 0 && coords.y != 0)
            {
                check = true;
                evnt->setMidPoint(coords);
                evnt->setArea(this->m_image->getSearchArea());
            }
            break;

        case MREQ_IMAGE_DISAPPEARED:
            coords = this->imgSearch.findImage(*this->m_image, false);
            if(coords.x == 0 && coords.y == 0)
            {
                check = true;
                evnt->setMidPoint(coords);
                evnt->setArea(this->m_image->getSearchArea());
            }
            break;

        case MREQ_IMAGE_MOVED:
            //TODO: Implement this later on.
            break;


        default:
            break;

    }
    return check;
}


//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
int MonitorRequest::getType()
{
    return this->m_type;
}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
GameImage* MonitorRequest::getImage()
{
    return this->m_image;
}
