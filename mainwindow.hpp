#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include <QTextEdit>
#include <QDir>
#include "Config/configserializer.hpp"
#include "Config/actionserializer.hpp"
#include "datacreate.hpp"
#include "Runners/worker.hpp"


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT


    public:
        MainWindow(QWidget *parent = nullptr);
        ~MainWindow();


    private:
        Ui::MainWindow      *ui;

        ConfigSerializer    *confSerializer;
        ActionSerializer    *actnSerializer;
        DataCreate          *dataCreate;

        Worker              *worker;

        void createTaskRequest();
        void setRequestItems(TaskRequest &req);

    signals:
        void sendNewTaskRequest(TaskRequest* newReq);
        void manageWorker(ManageRunner manageState);


    private slots:
        // Slots for interacting with the running worker thread
        void on_startButton_clicked();
        void on_stopButton_clicked();
        void pauseButtonClicked();
        void resumeButtonClicked();
        void initConfigClicked();

        // Slots for chaning the UI
        void workerFinished();

        // Slots for interacting with the UI
        void lifeskillActionIndexChange(int index);
        void lifeskillTabIndexChange(int index);
        void appendOutputArea(QString text);

        void addImageTemplateLabel(QPixmap image);
        void addImageFoundLabel(QPixmap image);
        void addCurrentTaskLabel(QString text);
        void addCurrentItemLabel(QString text);
};
#endif // MAINWINDOW_HPP
