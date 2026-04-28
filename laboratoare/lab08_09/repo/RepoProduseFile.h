#ifndef LAB07_REPOPRODUSEFILE_H
#define LAB07_REPOPRODUSEFILE_H

#include "RepoProduse.h"
#include <string>

class RepoProduseFile : public RepoProduse {
private:
    std::string filename;
    void loadFromFile();
    void saveToFile();

public:
    explicit RepoProduseFile(std::string filename);

    void add(const Produs& p) override;
    void sterge(int id) override;
    void update(const Produs& p) override;
};

#endif //LAB07_REPOPRODUSEFILE_H
