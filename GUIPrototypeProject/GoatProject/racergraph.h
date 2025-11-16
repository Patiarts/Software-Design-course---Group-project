#ifndef RACERGRAPH_H
#define RACERGRAPH_H

#include <QResizeEvent>
#include "linegraph.h"

class RacerGraph : public LineGraph
{
public:
    RacerGraph(QWidget* parent = nullptr);
    void updateRacer(double delta, double speed_multiplier);
    void setRacerToStart();

    void paintEvent(QPaintEvent*);
    void resizeEvent(QResizeEvent* e);

private:

    void drawRacerPoint(QPainter& p);


    static QPointF norm(const QPointF& p);
    static double len(const QPointF& p);

    QPointF racer_point_ = QPointF{0.0,0.0};
    size_t straight_ix1_ = 0;
    size_t straight_ix2_ = 1;
    double racer_speed_ = 75.0;
    bool racer_at_start_ = true;
    bool racer_at_end_ = false;

    QRgb racer_color_ = 0x22AA00;
    QRgb racer_outline_color_ = 0x000000;
    double racer_radius_ = 6.0;
};

#endif // RACERGRAPH_H
