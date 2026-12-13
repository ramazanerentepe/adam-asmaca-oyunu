#ifndef KELIMEPANELI_H
#define KELIMEPANELI_H

#include <QWidget>
#include <QModelIndex>

class QLineEdit;
class QTableView;
class QPushButton;
class QSqlQueryModel;

class KelimePaneli : public QWidget
{
    Q_OBJECT

public:
    explicit KelimePaneli(QWidget *parent = nullptr);

private:
    void tabloyuYenile();
    void satirSecildi(const QModelIndex &index);
    void kelimeEkle();
    void kelimeDegistir();
    void kelimeSil();
    QString girilenKelime();

    QLineEdit *kelimeGiris;
    QTableView *tablo;
    QPushButton *ekleBtn;
    QPushButton *degistirBtn;
    QPushButton *silBtn;
    QSqlQueryModel *model;

    int seciliId = -1;
};

#endif
