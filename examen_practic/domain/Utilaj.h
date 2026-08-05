//
// Created by Paul Tal on 26/06/2026.
//

#ifndef EXAMEN_PRACTIC_UTILAJ_H
#define EXAMEN_PRACTIC_UTILAJ_H
#include <string>

using std::string;

class Utilaj
{
private:
    int id;
    string denumire;
    string tip;
    int cilindri;

public:
    Utilaj(int id, const string& denumire, const string& tip, int cilindri)
        : id(id),
          denumire(denumire),
          tip(tip),
          cilindri(cilindri)
    {
    }

    // SETTERS

    /**
     *
     * @param denumire_noua noua denumire a utilajului
     */
    void set_denumire(const string& denumire_noua)
    {
        denumire = denumire_noua;
    }

    /**
     *
     * @param tip_nou noul tip
     */
    void set_tip(const string& tip_nou)
    {
        tip = tip_nou;
    }

    /**
     *
     * @param cilindri_noi noul numar de cilindri
     */
    void set_cilindri(int cilindri_noi)
    {
        cilindri = cilindri_noi;
    }

    // GETTERS

    /**
     *
     * @return id-ul
     */
    [[nodiscard]] int get_id() const
    {
        return id;
    }

    /**
     *
     * @return denumirea utilajului
     */
    [[nodiscard]] const string& get_denumire() const
    {
        return denumire;
    }

    /**
     *
     * @return tipul utilajului
     */
    [[nodiscard]] const string& get_tip() const
    {
        return tip;
    }

    /**
     *
     * @return returneaza numarul de cilindrii
     */
    [[nodiscard]] int get_cilindri() const
    {
        return cilindri;
    }
};


#endif //EXAMEN_PRACTIC_UTILAJ_H
