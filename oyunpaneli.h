#ifndef OYUNPANELI_H
#define OYUNPANELI_H

#include <QWidget>

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class AdamCizimi;

class OyunPaneli : public QWidget
{
    Q_OBJECT

public:
    explicit OyunPaneli(QWidget *parent = nullptr);

    static QChar kucukHarf(QChar c);

private:
    void oyunuBaslat();
    void harfTahminEt();
    void kelimeyiGoster();
    void oyunuBitir(const QString &mesaj);

    AdamCizimi *cizim;
    QListWidget *yanlisListe;
    QLineEdit *harfGiris;
    QPushButton *tahminBtn;
    QPushButton *baslaBtn;
    QLabel *kelimeEtiket;

    QString gizliKelime;
    QString gorunen;
    QString yanlisHarfler;
    bool oyunAktif = false;
};

#endif
