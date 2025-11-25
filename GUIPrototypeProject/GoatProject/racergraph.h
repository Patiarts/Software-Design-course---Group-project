#ifndef RACERGRAPH_H
#define RACERGRAPH_H

#include <QResizeEvent>
#include "linegraph.h"


/*
    Author: Patrik Reitkivi
    St.num: 151106280

    RacerGraph is a line graph widget that controls and animates a "racer dot".
    The racer dot moves forward along the line of the graph at a specified speed.
    Note that this speed is relative to the graph line on screen, and not the x or y axis.
    "On screen" means that the speed is also not relative to the size of the widget.
    It's like this, because the purpose of the racer dot is not to accurately represent the
    distances, ranges and dimensions of the graph, but to just move intuitively. This is
    further commented about above the racer_point_ member variable and in the implementation
    the resizeEvent method.
    RacerGraph inherits from LineGraph. It's basically a LineGraph with a moving dot slapped on top.
*/


class RacerGraph : public LineGraph
{
    Q_OBJECT
public:
    RacerGraph(QWidget* parent = nullptr);


    // Calculate new racer position based on it's speed and time step since last update.
    // Handles the animation of the racer dot.
    void updateRacer(double delta, double speed_multiplier);
    void setRacerToStart();
    void setRacerSpeed();

    float racerSpeed() const;
    float totalDistance() const;
    float racerDistance() const;
    float racerProgress() const;
    float racerPosX() const;

    // Reimplementing QWidget::paintEvent and QWidget::resizeEvent.
    void paintEvent(QPaintEvent*);
    void resizeEvent(QResizeEvent* e);

signals:
    void racerReachedEnd();

private:
    // Additional painter method for drawing the racer_point_.
    void drawRacerPoint(QPainter& p);

    // Simple utility methods for calculating important information about QPointFs.
    static QPointF norm(const QPointF& p);
    static double len(const QPointF& p);
    static double dist(const QPointF& a, const QPointF& b);

    /*
        The racing point is represented as a point and a speed.
        Note that the racer point does NOT exists in the same value space as the line graph,
        but in "screen space", in the Widgets "local space" or "draw space".
        Basically, it lives on top of the GRAPHICS of the line graph, not the theoretical graph itself.
            This means that if the graph is physically smaller on screen, the racer_dot_ will have less
        distance to travel to the end of the graph! This makes the size of the graph relevant to the
        durations and results of races! (I find this to be undesireable behaviour)
            This decision was made to keep the points moving consistently and intuitively.
        If the points lived in the same space as the graph, then the graphics of the point would move
        at different screen-speeds in the x and y directions, if the graph widget is not the exact same shape
        as the 2D-range of the LineGraph. (I might be able to demonstrate this in TA meeting).
    */
    QPointF racer_point_ = QPointF{0.0,0.0};
    double racer_speed_ = 75.0;

    // The position of the racer point should always be locked between a pair
    // of data points on a line graph. These index variables track which pair that is.
    size_t straight_ix1_ = 0;
    size_t straight_ix2_ = 1;

    // Used to stop the racer_point_ from moving out of bounds (incomplete implementation)
    bool racer_at_start_ = true;
    bool racer_at_end_ = false;

    // Graphics of the racer point (incomplete implementation)
    QRgb racer_color_ = 0x22AA00;
    QRgb racer_outline_color_ = 0x000000;
    double racer_radius_ = 6.0;
};

#endif // RACERGRAPH_H
