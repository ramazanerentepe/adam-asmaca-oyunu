#include "adamcizimi.h"

#include <QPainter>

static const double IZGARA = 40.0;

AdamCizimi::AdamCizimi(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    parcalar = {
        {QPixmap(":/resim/yatayCizgi.png"), QRectF( 0, 39, 24,  1)},
        {QPixmap(":/resim/dikCizgi.png"),   QRectF( 8,  0,  1, 39)},
        {QPixmap(":/resim/yatayCizgi.png"), QRectF( 8,  0, 20,  1)},
        {QPixmap(":/resim/dikCizgi.png"),   QRectF(27,  1,  1,  5)},
        {QPixmap(":/resim/cember.png"),     QRectF(23,  6,  9,  9)},
        {QPixmap(":/resim/dikCizgi.png"),   QRectF(27, 15,  1, 12)},
        {QPixmap(":/resim/sol.png"),        QRectF(21, 16,  6,  6)},
        {QPixmap(":/resim/sag.png"),        QRectF(28, 16,  6,  6)},
        {QPixmap(":/resim/sol.png"),        QRectF(20, 27,  7,  7)},
        {QPixmap(":/resim/sag.png"),        QRectF(28, 27,  7,  7)},
    };
}

void AdamCizimi::paintEvent(QPaintEvent *)
{
    QPainter boya(this);
    boya.setRenderHint(QPainter::SmoothPixmapTransform);

    const double hw = width() / IZGARA;
    const double hh = height() / IZGARA;

    for (int i = 0; i < gorunen; i++) {
        const QRectF &y = parcalar[i].yer;
        const QRectF hedef(y.x() * hw, y.y() * hh, y.width() * hw, y.height() * hh);
        boya.drawPixmap(hedef, parcalar[i].resim, parcalar[i].resim.rect());
    }
}

void AdamCizimi::sifirla()
{
    gorunen = 0;
    update();
}

void AdamCizimi::sonrakiParcayiGoster()
{
    if (gorunen < parcalar.size()) {
        gorunen++;
        update();
    }
}

int AdamCizimi::gorunenParcaSayisi() const
{
    return gorunen;
}

int AdamCizimi::toplamParcaSayisi() const
{
    return parcalar.size();
}
