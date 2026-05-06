#include <iostream>
#include <memory>
#include <string>
#include <QtWidgets/QApplication>

#include "repo/RepoAbstract.h"
#include "repo/RepoProduse.h"
#include "repo/RepoProduseFile.h"
#include "repo/RepoMap.h"
#include "service/ServiceProduse.h"
#include "ui/UI.h"
#include "ui/GUI.h"

using namespace std;

int main(int argc, char* argv[])
{
    // initializare
    cout << "Alege repository:\n";
    cout << "1. RepoProduse\n";
    cout << "2. RepoProduseFile\n";
    cout << "3. RepoMap\n";
    cout << ">>> ";

    int optiune;
    cin >> optiune;

    unique_ptr<RepoAbstract> repo;
    switch (optiune)
    {
        case 1:
            repo = make_unique<RepoProduse>();
            break;
        case 2:
        {
            string filename;
            cout << "Nume fisier: ";
            cin >> filename;
            repo = make_unique<RepoProduseFile>(filename);
            break;
        }
        case 3:
        {
            double probabilitate;
            cout << "Probabilitate eroare [0, 1]: ";
            cin >> probabilitate;
            repo = make_unique<RepoMap>(probabilitate);
            break;
        }
        default:
            cout << "Optiune invalida! Se foloseste RepoProduse.\n";
            repo = make_unique<RepoProduse>();
            break;
    }

    CosCumparaturi cos;
    ProdusValidator validator;
    ServiceProduse srv(*repo, cos, validator);
    
    cout << "Alege interfata:\n";
    cout << "1. Consola\n";
    cout << "2. GUI\n";
    cout << ">>> ";
    int uiOptiune;
    cin >> uiOptiune;
    
    if (uiOptiune == 1) {
        const UI ui(srv);
        ui.run();
    } else {
        QApplication app(argc, argv);
        GUI gui(srv);
        gui.show();
        return app.exec();
    }

    return 0;
}
