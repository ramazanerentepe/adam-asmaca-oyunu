#ifndef VERITABANI_H
#define VERITABANI_H

#include <QString>

class Veritabani
{
public:
    static bool baglan(QString *hata = nullptr);

    static bool kelimeEkle(const QString &kelime, QString *hata = nullptr);
    static bool kelimeGuncelle(int kelimeNo, const QString &kelime, QString *hata = nullptr);
    static bool kelimeSil(int kelimeNo, QString *hata = nullptr);

    static QString rastgeleKelime();

    static QString listeSorgusu();
};

#endif
