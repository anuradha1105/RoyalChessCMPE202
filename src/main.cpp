#include "MainWindow.h"
#include <QApplication>

int main(int argc, char* argv[]){
    qputenv("QTFRAMEWORK_BYPASS_LICENSE_CHECK","1");
    QApplication app(argc,argv);
    app.setApplicationName("Royal Chess");
    MainWindow w;
    w.show();
    return app.exec();
}
