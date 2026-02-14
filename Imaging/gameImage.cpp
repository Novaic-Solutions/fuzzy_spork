#include <Imaging/gameImage.hpp>


////------------------------------------------------------------------------------------------------
//				CONSTRUCTORS
////------------------------------------------------------------------------------------------------
GameImage::GameImage()
{
    this->matchThreshold = 0.0;
    this->initStatus = false;
}

//------------------------------------------------------------------------------------------------
GameImage::GameImage(const GameImage &other)
{
    this->imageName = other.imageName;
    this->itemName = other.itemName;
    this->imagePath = other.imagePath;
    this->matchThreshold = other.matchThreshold;
    this->searchArea = other.searchArea;
    this->dimensions = other.dimensions;
    this->cvObject = other.cvObject;
    this->initStatus = other.initStatus;
}

//------------------------------------------------------------------------------------------------
GameImage::GameImage(RECT searchArea, double thresh)
{
    this->searchArea = searchArea;
    this->matchThreshold = thresh;
    this->initStatus = true;
}

//------------------------------------------------------------------------------------------------
GameImage::GameImage(QString imgName, double thresh)
{
    this->setName(imgName);
    this->matchThreshold = thresh;
    this->cvObject = imread(imgName.toStdString(), IMREAD_COLOR);

    this->searchArea.left = 0L;
    this->searchArea.top = 0L;
    this->searchArea.right = GetSystemMetrics(SM_CXSCREEN);
    this->searchArea.bottom = GetSystemMetrics(SM_CYSCREEN);

    this->setDimensions();
    this->initStatus = true;
}

//------------------------------------------------------------------------------------------------
GameImage::GameImage(RECT searchArea, QString imgName, double thresh)
{
    this->matchThreshold = thresh;
    this->setName(imgName);
    this->cvObject = imread(imgName.toStdString(), IMREAD_COLOR);
    this->searchArea = searchArea;
    this->setDimensions();
    this->initStatus = true;
}

//------------------------------------------------------------------------------------------------
GameImage::GameImage(RECT searchArea, QString imgName, QString itemName, double thresh)
{
    this->matchThreshold = thresh;
    this->setName(imgName);
    this->itemName = itemName;
    this->cvObject = imread(imgName.toStdString(), IMREAD_COLOR);
    this->searchArea = searchArea;
    this->setDimensions();
    this->initStatus = true;
}

////------------------------------------------------------------------------------------------------
//					GETTERS AND SETTERS
////------------------------------------------------------------------------------------------------
POINT GameImage::getCenterPoint()
{
    POINT center;
    center.x = this->searchArea.left + this->searchArea.right/2;
    center.y = this->searchArea.top + this->searchArea.bottom/2;
    return center;
}

//------------------------------------------------------------------------------------------------
void GameImage::setDimensions()
{
    this->dimensions.left = 0L;
    this->dimensions.top = 0L;
    this->dimensions.right = this->cvObject.cols;
    this->dimensions.bottom = this->cvObject.rows;
}

//------------------------------------------------------------------------------------------------
RECT GameImage::getDimensions()
{
    return this->dimensions;
}

////------------------------------------------------------------------------------------------------
Mat GameImage::getCvObject()
{
    return this->cvObject;
}

//------------------------------------------------------------------------------------------------
QPixmap GameImage::getPixelMap()
{

    if(this->cvObject.channels() == 0)
    {
        return QPixmap();
    }

    Mat temp;
    cv::cvtColor(this->cvObject, temp, cv::COLOR_BGR2RGB);

    QPixmap mapping;
    mapping = QPixmap::fromImage( QImage((unsigned char*) temp.data,
                                        temp.cols,
                                        temp.rows,
                                        temp.step,
                                        QImage::Format_RGB888));
    if(temp.rows > 162 || temp.cols > 288)
    {
        QPixmap scaledMap;
        scaledMap = mapping.scaled(162, 288, Qt::KeepAspectRatio);

        return scaledMap;
    }
    return mapping;

}

////------------------------------------------------------------------------------------------------
void GameImage::setSearchArea(LONG left, LONG top, LONG right, LONG bottom)
{
     this->searchArea.left = left;
     this->searchArea.top = top;
     this->searchArea.right = right;
     this->searchArea.bottom = bottom;
}

//------------------------------------------------------------------------------------------------
void GameImage::setName(QString imageName)
{
     auto imgArr = imageName.split("/");
     this->imageName = imgArr[imgArr.size() -1];
     this->imageName = this->imageName.replace(QString(".png"), QString(""));
}

//------------------------------------------------------------------------------------------------
void GameImage::setSearchArea(RECT searchArea)
{
    this->searchArea = searchArea;
}

//------------------------------------------------------------------------------------------------
RECT GameImage::getSearchArea()
{
    return this->searchArea;
}

////------------------------------------------------------------------------------------------------

void GameImage::setImageName(QString imgName)
{
    this->setName(imgName);
    this->cvObject = imread(imgName.toStdString(), IMREAD_COLOR);
    this->setDimensions();
}

//------------------------------------------------------------------------------------------------
QString GameImage::getImageName()
{
    return this->imageName;
}

//------------------------------------------------------------------------------------------------
QString GameImage::getItemName()
{
    return this->itemName;
}

////------------------------------------------------------------------------------------------------
void GameImage::setThreshold(double thresh)
{
    this->matchThreshold = thresh;
}

//------------------------------------------------------------------------------------------------
double GameImage::getThreshold()
{
    return this->matchThreshold;
}

////------------------------------------------------------------------------------------------------
QString GameImage::printDimensions()
{
    /*
    cout << "Image Dimensions:::" << endl;
    cout << "left:   " << this->searchArea.left << endl;
    cout << "top:    " << this->searchArea.top << endl;
    cout << "right:  " << this->searchArea.right << endl;
    cout << "bottom: " << this->searchArea.bottom << endl;
    */
    QString left = QString::fromStdString(std::to_string(this->searchArea.left));
    QString top = QString::fromStdString(std::to_string(this->searchArea.top));
    QString right = QString::fromStdString(std::to_string(this->searchArea.right));
    QString bottom = QString::fromStdString(std::to_string(this->searchArea.bottom));
    QString output = "left:  ";
    output += left;
    output += "\n";
    output += "top:  ";
    output += top;
    output += "\n";
    output += "right: ";
    output += right;
    output += "\n";
    output += "bottom:  ";
    output += bottom;
    output += "\n";
    return output;
}

//------------------------------------------------------------------------------------------------
bool GameImage::getInitStatus()
{
    return this->initStatus;
}

//------------------------------------------------------------------------------------------------
QString GameImage::cvObjectDimensions()
{
    QString rows = QString::fromStdString(std::to_string(this->cvObject.rows));
    QString cols = QString::fromStdString(std::to_string(this->cvObject.cols));
    QString output = "::: Image Dimensions :::\n";
    output += "rows:  ";
    output += rows;
    output += "\n";
    output += "cols:  ";
    output += cols;
    output += "\n";
    return output;
}

//------------------------------------------------------------------------------------------------
QString GameImage::printAllInfo()
{

    QString output = "";
    output += this->printDimensions();
    output += this->cvObjectDimensions();
    return output;
}
