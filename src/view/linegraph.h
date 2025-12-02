#ifndef LINEGRAPH_H
#define LINEGRAPH_H

#include <QWidget>
#include <vector>
#include <QPainter>

/*
    Author: Patrik Reitkivi
    St.num: 151106280

    LineGraph is a specialized QWidget that contains data for a real-valued line graph,
    and displays it according to a specified 2D-range.
    Basically, it's a very simple line graph widget.
    Serves as a base class for RacerGraph.
*/

// Error value for when trying to sample the graph incorrectly.
const double UNDEF = std::numeric_limits<double>::max();

class LineGraph : public QWidget
{
    Q_OBJECT
public:
    explicit LineGraph(QWidget *parent = nullptr);

    // METHODS FOR CONTROLLING DATA AND RANGE

    // Insert new data point into graph while respecting ordering.
    // If added data point has same x-value as some pre-existing point,
    // the new value overwrites the old one.
    void addDataPoint(QPointF p);

    // clear data or exchange all data points with new_data
    void resetData(std::vector<QPointF>* new_data = nullptr);

    // Control visible range of graph
    void setRange(double x_min, double x_max, double y_min, double y_max);
    void setRange(QRectF range);
    void setRangeX(double x_min, double x_max);
    void setRangeY(double y_min, double y_max);

    // Automatically change visible range to fit the graph.
    // x_margin and y_margin will add extra padding as desired.
    void fitGraph(double x_margin = 0.0, double y_margin = 0.0);

    // Set the dimensions of the grid cells.
    // if x_step or y_step is non-positive, the corresponding grid
    // lines will be disabled.
    void setGridSize(double x_step, double y_step);

    // METHODS FOR GETTING INFORMATION FROM THE GRAPH

    // Get the y-value of the graph at x.
    //If the graph is not defined at x, return UNDEF.
    double sampleAt(double x) const;

    // Get the i:th QPointF in datapoints_.
    // Return UNDEF-point if i is an invalid index.
    QPointF samplePoint(size_t i) const;

    // Getters for range and data count
    QRectF range() const;
    QSizeF rangeX() const;
    QSizeF rangeY() const;
    QSizeF gridSize() const;
    size_t dataCount() const;

    // Return the y-value at the min/max point in datapoints.
    // Because graph changes direction only at data points,
    // min/max value is guaranteed to be at one of them.
    double graphMin() const;
    double graphMax() const;

    // Finds not the visible range of the graph, but
    // the minimum bounding rect that contains all the datapoints.
    QRectF graphBounds() const;

    // Reimplemented QWidget::paintEvent
    // that calls specialized drawing methods for LineGraph
    void paintEvent(QPaintEvent*);

    void setLineColor(QRgb col);
signals:

protected:
    // convert points from the graph range (x_min_max y_min_max) to screen space, widget's "local space".
    // Essential to drawing the graph.
    QPointF toLocal(const QPointF& p) const;

    // Calculate "real valued modulo" to keep val within the range [a,b].
    // Currently unused.
    double wrapToRangeF(double val, double range_a, double range_b);

    // Painting methods for main graph elements.
    void drawGrid(QPainter& p);
    void drawLine(QPainter& p);

private:

    // Some random colors.
    static const size_t COLOR_COUNT = 8;
    static constexpr QRgb COLOR_OPTIONS[COLOR_COUNT] = {0xdb1c0a,
                                                        0xdb730a,
                                                        0xb2b527,
                                                        0x40b501,
                                                        0x00cecb,
                                                        0x0c29ce,
                                                        0x972ae0,
                                                        0xce2994};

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

    // (UNIMPLEMENTED/UNUSED) Aspect ratio control.
    // By default, aspect ratio is controlled excternally by other QWidgets and QLayouts.
    bool force_aspect_ = false;
    double aspect_xy_ = 1.0;

    // Grid cell dimensions
    double x_step_ = 10.0;
    double y_step_ = 10.0;

    // Line weight and color stuff
    QRgb line_color_ = 0xFF5511;
    double line_weight_ = 2.0;
    QRgb grid_color_ = 0xAAAAAA;
    double grid_weight_ = 1.0;
};

#endif // LINEGRAPH_H
