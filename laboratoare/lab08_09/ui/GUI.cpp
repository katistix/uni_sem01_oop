#include "GUI.h"
#include <QString>
#include <QStringList>
#include <stdexcept>

// --- CosGUI ---

CosGUI::CosGUI(const ServiceProduse& srv) : srv{srv} {
    initGUI();
    connectSignals();
    reloadList();
}

void CosGUI::initGUI() {
    this->setWindowTitle("Cos de cumparaturi");
    
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    
    // Left side - List
    list = new QListWidget;
    mainLayout->addWidget(list);
    
    // Right side - Controls
    QVBoxLayout* rightLayout = new QVBoxLayout;
    
    QFormLayout* formLayout = new QFormLayout;
    txtName = new QLineEdit;
    formLayout->addRow("Nume produs:", txtName);
    btnAdd = new QPushButton("Adauga in cos");
    formLayout->addWidget(btnAdd);
    
    txtNumber = new QLineEdit;
    formLayout->addRow("Numar produse:", txtNumber);
    btnGenerate = new QPushButton("Genereaza cos");
    formLayout->addWidget(btnGenerate);
    
    rightLayout->addLayout(formLayout);
    
    btnEmpty = new QPushButton("Goleste cos");
    rightLayout->addWidget(btnEmpty);
    
    mainLayout->addLayout(rightLayout);
}

void CosGUI::connectSignals() {
    QObject::connect(btnAdd, &QPushButton::clicked, this, [this]() {
        try {
            srv.cos_add_by_name(txtName->text().toStdString().c_str());
            reloadList();
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnGenerate, &QPushButton::clicked, this, [this]() {
        try {
            int n = txtNumber->text().toInt();
            srv.cos_generate(n);
            reloadList();
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnEmpty, &QPushButton::clicked, this, [this]() {
        srv.cos_goleste();
        reloadList();
    });
}

void CosGUI::reloadList() {
    list->clear();
    const auto& produse = srv.cos_get_all();
    for (const auto& p : produse) {
        QString itemStr = QString::fromStdString(std::string(p.getNume()) + " | " + std::string(p.getTip()) + " | " + std::to_string(p.getPret()));
        list->addItem(itemStr);
    }
}

// --- GUI ---

GUI::GUI(ServiceProduse& srv) : srv{srv} {
    initGUI();
    connectSignals();
    reloadList();
}

void GUI::initGUI() {
    this->setWindowTitle("Gestiune Produse");
    
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    
    // Left side - List
    list = new QListWidget;
    mainLayout->addWidget(list);
    
    // Right side - Form and Buttons
    QVBoxLayout* rightLayout = new QVBoxLayout;
    
    QFormLayout* formLayout = new QFormLayout;
    txtId = new QLineEdit;
    txtNume = new QLineEdit;
    txtTip = new QLineEdit;
    txtPret = new QLineEdit;
    txtProducator = new QLineEdit;
    
    formLayout->addRow("ID:", txtId);
    formLayout->addRow("Nume:", txtNume);
    formLayout->addRow("Tip:", txtTip);
    formLayout->addRow("Pret:", txtPret);
    formLayout->addRow("Producator:", txtProducator);
    
    rightLayout->addLayout(formLayout);
    
    QHBoxLayout* buttonsLayout = new QHBoxLayout;
    btnAdd = new QPushButton("Adauga");
    btnDelete = new QPushButton("Sterge");
    btnUpdate = new QPushButton("Modifica");
    
    buttonsLayout->addWidget(btnAdd);
    buttonsLayout->addWidget(btnDelete);
    buttonsLayout->addWidget(btnUpdate);
    
    rightLayout->addLayout(buttonsLayout);
    
    btnUndo = new QPushButton("Undo");
    rightLayout->addWidget(btnUndo);
    
    btnCos = new QPushButton("Cos Cumparaturi");
    rightLayout->addWidget(btnCos);
    
    mainLayout->addLayout(rightLayout);
}

void GUI::connectSignals() {
    QObject::connect(btnAdd, &QPushButton::clicked, this, [this]() {
        try {
            int id = txtId->text().toInt();
            std::string nume = txtNume->text().toStdString();
            std::string tip = txtTip->text().toStdString();
            double pret = txtPret->text().toDouble();
            std::string producator = txtProducator->text().toStdString();
            
            srv.add(id, nume.c_str(), tip.c_str(), pret, producator.c_str());
            reloadList();
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });
    
    QObject::connect(btnDelete, &QPushButton::clicked, this, [this]() {
        try {
            int id = txtId->text().toInt();
            srv.sterge(id);
            reloadList();
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnUpdate, &QPushButton::clicked, this, [this]() {
        try {
            int id = txtId->text().toInt();
            std::string nume = txtNume->text().toStdString();
            std::string tip = txtTip->text().toStdString();
            double pret = txtPret->text().toDouble();
            std::string producator = txtProducator->text().toStdString();
            
            srv.update(id, nume.c_str(), tip.c_str(), pret, producator.c_str());
            reloadList();
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnUndo, &QPushButton::clicked, this, [this]() {
        try {
            srv.undo();
            reloadList();
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnCos, &QPushButton::clicked, this, [this]() {
        CosGUI* cosWindow = new CosGUI(srv);
        cosWindow->show();
    });

    QObject::connect(list, &QListWidget::itemSelectionChanged, this, [this]() {
        if (list->selectedItems().isEmpty()) {
            txtId->setText("");
            txtNume->setText("");
            txtTip->setText("");
            txtPret->setText("");
            txtProducator->setText("");
            return;
        }
        
        QListWidgetItem* selectedItem = list->selectedItems().at(0);
        QString text = selectedItem->text();
        QStringList parts = text.split(" | ");
        
        if (parts.size() == 5) {
            txtId->setText(parts[0]);
            txtNume->setText(parts[1]);
            txtTip->setText(parts[2]);
            txtPret->setText(parts[3]);
            txtProducator->setText(parts[4]);
        }
    });
}

void GUI::reloadList() {
    list->clear();
    const auto& produse = srv.getAllProduse();
    for (const auto& p : produse) {
        QString itemStr = QString::number(p.getId()) + " | " + 
                          QString::fromStdString(p.getNume()) + " | " + 
                          QString::fromStdString(p.getTip()) + " | " + 
                          QString::number(p.getPret()) + " | " + 
                          QString::fromStdString(p.getProducator());
        list->addItem(itemStr);
    }
}
