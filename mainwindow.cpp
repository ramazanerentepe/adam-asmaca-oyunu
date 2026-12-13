#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QGridLayout>
#include <QVBoxLayout>
#include <QWidget>

#include "kelimepaneli.h"
#include "oyunpaneli.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QGridLayout *anaDuzen = new QGridLayout(ui->centralwidget);
    anaDuzen->setContentsMargins(0, 0, 0, 0);
    anaDuzen->setSpacing(0);


    QWidget *solPanel = new QWidget;
    solPanel->setObjectName("solPanel");
    solPanel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    QVBoxLayout *solDuzen = new QVBoxLayout(solPanel);
    solDuzen->setContentsMargins(0, 0, 0, 0);
    solDuzen->setSpacing(0);


    QWidget *sagPanel = new QWidget;
    sagPanel->setObjectName("sagPanel");
    sagPanel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    QVBoxLayout *sagDuzen = new QVBoxLayout(sagPanel);
    sagDuzen->setContentsMargins(0, 0, 0, 0);
    sagDuzen->setSpacing(0);


    anaDuzen->addWidget(solPanel,  0,    0);
    anaDuzen->addWidget(sagPanel,  0,    1);

    anaDuzen->setColumnStretch(0, 3);
    anaDuzen->setColumnStretch(1, 7);


    solDuzen->addWidget(new KelimePaneli);
    sagDuzen->addWidget(new OyunPaneli);

    setWindowTitle("Adam Asmaca");
    resize(1000, 700);
}

MainWindow::~MainWindow()
{
    delete ui;
}
