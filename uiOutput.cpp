#include <uiOutput.hpp>

Ui_Output::Ui_Output(Ui::MainWindow *ui)
{
    this->uiObject = ui;
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
void Ui_Output::setCurrentGrade(std::string itemGrade)
{
    emit setCurrentGradeLabel(QString::fromStdString(itemGrade));
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
void Ui_Output::setCurrentItem(std::string itemName)
{
    emit setCurrentItemLabel(QString::fromStdString(itemName));
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
void Ui_Output::setCurrentParlay(int totalParlay)
{
    emit setCurrentParlayLabel(QString::fromStdString(std::to_string(totalParlay)));
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
void Ui_Output::setCurrentTask(std::string curTask)
{
    currentTask = QString::fromStdString(curTask);
    emit setCurrentTaskLabel(currentTask);
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
void Ui_Output::addTaskOutput(QString text)
{
    emit addTaskOutputField(text);
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
void Ui_Output::setImageTemplate(Mat img)
{
    this->currentImageTemplate = this->createPixMap(img);

    if(this->currentImageTemplate.isNull())
    {
        return;
    }
    emit setImageTemplateLabel(this->currentImageTemplate);
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
void Ui_Output::setImageFound(Mat img)
{
    this->currentFoundImage = this->createPixMap(img);

    if(this->currentFoundImage.isNull())
    {
        return;
    }
    emit setImageFoundLabel(this->currentFoundImage);
}
//8888888888888888888888888888888888888888888888888888888888888888888888888
//
//8888888888888888888888888888888888888888888888888888888888888888888888888
QPixmap Ui_Output::createPixMap(Mat img)
{
    if(img.channels() == 0)
    {
        this->addTaskOutput(QString::fromStdString("ERROR: Could not create pixmap. Mat empty."));
    }

    Mat temp;
    cv::cvtColor(img, temp, cv::COLOR_BGR2RGB);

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
