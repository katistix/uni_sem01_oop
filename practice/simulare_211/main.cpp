#include <QApplication>
#include <QPushButton>
#include <QScreen>
#include <iostream>

#include "ui/GUI.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    RochieRepo repo("example.csv");
    Service srv(repo);

    GUI gui(srv);
    gui.show();
    return QApplication::exec();
}
