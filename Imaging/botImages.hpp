#ifndef BOTIMAGES_HPP
#define BOTIMAGES_HPP

#include <windows.h>
#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <uiOutput.hpp>

using namespace std;
using namespace cv;

class BotImages
{
    protected:
        Ui_Output *ui_output;

    public:
        BotImages(){};
        void setUiOutput(Ui_Output *ui);
};

#endif // BOTIMAGES_HPP
