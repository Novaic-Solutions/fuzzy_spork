/*#include "manageUi.hpp"

ManageUi::ManageUi(Ui::MainWindow *ui)
{
    this->ui = ui;
}

void ManageUi::setImageTemplate(Mat img)
{
    this->ui->imageTemplate->setPixmap(this->createPixMap(img, this->ui->imageTemplate->size()));
}

void ManageUi::setImageFound(Mat img)
{
    this->ui->imageFound->setPixmap(this->createPixMap(img, this->ui->imageFound->size()));
}

void ManageUi::addOutput(string text)
{
    QString output = QString::fromStdString(text+"\n");
    this->ui->outputField->moveCursor(QTextCursor::End);
    this->ui->outputField->insertPlainText(output);
    this->ui->outputField->moveCursor(QTextCursor::End);
}

QPixmap ManageUi::createPixMap(Mat img, QSize size)
{
    QPixmap mapping = QPixmap::fromImage(QImage((unsigned char*) img.data, img.cols, img.rows, QImage::Format_RGB888));
    if(img.cols > 162 || img.rows > 288)
    {
        QPixmap scaledMap = mapping.scaled(size, Qt::KeepAspectRatio, Qt::FastTransformation);
        return scaledMap;
    }
    return mapping;
}
*/
