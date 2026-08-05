//
// Created by Paul Tal on 25/06/2026.
//

#ifndef MELODII2_MELODIE_H
#define MELODII2_MELODIE_H
#include <string>

using std::string;

class Melodie
{
private:
    int id;
    string titlu;
    string artist;
    string gen;

public:
    Melodie(int id, const string& titlu, const string& artist, const string& gen)
        : id(id),
          titlu(titlu),
          artist(artist),
          gen(gen)
    {
    };

    [[nodiscard]] int get_id() const
    {
        return id;
    }

    [[nodiscard]] const string& get_titlu() const
    {
        return titlu;
    }

    [[nodiscard]] const string& get_artist() const
    {
        return artist;
    }

    [[nodiscard]] const string& get_gen() const
    {
        return gen;
    }
};


#endif //MELODII2_MELODIE_H
