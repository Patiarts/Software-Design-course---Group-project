#include "mainwindow.h"
#include "app_controller.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    
    // Create and connect the controller
    AppController controller(&a);
    controller.setMainWindow(&w);
    
    w.show();
    return a.exec();
}
