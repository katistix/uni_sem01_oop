//
// Created by Paul Tal on 24/06/2026.
//

#ifndef TRACTOARE_SERVICETRACTOARE_H
#define TRACTOARE_SERVICETRACTOARE_H
#include "../repo/RepoTractoare.h"


class ServiceTractoare
{
private:
    RepoTractoare* repo_;

public:
    explicit ServiceTractoare(RepoTractoare* repo)
        : repo_(repo)
    {

    }

    std::vector<Tractor> getAllTractoare();
    void adaugaTractor(const int id, const string& name, const string& tip, const int nrRoti);
    void scadeRoti(const int id);


};


#endif //TRACTOARE_SERVICETRACTOARE_H
