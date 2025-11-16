#include "racergraph.h"
#include <QDebug>


RacerGraph::RacerGraph(QWidget* parent): LineGraph(parent)
{
    setMinimumSize(1,1);
}

void RacerGraph::paintEvent(QPaintEvent*)
{
    QPainter p = QPainter(this);
    p.setRenderHint(QPainter::Antialiasing);
    drawGrid(p);
    drawLine(p);
    drawRacerPoint(p);
}

void RacerGraph::resizeEvent(QResizeEvent *e)
{
    QSize old_size = e->oldSize();
    QSize new_size = size();

    if(old_size.width() == 0 || old_size.height() == 0) return;

    double x_change_ratio = (double) new_size.width() / (double) old_size.width();
    double y_change_ratio = (double) new_size.height() / (double) old_size.height();

    racer_point_ = {racer_point_.x() * x_change_ratio, racer_point_.y() * y_change_ratio};
}

void RacerGraph::drawRacerPoint(QPainter &p)
{
    QPen outlinepen = QPen();
    outlinepen.setColor(racer_outline_color_);
    outlinepen.setWidth(racer_radius_);
    QBrush fillbrush = QBrush();
    fillbrush.setColor(racer_color_);
    p.setPen(outlinepen);
    p.setBrush(fillbrush);

    p.drawPoint(racer_point_);
}

void RacerGraph::updateRacer(double delta, double speed_multiplier)
{
    if(racer_at_end_ || dataCount() < 2) return;
    if(racer_at_start_){
        straight_ix1_ = 0;
        straight_ix2_ = 1;
        racer_point_ = toLocal(samplePoint(straight_ix1_));
        racer_at_start_ = false;
    }
    QPointF straight_p1 = toLocal(samplePoint(straight_ix1_));
    QPointF straight_p2 = toLocal(samplePoint(straight_ix2_));

    QPointF racer_dir = straight_p2 - straight_p1;
    if(len(racer_dir) == 0) return;
    racer_point_ += norm(racer_dir) * racer_speed_ * delta * speed_multiplier;

    while(len(racer_point_ - straight_p1) > len(straight_p2 - straight_p1)){

        straight_ix1_++;
        straight_ix2_++;
        if(straight_ix2_ == dataCount()){
            racer_at_end_ = true;
            racer_point_ = toLocal(samplePoint(dataCount()-1));
            return;
        }

        QPointF overshoot = racer_point_ - straight_p1 - racer_dir;
        straight_p1 = toLocal(samplePoint(straight_ix1_));
        straight_p2 = toLocal(samplePoint(straight_ix2_));
        racer_dir = straight_p2 - straight_p1;
        racer_point_ = straight_p1 + norm(racer_dir) * len(overshoot);
    }
}

void RacerGraph::setRacerToStart()
{
    if(dataCount() > 0) racer_point_ = toLocal(samplePoint(0));
    else racer_point_ = {0,0};
    racer_at_start_ = true;
    straight_ix1_ = 0;
    straight_ix2_ = 1;
    racer_at_end_ = false;
}

QPointF RacerGraph::norm(const QPointF &p)
{
    if(p == QPointF{0.0,0.0}) return p;
    return p / len(p);
}

double RacerGraph::len(const QPointF &p)
{
    return std::sqrt(p.x() * p.x() + p.y() * p.y());
}
