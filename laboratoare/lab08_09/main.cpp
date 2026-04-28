#include <iostream>

#include "repo/RepoProduseFile.h"
#include "service/ServiceProduse.h"
#include "ui/UI.h"

using namespace std;

int main()
{
    // initializare
    RepoProduseFile repo("produse.txt");
    CosCumparaturi cos;
    ProdusValidator validator;
    ServiceProduse srv(repo, cos, validator);
    const UI ui(srv);

    ui.run();

    return 0;
}
