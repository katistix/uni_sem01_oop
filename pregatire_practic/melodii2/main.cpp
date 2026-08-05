#include <QApplication>
#include <QPushButton>

#include "gui/GUI.h"

int main(int argc, char* argv[])
{
    srand(time(NULL));
    QApplication a(argc, argv);

    RepoMelodii repo("melodii.csv");
    ServiceMelodii service(&repo);

    GUI gui(&service);

    gui.show();

    return QApplication::exec();
}
