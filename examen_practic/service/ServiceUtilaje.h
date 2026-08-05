//
// Created by Paul Tal on 26/06/2026.
//

#ifndef EXAMEN_PRACTIC_SERVICEUTILAJE_H
#define EXAMEN_PRACTIC_SERVICEUTILAJE_H
#include "../repo/RepoUtilaje.h"


class ServiceUtilaje
{
private:
    RepoUtilaje* repo_;

public:
    explicit ServiceUtilaje(RepoUtilaje* repo)
        : repo_(repo)
    {
    }

    /**
     *
     * @return vector<Utilaj> lista de utilaje
     */
    [[nodiscard]] std::vector<Utilaj*> getAll() const;
    /**
     *
     * @param id id-ul utilajului pe care vrem sa-l stergem
     */
    void deleteById(int id);

    /**
     *
     * @param id id-ul utilajului actualizat
     * @param denumire noua denumire
     * @param tip noul tip
     * @param cilindri noul numar de cilindri
     */
    void updateById(int id, const string& denumire, const string& tip, int cilindri);

};


#endif //EXAMEN_PRACTIC_SERVICEUTILAJE_H
