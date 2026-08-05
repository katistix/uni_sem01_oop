#include <QApplication>
#include <QPushButton>

#include "ui/GUI.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    ConRepo repo("data.csv");
    ConService service(repo);
    GUI gui(service);
    gui.show();


    return QApplication::exec();
}
