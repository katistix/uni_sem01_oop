//
// Created by paultal on 02.04.2026.
//

#include "UI.h"
#include "../exceptions/RepositoryException.h"
#include "../validators/ProdusValidator.h"
#include <iostream>
#include <limits>
#include <cstring>

#include "../utils/ProdusComparators.h"

using std::cin;
using std::cout;

void UI::printMenu()
{
    cout << "Comenzi disponibile:\n";
    cout << "1. Adaugare produs\n";
    cout << "2. Afiseaza toate produsele\n";
    cout << "3. Sterge produs\n";
    cout << "4. Update produs\n";
    cout << "5. Sorteaza produse\n";
    cout << "6. Filtreaza produse\n";
    cout << "7. Statistica numar produse per producator\n";
    cout << "8. Undo\n";
    cout << "9. Incarca date dummy\n";
    cout << "-----------------------------\n";
    cout << "11. Adauga produs in cos dupa nume\n";
    cout << "12. Goleste cosul\n";
    cout << "13. Afiseaza produsele din cos\n";
    cout << "14. Genereaza cos aleator\n";
    cout << "15. Export cos in fisier CSV\n";
    cout << "0. Iesire\n";
    cout << ">>> ";

}

void UI::cmd_adauga() const
{
    cout << "ADAUGARE PRODUS:\n";

    int id;
    cout << "Introducere ID: ";
    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "ID invalid!\n";
        return;
    }

    char nume[100];
    cout << "Introducere nume: ";
    cin >> nume;

    char tip[100];
    cout << "Introducere tip: ";
    cin >> tip;

    double pret;
    cout << "Introducere pret: ";
    if (!(cin >> pret))
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Pret invalid!\n";
        return;
    }

    char producator[100];
    cout << "Introducere producator: ";
    cin >> producator;

    try
    {
        this->srv.add(id, nume, tip, pret, producator);
        cout << "Produs adaugat cu succes!\n";
    }
    catch (const RepositoryException& e)
    {
        cout << "Eroare: " << e.what() << "\n";
    }
    catch (const ValidationException& e)
    {
        cout << "Eroare validare: " << e.getMessage() << "\n";
    }
}

void UI::cmd_show_all() const
{
    const auto& produse = this->srv.getAllProduse();
    for (const auto& i : produse)
    {
        cout << i << "\n";
    }
}

void UI::cmd_sterge() const
{
    cout << "ID-ul produsului de sters: ";
    int id;
    cin >> id;
    try
    {
        this->srv.sterge(id);
        cout << "Produs sters cu succes!\n";
    }
    catch (const RepositoryException& e)
    {
       cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::cmd_update() const
{
    cout << "UPDATE PRODUS:\n";


    int id;
    cout << "Introducere ID: ";
    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "ID invalid!\n";
        return;
    }

    char nume[100];
    cout << "Introducere nume: ";
    cin >> nume;

    char tip[100];
    cout << "Introducere tip: ";
    cin >> tip;

    double pret;
    cout << "Introducere pret: ";
    if (!(cin >> pret))
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Pret invalid!\n";
        return;
    }

    char producator[100];
    cout << "Introducere producator: ";
    cin >> producator;

    try
    {
        this->srv.update(id, nume, tip, pret, producator);
        cout << "Produs actualizat cu succes!\n";
    }
    catch (const RepositoryException& e)
    {
        cout << "Eroare: " << e.what() << "\n";
    }
    catch (const ValidationException& e)
    {
        cout << "Eroare validare: " << e.getMessage() << "\n";
    }

}

void UI::cmd_undo() const {
    try {
        this->srv.undo();
        cout << "Undo realizat cu succes!\n";
    } catch (const RepositoryException& e) {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::cmd_sort() const
{
    cout << "SORTARE:\n";
    cout << "1. Sortare in functie de Pret\n";
    cout << "2. Sortare in functie de Nume\n";
    cout << "3. Sortare in functie de ID\n";
    cout << ">>> ";

    int option;
    cin >> option;

    std::vector<Produs> sorted;
    switch (option)
    {
        case 1:
            sorted = this->srv.getSorted(&cmpByPret);
            break;
        case 2:
            sorted = this->srv.getSorted(&cmpByName);
            break;
        case 3:
            sorted = this->srv.getSorted(&cmpById);
            break;
        default:
            cout << "optiune invalida!\n";
            return;
    }

    for (const auto& p : sorted)
    {
        cout << p << "\n";
    }
}

void UI::cmd_load_dummy() const
{
    try {
        this->srv.add(1, "Laptop", "Electronice", 3499.99, "Dell");
        this->srv.add(2, "Tricou", "Imbracaminte", 49.99, "Zara");
        this->srv.add(3, "Cafea", "Alimente", 29.99, "Lavazza");
        this->srv.add(4, "Telefon", "Electronice", 2999.99, "Samsung");
        this->srv.add(5, "Pantofi", "Imbracaminte", 199.99, "Nike");
        cout << "Date dummy incarcate cu succes!\n";
    }
    catch (const RepositoryException& e)
    {
        cout << "Eroare: " << e.what() << "\n";
    }
    catch (const ValidationException& e)
    {
        cout << "Eroare validare: " << e.getMessage() << "\n";
    }
}

void UI::cmd_filter() const
{
    cout << "FILTRARE:\n";
    cout << "1. Filtrare dupa pret minim\n";
    cout << "2. Filtrare dupa tip\n";
    cout << ">>> ";

    int option;
    cin >> option;

    std::vector<Produs> filtered;
    switch (option)
    {
        case 1:
        {
            double pretMin;
            cout << "Pret minim: ";
            if (!(cin >> pretMin))
            {
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                cout << "Pret invalid!\n";
                return;
            }
            filtered = this->srv.getFiltered([pretMin](const Produs& p) {
                return p.getPret() >= pretMin;
            });
            break;
        }
        case 2:
        {
            char tip[100];
            cout << "Tip: ";
            cin >> tip;
            filtered = this->srv.getFiltered([tip](const Produs& p) {
                return strcmp(p.getTip(), tip) == 0;
            });
            break;
        }
        default:
            cout << "optiune invalida!\n";
            return;
    }

    for (const auto & i : filtered)
    {
        cout << i << "\n";
    }
}

void UI::cmd_statistica_producatori() const
{
    const auto statistica = this->srv.getNumarProdusePerProducator();

    if (statistica.empty())
    {
        cout << "Nu exista produse inregistrate.\n";
        return;
    }

    for (const auto& [producator, nrProduse] : statistica)
    {
        cout << producator << " -> " << nrProduse << " produse\n";
    }
}

void UI::cmd_cos_add() const
{
    char nume[100];
    cout << "Numele produsului de adaugat in cos: ";
    cin >> nume;

    try
    {
        this->srv.cos_add_by_name(nume);
        cout << "Produs adaugat in cos cu succes!\n";
        cout << "Pret total cos: " << this->srv.cos_total() << "\n";
    }
    catch (const RepositoryException& e)
    {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::cmd_cos_goleste() const
{
    this->srv.cos_goleste();
    cout << "Cos golit cu succes!\n";
    cout << "Pret total cos: " << this->srv.cos_total() << "\n";
}

void UI::cmd_cos_generate() const
{
    int n;
    cout << "Numarul total de produse din cos: ";
    if (!(cin >> n))
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Numar invalid!\n";
        return;
    }

    try
    {
        this->srv.cos_generate(n);
        cout << "Cos generat cu succes!\n";
        cout << "Pret total cos: " << this->srv.cos_total() << "\n";
    }
    catch (const RepositoryException& e)
    {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::cmd_cos_show_all() const
{
    const auto& produseDinCos = this->srv.cos_get_all();

    if (produseDinCos.empty())
    {
        cout << "Cosul este gol.\n";
        cout << "Pret total cos: " << this->srv.cos_total() << "\n";
        return;
    }

    for (const auto& produs : produseDinCos)
    {
        cout << produs << "\n";
    }

    cout << "Pret total cos: " << this->srv.cos_total() << "\n";
}

void UI::cmd_cos_export() const {
    cout << "Nume fisier (.csv): ";
    std::string filename;
    cin >> filename;

    try {
        this->srv.cos_export_csv(filename);
        cout << "Export realizat cu succes in " << filename << "\n";
    } catch (const RepositoryException& e) {
        cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::run() const
{
    bool shouldExit = false;
    int cmd;
    while (!shouldExit)
    {
        printMenu();

        // read user inputs
        if (!(cin >> cmd))
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "comanda invalida!\n";
            continue;
        }
        try
        {
            switch (cmd)
            {
            case 1:
                this->cmd_adauga();
                break;
            case 2:
                this->cmd_show_all();
                break;
            case 3:
                this->cmd_sterge();
                break;
            case 4:
                this->cmd_update();
                break;
            case 5:
                this->cmd_sort();
                break;
            case 6:
                this->cmd_filter();
                break;
            case 7:
                this->cmd_statistica_producatori();
                break;
            case 8:
                this->cmd_undo();
                break;
            case 9:
                this->cmd_load_dummy();
                break;
            case 11:
                this->cmd_cos_add();
                break;
            case 12:
                this->cmd_cos_goleste();
                break;
            case 13:
                this->cmd_cos_show_all();
                break;
            case 14:
                this->cmd_cos_generate();
                break;
            case 15:
                this->cmd_cos_export();
                break;
            case 0:
                cout << "good bye!\n";
                shouldExit=true;
                break;
            default:
                cout << "comanda invalida!\n";
                break;
            }
        }
        catch (const RepositoryException& e)
        {
            cout << "Eroare: " << e.what() << "\n";
        }

        cin.ignore();

    }
}
