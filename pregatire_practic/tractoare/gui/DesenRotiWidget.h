//
// Created by Paul Tal on 25/06/2026.
//

#ifndef TRACTOARE_DESENROTIWIDGET_H
#define TRACTOARE_DESENROTIWIDGET_H

#include <QPainter>
#include <QMouseEvent>
#include <QWidget>

class DesenRotiWidget : public QWidget
{
private:
    std::vector<QRect> rotiDesenate;
    int nrRoti = 0;

public:
    std::function<void()> onClickRoata; // callback atunci cand apasam pe o roata
    void setNrRoti(int newCount)
    {
        nrRoti = newCount;
        repaint(); // fortam redesenarea
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        // desenam rotile
        QPainter painter(this);
        // avem un vector de elemente desenate
        rotiDesenate.clear();

        // pornim cu un offset pt x
        int x = 10;
        // desenam rotile
        for (int i=0;i<nrRoti;i++)
        {
            QRect roataCurenta(x,10, 20, 20);
            painter.setBrush(Qt::darkGray);
            painter.drawEllipse(roataCurenta);

            rotiDesenate.push_back(roataCurenta);

            // mergi la dreapta
            x += 30;
        }
    }

    //
    void mousePressEvent(QMouseEvent* event) override
    {
        // verifica daca dam click intr-o roata
        for (const auto& roata: rotiDesenate)
        {
            if (roata.contains(event->pos()))
            {
                // daca avem callback, il folosim
                if (onClickRoata)
                {
                    onClickRoata();
                }
                break;
            }
        }
    }
};


#endif //TRACTOARE_DESENROTIWIDGET_H
