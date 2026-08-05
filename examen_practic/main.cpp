#include <QApplication>
#include <QPushButton>

#include "gui/GUI.h"
#include "repo/RepoUtilaje.h"
#include "service/ServiceUtilaje.h"
#include "teste/Teste.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    RepoUtilaje repo("utilaje.csv");
    ServiceUtilaje service(&repo);

    GUI gui(&service);


    gui.show();

    return QApplication::exec();
}
