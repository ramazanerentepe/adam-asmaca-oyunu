#include "kelimepaneli.h"
#include "veritabani.h"

#include <QLineEdit>
#include <QTableView>
#include <QHeaderView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QSqlQueryModel>
#include <QSqlError>

KelimePaneli::KelimePaneli(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    kelimeGiris = new QLineEdit;
    kelimeGiris->setObjectName("kelimeGiris");
    kelimeGiris->setPlaceholderText("Kelime yazın");
    kelimeGiris->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    tablo = new QTableView;
    tablo->setObjectName("tablo");
    tablo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    ekleBtn     = new QPushButton("EKLE");
    degistirBtn = new QPushButton("Değiştir");
    silBtn      = new QPushButton("Sil");
    ekleBtn->setObjectName("ekleBtn");
    degistirBtn->setObjectName("degistirBtn");
    silBtn->setObjectName("silBtn");
    ekleBtn->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    degistirBtn->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    silBtn->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    QVBoxLayout *butonDuzen = new QVBoxLayout;
    butonDuzen->addWidget(ekleBtn, 1);
    butonDuzen->addWidget(degistirBtn, 1);
    butonDuzen->addWidget(silBtn, 1);
    butonDuzen->addStretch(7);

    QHBoxLayout *tabloDuzen = new QHBoxLayout;
    tabloDuzen->addWidget(tablo, 7);
    tabloDuzen->addLayout(butonDuzen, 3);

    QVBoxLayout *duzen = new QVBoxLayout(this);
    duzen->setContentsMargins(10, 10, 10, 10);
    duzen->setSpacing(8);
    duzen->addWidget(kelimeGiris, 1);
    duzen->addLayout(tabloDuzen, 14);

    QString hata;
    if (!Veritabani::baglan(&hata))
        QMessageBox::critical(this, "Hata", hata);

    model = new QSqlQueryModel(this);
    tablo->setModel(model);
    tablo->setSelectionBehavior(QAbstractItemView::SelectRows);
    tablo->setSelectionMode(QAbstractItemView::SingleSelection);
    tablo->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tablo->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabloyuYenile();

    connect(tablo,       &QTableView::clicked,  this, &KelimePaneli::satirSecildi);
    connect(ekleBtn,     &QPushButton::clicked, this, &KelimePaneli::kelimeEkle);
    connect(degistirBtn, &QPushButton::clicked, this, &KelimePaneli::kelimeDegistir);
    connect(silBtn,      &QPushButton::clicked, this, &KelimePaneli::kelimeSil);
}

void KelimePaneli::tabloyuYenile()
{
    model->setQuery(Veritabani::listeSorgusu());
    seciliId = -1;
    tablo->clearSelection();
}

void KelimePaneli::satirSecildi(const QModelIndex &index)
{
    const int satir = index.row();
    seciliId = model->index(satir, 0).data().toInt();
    kelimeGiris->setText(model->index(satir, 1).data().toString());
}

QString KelimePaneli::girilenKelime()
{
    const QString kelime = kelimeGiris->text().trimmed();
    if (kelime.isEmpty())
        QMessageBox::warning(this, "Uyarı", "Lütfen bir kelime yazın.");
    return kelime;
}

void KelimePaneli::kelimeEkle()
{
    const QString kelime = girilenKelime();
    if (kelime.isEmpty()) return;

    QString hata;
    if (!Veritabani::kelimeEkle(kelime, &hata)) {
        QMessageBox::critical(this, "Hata", hata);
        return;
    }
    kelimeGiris->clear();
    tabloyuYenile();
}

void KelimePaneli::kelimeDegistir()
{
    if (seciliId == -1) {
        QMessageBox::warning(this, "Uyarı", "Lütfen tablodan bir kelime seçin.");
        return;
    }
    const QString kelime = girilenKelime();
    if (kelime.isEmpty()) return;

    QString hata;
    if (!Veritabani::kelimeGuncelle(seciliId, kelime, &hata)) {
        QMessageBox::critical(this, "Hata", hata);
        return;
    }
    kelimeGiris->clear();
    tabloyuYenile();
}

void KelimePaneli::kelimeSil()
{
    if (seciliId == -1) {
        QMessageBox::warning(this, "Uyarı", "Lütfen tablodan bir kelime seçin.");
        return;
    }

    QString hata;
    if (!Veritabani::kelimeSil(seciliId, &hata)) {
        QMessageBox::critical(this, "Hata", hata);
        return;
    }
    kelimeGiris->clear();
    tabloyuYenile();
}
