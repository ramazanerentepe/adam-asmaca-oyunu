#ifndef ADAMCIZIMI_H
#define ADAMCIZIMI_H

#include <QWidget>
#include <QList>
#include <QPixmap>
#include <QRectF>

class AdamCizimi : public QWidget
{
    Q_OBJECT

public:
    explicit AdamCizimi(QWidget *parent = nullptr);

    void sifirla();
    void sonrakiParcayiGoster();
    int gorunenParcaSayisi() const;
    int toplamParcaSayisi() const;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    struct Parca {
        QPixmap resim;
        QRectF yer;
    };

    QList<Parca> parcalar;
    int gorunen = 0;
};

#endif
