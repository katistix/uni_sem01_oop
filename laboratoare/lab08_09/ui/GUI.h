#ifndef LAB07_GUI_H
#define LAB07_GUI_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QGroupBox>
#include <QTableView>
#include <QAbstractTableModel>
#include <QPainter>

#include "../service/ServiceProduse.h"

class CosTableModel : public QAbstractTableModel, public Observer {
    Q_OBJECT
private:
    const ServiceProduse& srv;

public:
    explicit CosTableModel(const ServiceProduse& srv, QObject* parent = nullptr);
    ~CosTableModel() override;

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    void update() override;
};

class CosCRUDGUI : public QWidget, public Observer {
    Q_OBJECT
private:
    const ServiceProduse& srv;
    CosTableModel* model;
    QTableView* table;
    QPushButton* btnAdd;
    QPushButton* btnDelete;
    QPushButton* btnGenerate;
    QPushButton* btnEmpty;
    QPushButton* btnExport;
    QLineEdit* txtName;
    QLineEdit* txtNumber;
    QLineEdit* txtExportFile;
    QLabel* lblTotal;

    void initGUI();
    void connectSignals();
    void reloadData() const;

public:
    explicit CosCRUDGUI(const ServiceProduse& srv);
    ~CosCRUDGUI() override;
    void update() override;
};

class CosReadOnlyGUI : public QWidget, public Observer {
    Q_OBJECT
private:
    const ServiceProduse& srv;

public:
    explicit CosReadOnlyGUI(const ServiceProduse& srv);
    ~CosReadOnlyGUI() override;
    void update() override;

protected:
    void paintEvent(QPaintEvent* ev) override;
};

class GUI : public QWidget {
    Q_OBJECT
private:
    ServiceProduse& srv;

    QTableWidget* table;

    QPushButton* btnAdd;
    QPushButton* btnDelete;
    QPushButton* btnUpdate;
    QPushButton* btnUndo;
    QPushButton* btnCosCrud;
    QPushButton* btnCosReadOnly;
    QPushButton* btnDummy;

    QPushButton* btnSortPret;
    QPushButton* btnSortNume;
    QPushButton* btnSortId;

    QPushButton* btnFilterPretMin;
    QPushButton* btnFilterTip;
    QPushButton* btnRaport;
    QPushButton* btnReload;

    QPushButton* btnCosAdd;
    QPushButton* btnCosDelete;
    QPushButton* btnCosGenerate;
    QPushButton* btnCosEmpty;

    QLineEdit* txtId;
    QLineEdit* txtNume;
    QLineEdit* txtTip;
    QLineEdit* txtPret;
    QLineEdit* txtProducator;

    QLineEdit* txtFilterPretMin;
    QLineEdit* txtFilterTip;
    QLineEdit* txtCosName;
    QLineEdit* txtCosNumber;

    void initGUI();
    void connectSignals();
    void reloadList(const std::vector<Produs>& produse) const;

public:
    explicit GUI(ServiceProduse& srv);
};

#endif // LAB07_GUI_H
