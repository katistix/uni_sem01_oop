//
// Created by Paul Tal on 18/05/2026.
//

#ifndef SIMULARE_2_GUI_H
#define SIMULARE_2_GUI_H
#include <vector>

#include <QTableWidget>

#include "../domain/Masina.h"
#include "../service/MasinaService.h"


class GUI: public QWidget
{

    MasinaService& srv;

    QTableWidget* tableWidget;


    void initGUI();
    void connectSignals();
    void reloadList(const std::vector<Masina>& masini);
public:
    GUI(MasinaService &_srv);
};


#endif //SIMULARE_2_GUI_H
