#include <QApplication>
#include <QPushButton>

#include "gui/GUI.h"
#include "repo/RepoTractoare.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    RepoTractoare repo("tractoare.csv");
    ServiceTractoare service(&repo);

    GUI gui(&service);
    gui.show();
    return QApplication::exec();
}
