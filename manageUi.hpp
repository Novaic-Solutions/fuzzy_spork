/*#ifndef MANAGEUI_HPP
#define MANAGEUI_HPP

#include "ui_mainwindow.h"
#include <opencv2/core.hpp>
#include <iostream>

using namespace std;
using namespace cv;

class ManageUi
{
    private:
        Ui::MainWindow *ui;

    public:
        ManageUi(){};
        ManageUi(Ui::MainWindow *ui);
        void setImageTemplate(Mat img);
        void setImageFound(Mat img);
        void setCurrentTask(string currentTask);
        void addOutput(string text);
        QPixmap createPixMap(Mat img, QSize size);
};

#endif // MANAGEUI_HPP
*/
