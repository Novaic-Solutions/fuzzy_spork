#ifndef IMAGEACTION_HPP
#define IMAGEACTION_HPP

#include "Actions/action.hpp"
#include "Imaging/gameImage.hpp"
#include "Imaging/imageSearch.hpp"
#include "Inputs/mouse.hpp"
#include "DataObjects.hpp"



class ImageAction : public Action
{
    private:

        ImageSearch imgSearch = ImageSearch();
        MouseFunctions mouse = MouseFunctions();

        int scrollAmount = 0;
        QString button = QString();
        QString imgName = QString();
        GameImage* image = nullptr;
        bool returnData = false;

        // Actions
        void clickImage();
        bool checkImage();
        POINT findImage();
        bool clickScrollImage();


    public:
        ImageAction(const ImageAction &other);
        ImageAction(int aType, int aInfo);
        ImageAction(int aType, int aInfo, QString aButton);
        ImageAction(int aType, int aInfo, GameImage* aImage);
        ImageAction(int aType, int aInfo, GameImage* aImage, QString aButton);
        ~ImageAction();

        QString getImageName();
        GameImage* getImage();

        void setImage(GameImage* img);
        void setButton(QString btn);

        void execute() override;
        void displayInfo() override;
        void init(Json::Value actn) override;
};

#endif // IMAGEACTION_HPP
