#include <QApplication>
#include <QPushButton>

#include "gui/GUI.h"
#include "repo/StudentiRepo.h"
#include "service/StudentiService.h"
#include "tests/Tests.h"

int main(int argc, char* argv[])
{
    Tests::testAll();
    QApplication a(argc, argv);


    StudentiRepo repo("studenti.csv");
    StudentiService service(repo);

    GUI gui{service};
    gui.show();


    return QApplication::exec();
}
