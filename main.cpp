#include <QApplication>
#include "mainwindow.hpp"
#include "winuser.h"
#include "Imaging/imageSearch.hpp"
//#include "Inputs/mouse.hpp"
//#include "Actions/actionspawner.hpp"


int main(int argc, char *argv[])
{
    // Create Pointers
    //ImageSearch *imgSearch = new ImageSearch();
    //MouseFunctions *mouse = new MouseFunctions();
    //KeyboardFunctions *keybd = new KeyboardFunctions();
    //BotSettings *config = new BotSettings();
    //eventRunner *runner = new eventRunner("EventThread");

    //actionspawner *spawner = new actionspawner(runner, config, mouse, keybd, imgSearch);

    //config->initConfig(QDir::currentPath().toStdString()+"\\config.json");

    QApplication a(argc, argv);
    MainWindow w;

    w.show();
    return a.exec();
}

/*
 *
 * Screen reader thread, could emit signals or events when it picks up that an image is now on the screen
 * and what image it is
 * Could be useful for bartering to show when the menu is available, or processing for overweight.
 *
 * It would run along side the thread performing the actions like process until the bar goes away
 *
 */
