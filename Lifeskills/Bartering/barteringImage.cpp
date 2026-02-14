#include <Lifeskills/Bartering/barteringImage.hpp>

BarterImage::BarterImage(RECT searchArea, double thresh, string grade, string itemName): GameImage(searchArea, thresh)
{
    this->itemGrade = grade;
    this->itemName = itemName;
    this->initialized = true;
}

BarterImage::BarterImage(string imgName, double thresh, string grade, string itemName): GameImage(imgName, thresh)
{
    this->itemGrade = grade;
    this->itemName = itemName;
    this->initialized = true;
}

BarterImage::BarterImage(RECT searchArea, string imgName, double thresh, string grade, string itemName): GameImage(searchArea, imgName, thresh)
{
    this->itemGrade = grade;
    this->itemName = itemName;
    this->initialized = true;
}

string BarterImage::getItemName()
{
    return this->itemName;
}

string BarterImage::getItemGrade()
{
    return this->itemGrade;
}
