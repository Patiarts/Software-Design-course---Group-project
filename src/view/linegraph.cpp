#include <cmath>
#include <algorithm>
#include "linegraph.h"

LineGraph::LineGraph(QWidget *parent)
    : QWidget{parent}
{}

void LineGraph::addDataPoint(QPointF p)
{
    // If the new data point is the first one or if it is already
    // "next", just push it to the end of datapoints_.
    if(datapoints_.empty() || p.x() > datapoints_.back().x()){
        datapoints_.push_back(p);
        return;
    }

    // Do a binary search and insert new value according to it's x value.
    // If new x value equals some old one, the value is replaced.
    size_t search_bottom = 0;
    size_t search_top = datapoints_.size()-1;
    size_t search_ix = 0;
    double x_at_ix = 0;

    while(search_top - search_bottom > 1)
    {
        search_ix = (search_top + search_bottom) / 2;
        x_at_ix = datapoints_[search_ix].x();

        if(x_at_ix == p.x()){ // Replace if graph already has a value at x
            datapoints_[search_ix] = p;
            return;
        }

        if(x_at_ix < p.x()) search_bottom = search_ix;
        else if(x_at_ix > p.x()) search_top = search_ix;
    }

    // Check if new point should be first, and that pre-existing x-values are replaced.
    if(p.x() < datapoints_[search_bottom].x()) datapoints_.insert(datapoints_.begin(), p);
    else if(p.x() == datapoints_[search_bottom].x()) datapoints_[search_bottom] = p;
    else if(p.x() == datapoints_[search_ix].x()) datapoints_[search_ix] = p;
    else if(p.x() == datapoints_[search_top].x()) datapoints_[search_top] = p;

    // If all is right, insert new point in it's proper place.
    else datapoints_.insert(datapoints_.begin() + search_top, p);
}

void LineGraph::resetData(std::vector<QPointF>* new_data)
{
    // Make the graph a random color for joy (a last minute addition)
    QRgb rand_col = COLOR_OPTIONS[rand()%COLOR_COUNT];
    setLineColor(rand_col);

    if(new_data == nullptr){
        datapoints_.clear();
        return;
    }
    datapoints_.swap(*new_data);
    if(datapoints_.empty()) return;

    // comparison lambda for QPointF x-values
    auto cmp = [](const QPointF& a, const QPointF& b)->bool { return a.x() < b.x(); };

    // Make sure new data is sorted by x. If not, sort it.
    if(std::is_sorted(datapoints_.begin(), datapoints_.end(), cmp)) return;
    std::sort(datapoints_.begin(), datapoints_.end(), cmp);
}

void LineGraph::setRange(double x_min, double x_max, double y_min, double y_max)
{
    x_min_ = x_min;
    x_max_ = x_max;
    y_min_ = y_min;
    y_max_ = y_max;
}

void LineGraph::setRange(QRectF range)
{
    x_min_ = range.x();
    x_max_ = range.width();
    y_min_ = range.y();
    y_max_ = range.height();
}

void LineGraph::setRangeX(double x_min, double x_max)
{
    x_min_ = x_min;
    x_max_ = x_max;
}

void LineGraph::setRangeY(double y_min, double y_max)
{
    y_min_ = y_min;
    y_max_ = y_max;
}

void LineGraph::fitGraph(double x_margin, double y_margin)
{
    if(datapoints_.empty()) return;
    double new_x_min = datapoints_.front().x() - x_margin;
    double new_x_max = datapoints_.back().x() + x_margin;
    double new_y_min = graphMin() - y_margin;
    double new_y_max = graphMax() + y_margin;
    setRange(new_x_min, new_x_max, new_y_min, new_y_max);
}

void LineGraph::setGridSize(double x_step, double y_step)
{
    x_step_ = x_step;
    y_step_ = y_step;
}

double LineGraph::sampleAt(double x) const
{
    // If no points, not sampleable.
    if(datapoints_.size() == 0) return UNDEF;

    // If t comes before first point, not sampleable.
    if(x < datapoints_[0].x()) return UNDEF;

    // If just one point,
    if(datapoints_.size() == 1){
        if(x == datapoints_[0].x()) return datapoints_[0].y(); // sampleable only if exactly there.
        return UNDEF;
    }

    // Try to find the two QPointFs between which t lies.
    size_t i = 0;
    for(i = 0; i < datapoints_.size()-1; i++){
        if(x <= datapoints_[i].x()) break;
    }
    // If no such pair exists, not sampleable (t is past data range)
    if(i == datapoints_.size()) return UNDEF;

    // otherwise,
    QPointF p1 = datapoints_[i-1];
    QPointF p2 = datapoints_[i];

    // Lerp between those points.
    double lerp_t = (x - p1.x())/(p2.x()-p1.x());
    QPointF lerp_point = p1 + lerp_t*(p2-p1);
    return lerp_point.y();
}

QPointF LineGraph::samplePoint(size_t i) const
{
    if(i >= datapoints_.size()) return {UNDEF, UNDEF};
    return datapoints_.at(i);
}

QRectF LineGraph::range() const
{
    return {x_min_, y_min_, x_max_, y_max_};
}

QSizeF LineGraph::rangeX() const
{
    return {x_min_, x_max_};
}

QSizeF LineGraph::rangeY() const
{
    return {y_min_, y_max_};
}

QSizeF LineGraph::gridSize() const
{
    return {x_step_, y_step_};
}

size_t LineGraph::dataCount() const
{
    return datapoints_.size();
}

double LineGraph::graphMin() const
{
    if(datapoints_.empty()) return UNDEF;
    double new_y = 0.0;
    double min_y = samplePoint(0).y();
    for(size_t i = 1; i < datapoints_.size(); i++){
        new_y = samplePoint(i).y();
        if(new_y < min_y) min_y = new_y;
    }
    return min_y;
}

double LineGraph::graphMax() const
{
    if(datapoints_.empty()) return UNDEF;
    double new_y = 0.0;
    double max_y = samplePoint(0).y();
    for(size_t i = 1; i < datapoints_.size(); i++){
        new_y = samplePoint(i).y();
        if(new_y > max_y) max_y = new_y;
    }
    return max_y;
}

QRectF LineGraph::graphBounds() const
{
    if(datapoints_.empty()) return {UNDEF, UNDEF, UNDEF, UNDEF};
    double x_min = datapoints_.front().x();
    double x_max = datapoints_.back().x();
    double y_min = graphMin();
    double y_max = graphMax();
    return {x_min, y_min, x_max, y_max};
}

void LineGraph::drawGrid(QPainter& painter)
{
    QPen gridpen = QPen();
    gridpen.setColor(grid_color_);
    gridpen.setWidth(grid_weight_ +2);
    painter.setPen(gridpen);

    double pos = 0.0; // Grid origin is at {0,0}.
    QPointF p1{0,0};
    QPointF p2{0,0};
    const QPointF text_gap = {2,-2}; // last minute change: draw numbers, too

    // Last minute change: draw axis, too.
    p1 = toLocal({x_min_, 0});
    p2 = toLocal({x_max_, 0});
    painter.drawLine(p1,p2);
    p1 = toLocal({0, y_min_});
    p2 = toLocal({0, y_max_});
    painter.drawLine(p1,p2);

    gridpen.setWidth(grid_weight_);
    painter.setPen(gridpen);

    // Draw outline
    QRect geom = geometry();
    painter.drawRect(1,1, geom.width()-1, geom.height()-1);

    if(x_step_ <= 0.0) goto DRAW_HORIZONTAL_LINES;

    // Draw vertical grid lines. First go backwards, then forwards from 0.0.
    while(pos > x_min_){
        p1 = toLocal({pos, y_min_});
        p2 = toLocal({pos, y_max_});
        painter.drawLine(p1, p2);
        painter.drawText(p1 + text_gap, QString::number(pos));
        pos -= x_step_;
    }
    pos = x_step_;
    while(pos < x_max_){
        p1 = toLocal({pos, y_min_});
        p2 = toLocal({pos, y_max_});
        painter.drawLine(p1, p2);
        painter.drawText(p1 + text_gap, QString::number(pos));
        pos += x_step_;
    }
    pos = 0.0;

DRAW_HORIZONTAL_LINES:
    if(y_step_ <= 0.0) return;

    while(pos > y_min_){
        p1 = toLocal({x_min_, pos});
        p2 = toLocal({x_max_, pos});
        painter.drawLine(p1, p2);
        painter.drawText(p1 + text_gap, QString::number(pos));
        pos -= y_step_;
    }
    pos = y_step_;
    while(pos < y_max_){
        p1 = toLocal({x_min_, pos});
        p2 = toLocal({x_max_, pos});
        painter.drawLine(p1, p2);
        painter.drawText(p1 + text_gap, QString::number(pos));
        pos += y_step_;
    }

}

void LineGraph::drawLine(QPainter& p)
{
    if(datapoints_.empty()) return;

    QPen linepen = QPen();
    linepen.setColor(line_color_);
    linepen.setWidthF(line_weight_);
    p.setPen(linepen);

    QPointF p1{0,0};
    QPointF p2{0,0};
    for(size_t i = 0; i < datapoints_.size()-1; i++){
        // Graph cannot be drawn based on the raw values in datapoints_.
        // Each point pair must be converted to screen space by toLocal.
        p1 = toLocal(datapoints_[i]);
        p2 = toLocal(datapoints_[i+1]);
        p.drawLine(p1,p2);       
    }
}

QPointF LineGraph::toLocal(const QPointF &p) const
{
    // "normalize" x and y. If these values are in the range [0,1], then
    // x and y are within the visible range of the graph. Otherwise, they are not.
    double x_norm = 0.0;
    if(x_min_ != x_max_) x_norm = (p.x() - x_min_)/(x_max_ - x_min_);
    double y_norm = 0.0;
    if(y_min_ != y_max_) y_norm = (p.y() - y_min_)/(y_max_ - y_min_);

    // Scaling the normalized x and y by the current dimensions of the widget.
    QRect geom = geometry();
    double x_local = x_norm * geom.width();
    double y_local = geom.height() - y_norm * geom.height();

    // This process yields x and y values relative to the size of the widget.
    return QPointF{x_local, y_local};
}

double LineGraph::wrapToRangeF(double val, double range_a, double range_b)
{
    double range_len = range_b - range_a;
    if(range_len == 0) return 0.0;

    // "Which multiple of [a,b] first reachers val?"
    double multiplier = std::ceil(val/range_len);
    // Reduce val by that amount. This "wraps" it to be close to [a,b].
    double wrapped = val - multiplier * range_len;
    return wrapped;
}


void LineGraph::paintEvent(QPaintEvent *)
{
    QPainter p = QPainter(this);
    p.setRenderHint(QPainter::Antialiasing);
    drawGrid(p);
    drawLine(p);
}

void LineGraph::setLineColor(QRgb col)
{
    line_color_ = col;
}

