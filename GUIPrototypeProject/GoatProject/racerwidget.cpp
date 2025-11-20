#include <QHBoxLayout>
#include <QGridLayout>
#include "racerwidget.h"

RacerWidget::RacerWidget(QWidget *parent)
    : QWidget{parent}
{
    QHBoxLayout* hbox = new QHBoxLayout(this);
    hbox->setContentsMargins(10,10,10,10);

    QGridLayout* grid = new QGridLayout(this);
    hbox->addLayout(grid);

    QLabel* city_label = new QLabel(this);
    city_label->setText("City:");
    grid->addWidget(city_label, 0, 0);

    city_box_ = new QComboBox(this);
    city_box_->addItem("Test");
    city_box_->addItem("Zest");
    grid->addWidget(city_box_, 0, 1);

    race_pos_label_ = new QLabel(this);
    race_pos_label_->setText("1st");
    grid->addWidget(race_pos_label_, 1, 0, 2, 1);

    QLabel* speed_title_label = new QLabel(this);
    speed_title_label->setText("Speed:");
    grid->addWidget(speed_title_label, 1, 1);

    speed_label_ = new QLabel(this);
    speed_label_->setText("100.0");
    grid->addWidget(speed_label_, 2, 1);

    racer_graph_ = new RacerGraph(this);
    hbox->addWidget(racer_graph_,1);

    addDemoPoints();
}

void RacerWidget::paintEvent(QPaintEvent* e)
{
    QPainter painter = QPainter(this);
    QPen pen = QPen();
    pen.setColor(0x012345);
    pen.setWidth(5);
    painter.drawRoundedRect(1,1,geometry().width()-1, geometry().height()-1, 10,10);
    QWidget::paintEvent(e);
}

void RacerWidget::doTimeStep(float delta, float speed_mult)
{
    racer_graph_->updateRacer(delta, speed_mult);
}

void RacerWidget::restart()
{
    addDemoPoints();
    racer_graph_->setRacerToStart();
}

void RacerWidget::addDemoPoints()
{
    // std::vector<QPointF> new_demo_points = {};
    // new_demo_points.reserve(25);
    racer_graph_->resetData();

    QPointF random_point = {0.0, 0.0};
    for(int i = 0; i < 25; i++){
        random_point.setX((double)(std::rand() % 1000)/10.0);
        random_point.setY((double)(std::rand() % 500)/10.0);
        racer_graph_->addDataPoint(random_point);
        //new_demo_points.push_back(random_point);
    }

    racer_graph_->fitGraph(10,10);
    //racer_line_->resetData(&new_demo_points);
}
