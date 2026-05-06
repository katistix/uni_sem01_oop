#ifndef LAB07_GUI_H
#define LAB07_GUI_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>

#include "../service/ServiceProduse.h"

class CosGUI : public QWidget {
    Q_OBJECT
private:
    const ServiceProduse& srv;
    QListWidget* list;
    QPushButton* btnAdd;
    QPushButton* btnGenerate;
    QPushButton* btnEmpty;
    QLineEdit* txtName;
    QLineEdit* txtNumber;

    void initGUI();
    void connectSignals();
    void reloadList();

public:
    explicit CosGUI(const ServiceProduse& srv);
};

class GUI : public QWidget {
    Q_OBJECT
private:
    ServiceProduse& srv;
    
    QListWidget* list;
    
    QPushButton* btnAdd;
    QPushButton* btnDelete;
    QPushButton* btnUpdate;
    QPushButton* btnUndo;
    QPushButton* btnCos;

    QLineEdit* txtId;
    QLineEdit* txtNume;
    QLineEdit* txtTip;
    QLineEdit* txtPret;
    QLineEdit* txtProducator;

    void initGUI();
    void connectSignals();
    void reloadList();

public:
    explicit GUI(ServiceProduse& srv);
};

#endif // LAB07_GUI_H
