#include "veritabani.h"

#include <QFile>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

static bool sorguyuCalistir(QSqlQuery &sorgu, QString *hata)
{
    if (!sorgu.exec()) {
        if (hata) *hata = sorgu.lastError().text();
        return false;
    }
    return true;
}

bool Veritabani::baglan(QString *hata)
{
    if (QSqlDatabase::contains() && QSqlDatabase::database().isOpen())
        return true;

    const QString yol = QString(PROJE_DIZINI) + "/kelimeler.db";

    if (!QFile::exists(yol)) {
        if (hata) *hata = "Veritabanı dosyası bulunamadı:\n" + yol;
        return false;
    }

    QSqlDatabase db = QSqlDatabase::contains() ? QSqlDatabase::database(QSqlDatabase::defaultConnection, false)
                                               : QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(yol);

    if (!db.open()) {
        if (hata) *hata = "Veritabanı açılamadı:\n" + db.lastError().text();
        return false;
    }
    return true;
}

bool Veritabani::kelimeEkle(const QString &kelime, QString *hata)
{
    if (!baglan(hata)) return false;

    QSqlQuery sorgu;
    sorgu.prepare("INSERT INTO kelime (isim) VALUES (?)");
    sorgu.addBindValue(kelime);
    return sorguyuCalistir(sorgu, hata);
}

bool Veritabani::kelimeGuncelle(int kelimeNo, const QString &kelime, QString *hata)
{
    if (!baglan(hata)) return false;

    QSqlQuery sorgu;
    sorgu.prepare("UPDATE kelime SET isim = ? WHERE kelimeNo = ?");
    sorgu.addBindValue(kelime);
    sorgu.addBindValue(kelimeNo);
    return sorguyuCalistir(sorgu, hata);
}

bool Veritabani::kelimeSil(int kelimeNo, QString *hata)
{
    if (!baglan(hata)) return false;

    QSqlQuery sorgu;
    sorgu.prepare("DELETE FROM kelime WHERE kelimeNo = ?");
    sorgu.addBindValue(kelimeNo);
    return sorguyuCalistir(sorgu, hata);
}

QString Veritabani::rastgeleKelime()
{
    if (!baglan()) return QString();

    QSqlQuery sorgu("SELECT isim FROM kelime WHERE TRIM(isim) <> '' ORDER BY RANDOM() LIMIT 1");
    if (sorgu.next())
        return sorgu.value(0).toString().trimmed();
    return QString();
}

QString Veritabani::listeSorgusu()
{
    return "SELECT kelimeNo AS kelimeNO, isim AS kelime FROM kelime";
}
