#include "GUI.h"
#include <QString>
#include <QHeaderView>
#include <QRandomGenerator>
#include <stdexcept>
#include <algorithm>

CosTableModel::CosTableModel(const ServiceProduse& srv, QObject* parent) : QAbstractTableModel(parent), srv{srv} {
    srv.cos_add_observer(this);
}

CosTableModel::~CosTableModel() {
    srv.cos_remove_observer(this);
}

int CosTableModel::rowCount(const QModelIndex& parent) const {
    Q_UNUSED(parent);
    return static_cast<int>(srv.cos_get_all().size());
}

int CosTableModel::columnCount(const QModelIndex& parent) const {
    Q_UNUSED(parent);
    return 3;
}

QVariant CosTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) {
        return {};
    }

    const auto& produs = srv.cos_get_all().at(index.row());
    if (index.column() == 0) return QString::fromStdString(produs.getNume());
    if (index.column() == 1) return QString::fromStdString(produs.getTip());
    if (index.column() == 2) return QString::number(produs.getPret());
    return {};
}

QVariant CosTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return {};
    }

    if (section == 0) return "Nume";
    if (section == 1) return "Tip";
    if (section == 2) return "Pret";
    return {};
}

void CosTableModel::update() {
    beginResetModel();
    endResetModel();
}

CosCRUDGUI::CosCRUDGUI(const ServiceProduse& srv) : srv{srv} {
    srv.cos_add_observer(this);
    initGUI();
    connectSignals();
    reloadData();
}

CosCRUDGUI::~CosCRUDGUI() {
    srv.cos_remove_observer(this);
}

void CosCRUDGUI::initGUI() {
    this->setWindowTitle("CosCRUDGUI");

    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    model = new CosTableModel(srv, this);
    table = new QTableView;
    table->setModel(model);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(table);

    QVBoxLayout* rightLayout = new QVBoxLayout;

    QFormLayout* formLayout = new QFormLayout;
    txtName = new QLineEdit;
    txtNumber = new QLineEdit;
    txtExportFile = new QLineEdit;
    formLayout->addRow("Nume produs:", txtName);
    formLayout->addRow("Numar produse:", txtNumber);
    formLayout->addRow("Fisier export:", txtExportFile);
    rightLayout->addLayout(formLayout);

    btnAdd = new QPushButton("Adauga in cos");
    btnDelete = new QPushButton("Sterge din cos");
    btnGenerate = new QPushButton("Genereaza cos");
    btnEmpty = new QPushButton("Goleste cos");
    btnExport = new QPushButton("Exporta CSV");
    lblTotal = new QLabel;

    rightLayout->addWidget(btnAdd);
    rightLayout->addWidget(btnDelete);
    rightLayout->addWidget(btnGenerate);
    rightLayout->addWidget(btnEmpty);
    rightLayout->addWidget(btnExport);
    rightLayout->addWidget(lblTotal);
    rightLayout->addStretch();

    mainLayout->addLayout(rightLayout);
}

void CosCRUDGUI::connectSignals() {
    QObject::connect(btnAdd, &QPushButton::clicked, this, [this]() {
        try {
            srv.cos_add_by_name(txtName->text().toStdString().c_str());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnDelete, &QPushButton::clicked, this, [this]() {
        try {
            srv.cos_delete_by_name(txtName->text().toStdString().c_str());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnGenerate, &QPushButton::clicked, this, [this]() {
        try {
            srv.cos_generate(txtNumber->text().toInt());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnEmpty, &QPushButton::clicked, this, [this]() {
        srv.cos_goleste();
    });

    QObject::connect(btnExport, &QPushButton::clicked, this, [this]() {
        try {
            std::string filename = txtExportFile->text().toStdString();
            if (filename.empty()) filename = "export.csv";
            srv.cos_export_csv(filename);
            QMessageBox::information(this, "Info", "Cos exportat cu succes in " + QString::fromStdString(filename));
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });
}

void CosCRUDGUI::reloadData() const {
    lblTotal->setText("Total: " + QString::number(srv.cos_total()) + " | Produse: " + QString::number(model->rowCount()));
}

void CosCRUDGUI::update() {
    reloadData();
}

CosReadOnlyGUI::CosReadOnlyGUI(const ServiceProduse& srv) : srv{srv} {
    srv.cos_add_observer(this);
    this->setWindowTitle("CosReadOnlyGUI");
    this->resize(500, 400);
}

CosReadOnlyGUI::~CosReadOnlyGUI() {
    srv.cos_remove_observer(this);
}

void CosReadOnlyGUI::update() {
    repaint();
}

void CosReadOnlyGUI::paintEvent(QPaintEvent* ev) {
    Q_UNUSED(ev);
    QPainter p{this};
    p.setRenderHint(QPainter::Antialiasing);

    const auto& produse = srv.cos_get_all();
    for (std::size_t i = 0; i < produse.size(); i++) {
        // iau un x si un y random cu limitele in window
        const int x = QRandomGenerator::global()->bounded(std::max(1, width() - 60));
        const int y = QRandomGenerator::global()->bounded(std::max(1, height() - 60));
        // intaltime si latime random
        const int w = 20 + QRandomGenerator::global()->bounded(40);
        const int h = 20 + QRandomGenerator::global()->bounded(40);
        // culoare random
        const QColor culoare(QRandomGenerator::global()->bounded(256), QRandomGenerator::global()->bounded(256), QRandomGenerator::global()->bounded(256));
        p.setBrush(culoare);
        // elipsa, dreptunchi, intermitent
        if (i % 2 == 0) {
            p.drawEllipse(x, y, w, h);
        } else {
            p.drawRect(x, y, w, h);
        }
    }
}

GUI::GUI(ServiceProduse& srv) : srv{srv} {
    initGUI();
    connectSignals();
    reloadList(srv.getAllProduse());
}

void GUI::initGUI() {
    this->setWindowTitle("Gestiune Produse");

    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    QVBoxLayout* leftLayout = new QVBoxLayout;
    table = new QTableWidget;
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"ID", "Nume", "Tip", "Pret", "Producator"});
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    leftLayout->addWidget(table);

    QHBoxLayout* sortFilterLayout = new QHBoxLayout;

    QVBoxLayout* sortLayout = new QVBoxLayout;
    btnSortPret = new QPushButton("Sorteaza dupa Pret");
    btnSortNume = new QPushButton("Sorteaza dupa Nume");
    btnSortId = new QPushButton("Sorteaza dupa ID");
    sortLayout->addWidget(btnSortPret);
    sortLayout->addWidget(btnSortNume);
    sortLayout->addWidget(btnSortId);

    QVBoxLayout* filterLayout = new QVBoxLayout;
    QFormLayout* filterForm1 = new QFormLayout;
    txtFilterPretMin = new QLineEdit;
    btnFilterPretMin = new QPushButton("Filtrare dupa pret minim");
    filterForm1->addRow("Pret minim:", txtFilterPretMin);
    filterLayout->addLayout(filterForm1);
    filterLayout->addWidget(btnFilterPretMin);

    QFormLayout* filterForm2 = new QFormLayout;
    txtFilterTip = new QLineEdit;
    btnFilterTip = new QPushButton("Filtrare dupa tip");
    filterForm2->addRow("Tip:", txtFilterTip);
    filterLayout->addLayout(filterForm2);
    filterLayout->addWidget(btnFilterTip);

    sortFilterLayout->addLayout(sortLayout);
    sortFilterLayout->addLayout(filterLayout);
    leftLayout->addLayout(sortFilterLayout);

    btnReload = new QPushButton("Reincarca toate produsele");
    leftLayout->addWidget(btnReload);
    mainLayout->addLayout(leftLayout);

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
    btnDummy = new QPushButton("Incarca date dummy");
    btnRaport = new QPushButton("Raport Producatori");
    btnCosCrud = new QPushButton("Deschide CosCRUDGUI");
    btnCosReadOnly = new QPushButton("Deschide CosReadOnlyGUI");

    rightLayout->addWidget(btnUndo);
    rightLayout->addWidget(btnDummy);
    rightLayout->addWidget(btnRaport);

    QGroupBox* cosBox = new QGroupBox("Operatii cos");
    QVBoxLayout* cosLayout = new QVBoxLayout;
    QFormLayout* cosForm = new QFormLayout;
    txtCosName = new QLineEdit;
    txtCosNumber = new QLineEdit;
    cosForm->addRow("Nume produs:", txtCosName);
    cosForm->addRow("Numar produse:", txtCosNumber);
    cosLayout->addLayout(cosForm);

    btnCosAdd = new QPushButton("Adauga in cos");
    btnCosDelete = new QPushButton("Sterge din cos");
    btnCosGenerate = new QPushButton("Genereaza cos");
    btnCosEmpty = new QPushButton("Goleste cos");
    cosLayout->addWidget(btnCosAdd);
    cosLayout->addWidget(btnCosDelete);
    cosLayout->addWidget(btnCosGenerate);
    cosLayout->addWidget(btnCosEmpty);
    cosLayout->addWidget(btnCosCrud);
    cosLayout->addWidget(btnCosReadOnly);
    cosBox->setLayout(cosLayout);
    rightLayout->addWidget(cosBox);

    rightLayout->addStretch();
    mainLayout->addLayout(rightLayout);
}

void GUI::connectSignals() {
    QObject::connect(btnAdd, &QPushButton::clicked, this, [this]() {
        try {
            const int id = txtId->text().toInt();
            const std::string nume = txtNume->text().toStdString();
            const std::string tip = txtTip->text().toStdString();
            const double pret = txtPret->text().toDouble();
            const std::string producator = txtProducator->text().toStdString();

            srv.add(id, nume.c_str(), tip.c_str(), pret, producator.c_str());
            reloadList(srv.getAllProduse());
            table->clearSelection();
            txtId->setReadOnly(false);
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnDelete, &QPushButton::clicked, this, [this]() {
        try {
            srv.sterge(txtId->text().toInt());
            reloadList(srv.getAllProduse());
            table->clearSelection();
            txtId->setReadOnly(false);
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnUpdate, &QPushButton::clicked, this, [this]() {
        try {
            srv.update(txtId->text().toInt(), txtNume->text().toStdString().c_str(), txtTip->text().toStdString().c_str(), txtPret->text().toDouble(), txtProducator->text().toStdString().c_str());
            reloadList(srv.getAllProduse());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnUndo, &QPushButton::clicked, this, [this]() {
        try {
            srv.undo();
            reloadList(srv.getAllProduse());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnDummy, &QPushButton::clicked, this, [this]() {
        try {
            srv.add(1, "Laptop", "Electronice", 3499.99, "Dell");
            srv.add(2, "Tricou", "Imbracaminte", 49.99, "Zara");
            srv.add(3, "Cafea", "Alimente", 29.99, "Lavazza");
            srv.add(4, "Telefon", "Electronice", 2999.99, "Samsung");
            srv.add(5, "Pantofi", "Imbracaminte", 199.99, "Nike");
            reloadList(srv.getAllProduse());
            QMessageBox::information(this, "Info", "Date dummy incarcate cu succes!");
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnCosCrud, &QPushButton::clicked, this, [this]() {
        auto* cosWindow = new CosCRUDGUI(srv);
        cosWindow->setAttribute(Qt::WA_DeleteOnClose);
        cosWindow->show();
    });

    QObject::connect(btnCosReadOnly, &QPushButton::clicked, this, [this]() {
        auto* cosWindow = new CosReadOnlyGUI(srv);
        cosWindow->setAttribute(Qt::WA_DeleteOnClose);
        cosWindow->show();
    });

    QObject::connect(btnRaport, &QPushButton::clicked, this, [this]() {
        const auto raport = srv.getNumarProdusePerProducator();
        QString msg;
        for (const auto& [fst, snd] : raport) {
            msg += QString::fromStdString(fst) + " -> " + QString::number(snd) + " produse\n";
        }
        if (msg.isEmpty()) msg = "Nu exista produse inregistrate.";
        QMessageBox::information(this, "Raport Producatori", msg);
    });

    QObject::connect(btnSortPret, &QPushButton::clicked, this, [this]() {
        reloadList(srv.getSorted([](const Produs& p1, const Produs& p2) {
            return p1.getPret() < p2.getPret();
        }));
    });

    QObject::connect(btnSortNume, &QPushButton::clicked, this, [this]() {
        reloadList(srv.getSorted([](const Produs& p1, const Produs& p2) {
            return std::string(p1.getNume()) < std::string(p2.getNume());
        }));
    });

    QObject::connect(btnSortId, &QPushButton::clicked, this, [this]() {
        reloadList(srv.getSorted([](const Produs& p1, const Produs& p2) {
            return p1.getId() < p2.getId();
        }));
    });

    QObject::connect(btnFilterPretMin, &QPushButton::clicked, this, [this]() {
        const double pretMin = txtFilterPretMin->text().toDouble();
        reloadList(srv.getFiltered([pretMin](const Produs& p) {
            return p.getPret() >= pretMin;
        }));
    });

    QObject::connect(btnFilterTip, &QPushButton::clicked, this, [this]() {
        const std::string tip = txtFilterTip->text().toStdString();
        reloadList(srv.getFiltered([tip](const Produs& p) {
            return std::string(p.getTip()) == tip;
        }));
    });

    QObject::connect(btnReload, &QPushButton::clicked, this, [this]() {
        reloadList(srv.getAllProduse());
    });

    QObject::connect(btnCosAdd, &QPushButton::clicked, this, [this]() {
        try {
            srv.cos_add_by_name(txtCosName->text().toStdString().c_str());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnCosDelete, &QPushButton::clicked, this, [this]() {
        try {
            srv.cos_delete_by_name(txtCosName->text().toStdString().c_str());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnCosGenerate, &QPushButton::clicked, this, [this]() {
        try {
            srv.cos_generate(txtCosNumber->text().toInt());
        } catch (const std::exception& e) {
            QMessageBox::warning(this, "Warning", QString::fromStdString(e.what()));
        }
    });

    QObject::connect(btnCosEmpty, &QPushButton::clicked, this, [this]() {
        srv.cos_goleste();
    });

    QObject::connect(table, &QTableWidget::itemSelectionChanged, this, [this]() {
        const int row = table->currentRow();
        if (row < 0) {
            txtId->setText("");
            txtNume->setText("");
            txtTip->setText("");
            txtPret->setText("");
            txtProducator->setText("");
            txtId->setReadOnly(false);
            return;
        }

        txtId->setText(table->item(row, 0)->text());
        txtNume->setText(table->item(row, 1)->text());
        txtTip->setText(table->item(row, 2)->text());
        txtPret->setText(table->item(row, 3)->text());
        txtProducator->setText(table->item(row, 4)->text());
        txtId->setReadOnly(true);
    });
}

void GUI::reloadList(const std::vector<Produs>& produse) const {
    table->setRowCount(0);
    table->setRowCount(static_cast<int>(produse.size()));
    int row = 0;
    for (const auto& p : produse) {
        table->setItem(row, 0, new QTableWidgetItem(QString::number(p.getId())));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(p.getNume())));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(p.getTip())));
        table->setItem(row, 3, new QTableWidgetItem(QString::number(p.getPret())));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(p.getProducator())));
        row++;
    }
}
