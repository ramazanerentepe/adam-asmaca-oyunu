#include "oyunpaneli.h"
#include "adamcizimi.h"
#include "veritabani.h"

#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>

OyunPaneli::OyunPaneli(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    cizim = new AdamCizimi;

    QLabel *listeBaslik = new QLabel("Tahminde Bulunulan Harfler");
    listeBaslik->setAlignment(Qt::AlignCenter);
    listeBaslik->setWordWrap(true);
    listeBaslik->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    yanlisListe = new QListWidget;
    yanlisListe->setObjectName("yanlisListe");
    yanlisListe->setStyleSheet("font-size: 16pt;");
    yanlisListe->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    QVBoxLayout *listeDuzen = new QVBoxLayout;
    listeDuzen->addWidget(listeBaslik, 1);
    listeDuzen->addWidget(yanlisListe, 9);

    QHBoxLayout *ustDuzen = new QHBoxLayout;
    ustDuzen->addWidget(cizim, 4);
    ustDuzen->addLayout(listeDuzen, 1);

    harfGiris = new QLineEdit;
    harfGiris->setObjectName("harfGiris");
    harfGiris->setMaxLength(1);
    harfGiris->setAlignment(Qt::AlignCenter);
    harfGiris->setStyleSheet("font-size: 16pt;");
    harfGiris->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    tahminBtn = new QPushButton("Harf Tahmin Et");
    tahminBtn->setObjectName("tahminBtn");
    tahminBtn->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    tahminBtn->setEnabled(false);

    baslaBtn = new QPushButton("BAŞLA");
    baslaBtn->setObjectName("baslaBtn");
    baslaBtn->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    kelimeEtiket = new QLabel;
    kelimeEtiket->setObjectName("kelimeEtiket");
    kelimeEtiket->setAlignment(Qt::AlignCenter);
    kelimeEtiket->setStyleSheet("font-size: 20pt;");
    kelimeEtiket->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    QGridLayout *altDuzen = new QGridLayout;
    altDuzen->addWidget(harfGiris,    0, 0);
    altDuzen->addWidget(tahminBtn,    0, 1);
    altDuzen->addWidget(baslaBtn,     0, 2);
    altDuzen->addWidget(kelimeEtiket, 1, 0, 1, 3);
    altDuzen->setColumnStretch(0, 1);
    altDuzen->setColumnStretch(1, 2);
    altDuzen->setColumnStretch(2, 2);
    altDuzen->setRowStretch(0, 1);
    altDuzen->setRowStretch(1, 1);

    QVBoxLayout *duzen = new QVBoxLayout(this);
    duzen->setContentsMargins(10, 10, 10, 10);
    duzen->setSpacing(8);
    duzen->addLayout(ustDuzen, 7);
    duzen->addLayout(altDuzen, 3);

    connect(baslaBtn,  &QPushButton::clicked,     this, &OyunPaneli::oyunuBaslat);
    connect(tahminBtn, &QPushButton::clicked,     this, &OyunPaneli::harfTahminEt);
    connect(harfGiris, &QLineEdit::returnPressed, this, &OyunPaneli::harfTahminEt);
}

QChar OyunPaneli::kucukHarf(QChar c)
{
    if (c == QChar(u'I')) return QChar(u'ı');
    if (c == QChar(u'İ')) return QChar(u'i');
    return c.toLower();
}

void OyunPaneli::oyunuBaslat()
{
    const QString kelime = Veritabani::rastgeleKelime();
    if (kelime.isEmpty()) {
        QMessageBox::warning(this, "Uyarı", "Veritabanında kelime yok. Önce kelime ekleyin.");
        return;
    }

    gizliKelime = kelime;

    gorunen.clear();
    for (QChar c : gizliKelime)
        gorunen += c.isSpace() ? c : QChar('_');

    yanlisHarfler.clear();
    yanlisListe->clear();
    cizim->sifirla();

    oyunAktif = true;
    tahminBtn->setEnabled(true);
    harfGiris->clear();
    harfGiris->setFocus();
    kelimeyiGoster();
}

void OyunPaneli::harfTahminEt()
{
    if (!oyunAktif) return;

    const QString giris = harfGiris->text();
    harfGiris->clear();
    harfGiris->setFocus();
    if (giris.isEmpty() || giris.at(0).isSpace()) return;

    const QChar harf = kucukHarf(giris.at(0));

    bool bulundu = false;
    for (int i = 0; i < gizliKelime.length(); i++) {
        if (kucukHarf(gizliKelime.at(i)) == harf) {
            gorunen[i] = gizliKelime.at(i);
            bulundu = true;
        }
    }

    if (!bulundu && !yanlisHarfler.contains(harf)) {
        yanlisHarfler.append(harf);
        yanlisListe->addItem(QString(harf));
        cizim->sonrakiParcayiGoster();
    }

    kelimeyiGoster();

    if (gorunen == gizliKelime)
        oyunuBitir("TEBRİKLER KAZANDINIZ!!!");
    else if (cizim->gorunenParcaSayisi() >= cizim->toplamParcaSayisi())
        oyunuBitir("OYUN BİTTİ\nKelime: " + gizliKelime);
}

void OyunPaneli::kelimeyiGoster()
{
    QString metin;
    for (QChar c : gorunen) {
        metin += c;
        metin += ' ';
    }
    kelimeEtiket->setText(metin.trimmed());
}

void OyunPaneli::oyunuBitir(const QString &mesaj)
{
    oyunAktif = false;
    tahminBtn->setEnabled(false);
    QMessageBox::information(this, "Adam Asmaca", mesaj);
}
