//
// Created by Paul Tal on 26/06/2026.
//

#ifndef EXAMEN_PRACTIC_DESENWIDGET_H
#define EXAMEN_PRACTIC_DESENWIDGET_H

#include <QWidget>
#include <QPainter>
#include <array>

class DesenWidget : public QWidget
{
private:
    // array de exact 4 pozitii, poate era mai ok cu un struct
    std::array<int, 4> numarUtilajePeCilindri {0, 0, 0, 0};

public:
    void setCilindrii(const std::array<int, 4>& valoriNoi)
    {
        numarUtilajePeCilindri = valoriNoi;
        update();
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        Q_UNUSED(event);

        QPainter painter(this);
        int total = 0;
        for (const int valoare: numarUtilajePeCilindri)
        {
            total += valoare;
        }

        // calculam pozitia si setam o dimensiune
        const int spacing = width() / 4;
        const int centruY = height() / 2;
        const int diametruMinim = 20;
        const int diametruMaxim = 100;

        // desenam cele 4 cercuri
        for (int i = 0; i < 4; i++)
        {
            const int centruX = spacing / 2 + i * spacing;
            int diametru = diametruMinim;
            if (total > 0)
            {
                // creste porportional cu cate sunt
                diametru += (diametruMaxim - diametruMinim) * numarUtilajePeCilindri[i] / total;
            }

            QRect cerc(centruX - diametru / 2, centruY - diametru / 2, diametru, diametru);
            painter.setBrush(QColor(Qt::darkGray));
            painter.drawEllipse(cerc);
        }
    }
};

#endif //EXAMEN_PRACTIC_DESENWIDGET_H
