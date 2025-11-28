#include "racergraph.h"
#include <QDebug>


RacerGraph::RacerGraph(QWidget* parent): LineGraph(parent)
{
    // Low-effort measure to prevent widget from being resized
    // to zero, which would cause problems in resizeEvent.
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

    /*
        ResizeEvent is implemented here to control the position of the racer dot
        over arbitrary resizing of the widget.
        Without this, the racer_point_ would become "derailed", detatched from the line graph
        whenever the widget changes size.
    */

    QSize old_size = e->oldSize();
    QSize new_size = size();

    // Sort of useless check for whether new size is zero, to prevent division errors.
    if(old_size.width() == 0 || old_size.height() == 0) return;

    // Calculate the ratio of how much the widget has changed size in each dimension.
    double x_change_ratio = (double) new_size.width() / (double) old_size.width();
    double y_change_ratio = (double) new_size.height() / (double) old_size.height();

    // Scale the racer point by the same amount in each direction. This will keep it in
    // the correct place on the graph even over excessive resizing.
    racer_point_ = {racer_point_.x() * x_change_ratio, racer_point_.y() * y_change_ratio};
}

void RacerGraph::drawRacerPoint(QPainter &p)
{
    // Current temporary implementation just slaps a simple dot on screen.
    // I plan to make it a refined circle-with-outline style dot in the future.
    QPen outlinepen = QPen();
    outlinepen.setColor(racer_outline_color_);
    outlinepen.setWidth(racer_radius_);
    //QBrush fillbrush = QBrush();
    //fillbrush.setColor(racer_color_);
    p.setPen(outlinepen);
    //p.setBrush(fillbrush);

    p.drawPoint(racer_point_); // slap!
}

void RacerGraph::updateRacer(double delta, double speed_multiplier)
{
    // if there is no graph left to travel, just return.
    if(racer_at_end_ || dataCount() < 2) return;

    // if the racer is at the very beginning of the graph, make
    // sure the line-segment-indexes are correct,
    // and that the racer_point_ is actually at the first point.
    if(racer_at_start_){
        straight_ix1_ = 0;
        straight_ix2_ = 1;
        racer_point_ = toLocal(samplePoint(straight_ix1_));
        racer_at_start_ = false;
    }

    // Get the current line segment end points in screen space.
    QPointF straight_p1 = toLocal(samplePoint(straight_ix1_));
    QPointF straight_p2 = toLocal(samplePoint(straight_ix2_));

    // Calculate the vector of the line segment that racer_point_ is
    // currently sitting on.
    QPointF racer_dir = straight_p2 - straight_p1;

    // If the segment doesn't exist, just return (should never happen)
    if(len(racer_dir) == 0) return;

    // Move the racer_point_ in the right direction by the right amount.
    // delta represents the time step since the last update, and
    // speed multiplier is an external control for the overall speed of the animation.
    racer_point_ += norm(racer_dir) * racer_speed_ * delta * speed_multiplier;

    // If the racer point has overshot the current line segment,
    // The line segment is updated, and the racer dot is shifted on top of the new one.
    // While-loop instead of if-statement, because it may happen that racer_point_
    // overshoots MULTIPLE line segments in one time step.
    while(len(racer_point_ - straight_p1) > len(straight_p2 - straight_p1))
    {
        // Next line segment is the next point pair.
        straight_ix1_++;
        straight_ix2_++;

        // If the latter index is no longer in bounds, that means the racer has reached the end.
        if(straight_ix2_ == dataCount()){
            racer_at_end_ = true;
            racer_point_ = toLocal(samplePoint(dataCount()-1));
            emit racerReachedEnd();
            return;
        }

        // set racer point to be at the length of the overshoot
        // along the next line segment.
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

void RacerGraph::setRacerSpeed(double new_speed)
{
    racer_speed_ = new_speed;
}

float RacerGraph::racerSpeed() const
{
    return racer_speed_;
}

float RacerGraph::totalDistance() const
{
    if(dataCount() < 2) return 0.0;

    float total_distance = 0.0;
    for(size_t i = 0; i < dataCount()-1; i++){
        total_distance += dist(toLocal(samplePoint(i)), toLocal(samplePoint(i+1)));
    }
    return total_distance;
}

float RacerGraph::racerDistance() const
{
    if(dataCount() < 2) return 0.0;

    float total_distance = 0.0;

    for(size_t i = 0; i < straight_ix1_; i++){
        total_distance += dist(toLocal(samplePoint(i)), toLocal(samplePoint(i+1)));
    }

    total_distance += dist(racer_point_, toLocal(samplePoint(straight_ix1_)));

    return total_distance;
}

float RacerGraph::racerProgress() const
{
    if(dataCount() < 2) return 1.0;
    float total_distance = totalDistance();
    if(total_distance == 0) return 1.0;
    if(racer_at_end_) return 1.0;
    if(racer_at_start_) return 0.0;
    return racerDistance() / total_distance;
}

float RacerGraph::racerPosX() const
{
    return racer_point_.x();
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

double RacerGraph::dist(const QPointF &a, const QPointF &b)
{
    return len(a-b);
}
