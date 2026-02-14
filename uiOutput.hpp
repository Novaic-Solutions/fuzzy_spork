#ifndef UIOUTPUT_HPP
#define UIOUTPUT_HPP

#include <QObject>
#include <QPixmap>
#include <iostream>
#include <opencv2/core.hpp>
#include "opencv2/imgproc.hpp"
#include <ui_mainwindow.h>


using namespace cv;

class Ui_Output : public QObject
{
    Q_OBJECT

    private:
        Ui::MainWindow *uiObject;
        QString currentTask;
        QString currentItem;
        QString currentGrade;
        QString currentParlay;
        QPixmap currentImageTemplate;
        QPixmap currentFoundImage;
        QPixmap createPixMap(Mat img);

    public:
        Ui_Output(Ui::MainWindow *ui);
        void setCurrentTask(std::string curTask);
        void setCurrentGrade(std::string itemGrade);
        void setCurrentItem(std::string itemName);
        void setCurrentParlay(int totalParlay);
        void addTaskOutput(QString text);
        void setImageTemplate(Mat img);
        void setImageFound(Mat img);

    signals:
        void setCurrentItemLabel(QString itemText);
        void setCurrentGradeLabel(QString gradeText);
        void setCurrentParlayLabel(QString parlayText);
        void setCurrentTaskLabel(QString taskText);
        void addTaskOutputField(QString text);
        void setImageTemplateLabel(QPixmap img);
        void setImageFoundLabel(QPixmap img);
};

#endif // UIOUTPUT_HPP
