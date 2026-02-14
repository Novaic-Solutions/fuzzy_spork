
#include "mainwindow.hpp"
#include "ui_mainwindow.h"// <-- generated from the UI form by the "uic"
#include <QCheckBox>


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QString configLocation = "D:\\Programming\\Projects\\BDO_BOT\\bdo_bot";


    confSerializer= new ConfigSerializer(configLocation);
    actnSerializer= new ActionSerializer(configLocation, confSerializer);
    dataCreate = new DataCreate(confSerializer, actnSerializer);
    worker = new Worker(dataCreate);

    //---------------------------
    //   Connections
    //---------------------------

    //--------------
    // Threads
    //--------------
    connect(this->worker, &Worker::finished, this, &QObject::deleteLater);
    connect(this->worker, &Worker::workFinished, this, &MainWindow::workerFinished);
    connect(this, &MainWindow::sendNewTaskRequest, this->worker, &Worker::newTaskRequest);
    connect(this, &MainWindow::manageWorker, this->worker, &Worker::manageWorker);

    //--------------
    //  UI
    //--------------
    connect(ui->pauseButton, &QPushButton::clicked, this, &MainWindow::pauseButtonClicked);
    connect(ui->resumeButton, &QPushButton::clicked, this, &MainWindow::resumeButtonClicked);
    connect(ui->startButton, &QPushButton::pressed, this, &MainWindow::on_startButton_clicked);
    connect(ui->initConfig, &QPushButton::clicked, this, &MainWindow::initConfigClicked);
    connect(ui->processingType, &QComboBox::currentIndexChanged, this, &MainWindow::lifeskillActionIndexChange);
    connect(ui->choiceTabs, &QTabWidget::currentChanged, this, &MainWindow::lifeskillTabIndexChange);

    //---------------------------
    // Worker Signals
    //---------------------------
    connect(this->worker, &Worker::setCurrentItemLabel, this, &MainWindow::addCurrentItemLabel);
    connect(this->worker, &Worker::setCurrentTaskLabel, this, &MainWindow::addCurrentTaskLabel);
    connect(this->worker, &Worker::setItemAreaImage, this, &MainWindow::addImageFoundLabel);
    connect(this->worker, &Worker::setSearchAreaImage, this, &MainWindow::addImageTemplateLabel);
    connect(this->worker, &Worker::workFinished, this, &MainWindow::workerFinished);
    connect(this->worker, &Worker::sendOutput, this, &MainWindow::appendOutputArea);

    connect(this->confSerializer, &ConfigSerializer::sendOutput, this, &MainWindow::appendOutputArea);

    worker->start();
}

//-----------------------------------------------------------------------------
//
//              Destructor
//
//-----------------------------------------------------------------------------
MainWindow::~MainWindow()
{
    delete worker;
    delete dataCreate;
    delete confSerializer;
    delete actnSerializer;
    delete ui;
}



//-----------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//
//              Create and Emit a new Task Request
//
//-----------------------------------------------------------------------------
void MainWindow::createTaskRequest()
{
    QList<QCheckBox*> checkBoxes;
    TaskRequest* tReq = new TaskRequest();

    // Set the work type
    switch(ui->choiceTabs->currentIndex())
    {
        case TST_PROCESSING:
            tReq->workType = "Processing";
            checkBoxes = ui->processingOptions->findChildren<QCheckBox*>();
            break;

        case TST_BARTERING:
            tReq->workType = "Bartering";
            checkBoxes = ui->barteringTab->findChildren<QCheckBox*>();
            break;

        case TST_GATHERING:
            tReq->workType = "Gathering";
            break;

        default:
            tReq->workType = "Processing";
            checkBoxes = ui->processingOptions->findChildren<QCheckBox*>();
            break;
    }

    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    //!  HERE THERE NEEDS TO BE A CHECK FOR EACH TYPE OF WORK
    //!  BECAUSE PROCESSING ITEMS ARE CHECK BOXES, BUT BARTER
    //!  ITEMS WILL DIFFER DEPENDING ON THAT ROUND OF PARLAY
    //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    // Set Item Names
    for( QCheckBox* chkbx : checkBoxes)
    {
        if(!chkbx->isChecked())
            continue;

        QString itemName = chkbx->text();
        itemName.replace(" ", "_");
        tReq->items.append(itemName);
    }

    emit sendNewTaskRequest(tReq);
}



//-----------------------------------------------------------------------------
//
//              The current selected tab changes
//
//-----------------------------------------------------------------------------
void MainWindow::lifeskillTabIndexChange(int index)
{
    switch(index)
    {
        case 0:
            ui->currentParleyLabel->setDisabled(true);
            ui->label_CurParley->setDisabled(true);
            ui->currentGradeLabel->setDisabled(true);
            ui->label_CurGrade->setDisabled(true);
            break;

        case 1:
            ui->currentParleyLabel->setEnabled(true);
            ui->label_CurParley->setEnabled(true);
            ui->currentGradeLabel->setEnabled(true);
            ui->label_CurGrade->setEnabled(true);
            break;
    }
}

//-----------------------------------------------------------------------------
//
//              Change the menu whenever an item is selected from the dropdown
//
//-----------------------------------------------------------------------------
void MainWindow::lifeskillActionIndexChange(int index)
{
    int currentOption = ui->processingOptions->currentIndex();
    auto previousOption = ui->processingOptions->widget(currentOption);
    previousOption->setDisabled(true);
    auto newOption = ui->processingOptions->widget(index);
    newOption->setEnabled(true);
    ui->processingOptions->setCurrentIndex(index);
}

//-----------------------------------------------------------------------------
//
//              Start the bot when the start button is clicked.
//
//-----------------------------------------------------------------------------
void MainWindow::on_startButton_clicked()
{
    ui->stopButton->setEnabled(true);
    ui->startButton->setEnabled(false);
    ui->pauseButton->setEnabled(true);
    ui->resumeButton->setEnabled(false);
    ui->initConfig->setEnabled(false);

    // send to datacreate->createTaskRequest
    // send the task req to worker
    // worker sends to datacreate to populate the image actions
    // for the tasksets
    // loop in worker til monitor event



    for(int i=0; i <= 5; i++)
    {
        QString text = "Starting in: "+QString::number(5-i);
        ui->outputField->appendPlainText(text);
        QCoreApplication::processEvents();
        Sleep(1000);
    }

    //emit sendNewTaskRequest(dataCreate->createTaskRequest(this->ui));
    this->createTaskRequest();
}

//-----------------------------------------------------------------------------
//
//              Stop the bot and clear the queue
//
//-----------------------------------------------------------------------------
void MainWindow::on_stopButton_clicked()
{
    ui->stopButton->setEnabled(false);
    ui->startButton->setEnabled(true);
    ui->pauseButton->setEnabled(false);
    ui->resumeButton->setEnabled(false);
    ui->initConfig->setEnabled(true);
    emit manageWorker(ManageRunner("stop", true));
}

//-----------------------------------------------------------------------------
//
//              Pause the bot with queue intact
//
//-----------------------------------------------------------------------------
void MainWindow::pauseButtonClicked()
{
    ui->stopButton->setEnabled(true);
    ui->startButton->setEnabled(false);
    ui->pauseButton->setEnabled(false);
    ui->resumeButton->setEnabled(true);
    emit manageWorker(ManageRunner("pause", true));
}

//-----------------------------------------------------------------------------
//
//              Resume the bot with queue intact
//
//-----------------------------------------------------------------------------
void MainWindow::resumeButtonClicked()
{
    ui->stopButton->setEnabled(true);
    ui->startButton->setEnabled(false);
    ui->pauseButton->setEnabled(false);
    ui->resumeButton->setEnabled(false);
    emit manageWorker(ManageRunner("pause", false));
}

//-----------------------------------------------------------------------------
//
//              Begin initializing the config.
//
//-----------------------------------------------------------------------------
void MainWindow::initConfigClicked()
{
    ui->stopButton->setEnabled(false);
    ui->startButton->setEnabled(true);
    ui->pauseButton->setEnabled(false);
    ui->resumeButton->setEnabled(false);

    confSerializer->load();
    actnSerializer->load();
}

//-----------------------------------------------------------------------------
//
//              Worker Thread has finished its TaskSets.
//
//-----------------------------------------------------------------------------
void MainWindow::workerFinished()
{
    ui->startButton->setEnabled(true);
    ui->stopButton->setEnabled(false);
    ui->pauseButton->setEnabled(false);
    ui->resumeButton->setEnabled(false);
    ui->initConfig->setEnabled(true);
}

//-----------------------------------------------------------------------------
//
//              Output to the Text Area
//
//-----------------------------------------------------------------------------
void MainWindow::appendOutputArea(QString text)
{
    ui->outputField->appendPlainText(text);
    QCoreApplication::processEvents();
}

//-----------------------------------------------------------------------------
//
//              Add Image to the Template Label
//
//-----------------------------------------------------------------------------
void MainWindow::addImageTemplateLabel(QPixmap image)
{
    ui->imageTemplateLabel->setPixmap(image);
    QCoreApplication::processEvents();
}

//-----------------------------------------------------------------------------
//
//              Add Image to the Found Label
//
//-----------------------------------------------------------------------------
void MainWindow::addImageFoundLabel(QPixmap image)
{
    ui->imageFoundLabel->setPixmap(image);
    QCoreApplication::processEvents();
}

//-----------------------------------------------------------------------------
//
//              Update Current Task Label
//
//-----------------------------------------------------------------------------
void MainWindow::addCurrentTaskLabel(QString text)
{
    ui->currentTaskLabel->setText(text);
    QCoreApplication::processEvents();
}

//-----------------------------------------------------------------------------
//
//              Update Current Item Label
//
//-----------------------------------------------------------------------------
void MainWindow::addCurrentItemLabel(QString text)
{
    ui->currentItemLabel->setText(text);
    QCoreApplication::processEvents();
}
