//
// Created by Paul Tal on 25/06/2026.
//

#ifndef MELODII2_SERVICEMELODII_H
#define MELODII2_SERVICEMELODII_H
#include "../repo/RepoMelodii.h"
#include  "../domain/Melodie.h"


class ServiceMelodii
{
private:
    RepoMelodii* repo_;

public:
    ServiceMelodii(RepoMelodii* r): repo_(r) {};

    [[nodiscard]] vector<Melodie> getAll() const
    {
        return repo_->getAll();
    }

    void creazaMelodie(const string& titlu, const string& artist, const string& gen)
    {
        // Genereaza un ID unic

        // Creaza obiectul melodie
        bool ok = false;
        while (!ok)
        {
            try
            {
                int random_id = rand() % 999999;
                Melodie m(random_id,titlu,artist,gen);
                ok=true;
                repo_->add(m);
            }catch (const std::exception& ex)
            {
                // try again!
                std::cout << "retry\n";
            }
        }
    }

    void deleteById(int id)
    {
        repo_->deleteById(id);
    }
};


#endif //MELODII2_SERVICEMELODII_H
