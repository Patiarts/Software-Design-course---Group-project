#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include "racerwidget.h"

RacerWidget::RacerWidget(QWidget *parent)
    : QWidget{parent}
{
    QHBoxLayout* hbox = new QHBoxLayout(this);
    hbox->setContentsMargins(10,10,10,10);

    QGridLayout* grid = new QGridLayout(this);
    hbox->addLayout(grid);

    city_box_ = new QComboBox(this);
    city_box_->addItem("Test");
    city_box_->addItem("Zest");
    city_box_->addItem("Nest");
    city_box_->addItem("Best");
    city_box_->addItem("Rest");
    city_box_->addItem("Lest");
    city_box_->addItem("Pest");
    city_box_->addItem("Jest");
    city_box_->addItem("West");
    city_box_->addItem("Fest");
    city_box_->addItem("Vest");
    //connect(city_box_, &QComboBox::currentTextChanged, this, &RacerWidget::onCityBoxTextChanged);
    grid->addWidget(city_box_, 0, 0, 1, 2);

    race_pos_label_ = new QLabel(this);
    race_pos_label_->setFont(QFont("", 20));
    race_pos_label_->setText("1st");
    grid->addWidget(race_pos_label_, 1, 0, 1, 2);

    QLabel* speed_title_label = new QLabel(this);
    speed_title_label->setText("Speed:");
    grid->addWidget(speed_title_label, 2, 0);

    speed_label_ = new QLabel(this);
    speed_label_->setNum(100.0);
    speed_label_->setMinimumWidth(30);
    speed_label_->setMaximumWidth(30);
    grid->addWidget(speed_label_, 2, 1);

    grid->setRowStretch(3,1);

    racer_graph_ = new RacerGraph(this);
    connect(racer_graph_, &RacerGraph::racerReachedEnd, this, &RacerWidget::onRacerReachedEnd);
    hbox->addWidget(racer_graph_,1);

    QPushButton* close_button = new QPushButton(this);
    close_button->setText("X");
    close_button->setFixedSize(25,25);
    connect(close_button, &QPushButton::pressed, this, &RacerWidget::onCloseButtonPressed);
    hbox->addWidget(close_button,0, Qt::AlignTop);

    addDemoPoints();
}

void RacerWidget::paintEvent(QPaintEvent* e)
{
    QPainter painter = QPainter(this);
    QPen pen = QPen();
    pen.setColor(0x888888);
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.drawRoundedRect(2,2,geometry().width()-3, geometry().height()-3, 10,10);
    QWidget::paintEvent(e);
}

void RacerWidget::doTimeStep(float delta, float speed_mult)
{
    racer_graph_->updateRacer(delta, speed_mult);
    speed_label_->setNum(racer_graph_->racerProgress());
}

void RacerWidget::newDemoPoints()
{
    addDemoPoints();
}

void RacerWidget::restart()
{
    racer_graph_->setRacerToStart();
}


RacerGraph *RacerWidget::graph()
{
    return racer_graph_;
}

int RacerWidget::pos() const
{
    return race_pos_;
}

void RacerWidget::setPos(int new_pos)
{
    race_pos_ = new_pos;
    updatePosText();
}

void RacerWidget::updatePosText()
{
    QString new_text = "";
    switch(race_pos_){
    case 1:
        new_text = "1st"; break;
    case 2:
        new_text = "2nd"; break;
    case 3:
        new_text = "3rd"; break;
    default:
        new_text = QString::number(race_pos_) + "th";
    }
    race_pos_label_->setText(new_text);
}

void RacerWidget::addDemoPoints()
{
    // std::vector<QPointF> new_demo_points = {};
    // new_demo_points.reserve(25);
    racer_graph_->resetData();
    racer_graph_->addDataPoint({0, 25});
    racer_graph_->addDataPoint({100,25});

    QPointF random_point = {0.0, 0.0};
    for(int i = 0; i < 25; i++){
        random_point.setX((double)(std::rand() % 1000)/10.0);
        random_point.setY((double)(std::rand() % 500)/10.0);
        racer_graph_->addDataPoint(random_point);
        //new_demo_points.push_back(random_point);
    }

    racer_graph_->fitGraph();
    racer_graph_->setRacerToStart();
    //racer_line_->resetData(&new_demo_points);
}
