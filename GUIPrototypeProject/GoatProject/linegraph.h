#ifndef LINEGRAPH_H
#define LINEGRAPH_H

#include <QWidget>
#include <vector>
#include <QPainter>

const double UNDEF = std::numeric_limits<double>::max();

class LineGraph : public QWidget
{
    Q_OBJECT
public:
    explicit LineGraph(QWidget *parent = nullptr);

    // Methods for controlling data and range
    void addDataPoint(QPointF p);
    void resetData(std::vector<QPointF>* new_data = nullptr);
    void setRange(double x_min, double x_max, double y_min, double y_max);
    void setRangeX(double x_min, double x_max);
    void setRangeY(double y_min, double y_max);
    void fitGraph(double x_margin = 0.0, double y_margin = 0.0);
    void setGridSize(double x_step, double y_step);

    // Methods for getting information from the graph
    double sampleAt(double t) const;
    QPointF samplePoint(size_t i) const;
    QRectF range() const;
    QSizeF rangeX() const;
    QSizeF rangeY() const;
    size_t dataCount() const;
    double graphMin() const;
    double graphMax() const;

    // Reimplemented QWidget::paintEvent
    void paintEvent(QPaintEvent*);
signals:

protected:
    // toLocal converts points from the graph range (x_min_max y_min_max) to screen space, widget's "local space"
    QPointF toLocal(const QPointF& p);

    // wratToRangeF does "real valued modulo" to keep val within the bounds of [a,b]
    double wrapToRangeF(double val, double range_a, double range_b);

    // Painting methods for main graph elements
    void drawGrid(QPainter& p);
    void drawLine(QPainter& p);

private:

    /* Vector containing the points that will be graphed.
       Storing 2D-points allows the data points to be spaced non-regularly,
       unlike a list of values (not points) that assumes each time step to be the same.
       while a std::set would enforce ordering, here vector is preferred
       for quick back insertion and simple indexing, at the cost of making ordering slower. */
    std::vector<QPointF> datapoints_ = {};

    // view range variables
    double x_min_ = 0.0;
    double x_max_ = 100.0;
    double y_min_ = 0;
    double y_max_ = 100.0;

    // Aspect ratio control. By default, aspect ratio is controlled excternally
    // by other QWidgets and QLayouts.
    bool force_aspect_ = false;
    double aspect_xy_ = 1.0;

    // Grid size variables
    double x_step_ = 10.0;
    double y_step_ = 10.0;

    // Line weight and color stuff
    QRgb line_color_ = 0xFF5511;
    double line_weight_ = 2.0;
    QRgb grid_color_ = 0x888888;
    double grid_weight_ = 1.0;
};

#endif // LINEGRAPH_H
