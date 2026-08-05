//
// Created by Paul Tal on 20/05/2026.
//

#include "ConService.h"

const vector<Consult>& ConService::getAll() const
{
    return  this->repo.getAll();
}

vector<Consult> ConService::getSearchResult(string query) const{
   vector<Consult> result;

   for (const auto& c : repo.getAll())
   {
       string specie = c.getSpecie();
       string q = query;

       // le facem lowercase
       for (char& ch : specie) ch = tolower(ch);
       for (char& ch : q) ch = tolower(ch);

       // cautam cu string::npos
       if (specie.find(q) != string::npos)
       {
           result.push_back(c);
       }
   }

   return result;
}

double ConService::getResult(string cod, int count) const
{
    // cauta
    for (const auto& c: repo.getAll())
    {
        if (cod == c.getCod())
        {
            return c.getPret() * count;
        }
    }

    return -1;
}
