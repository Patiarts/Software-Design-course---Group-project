#include <QHBoxLayout>
#include <QVBoxLayout>
#include <ctime>
#include "mainwindow.h"
#include "racergraph.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(800, 300);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout* vbox = new QVBoxLayout(central);
    QHBoxLayout* hbox = new QHBoxLayout(central);
    vbox->addLayout(hbox);

    play_button_ = new QPushButton(central);
    hbox->addWidget(play_button_);
    play_button_->setText("Play");
    connect(play_button_, &QPushButton::pressed, this, &MainWindow::onPlayButtonPressed);

    QPushButton* reset_button = new QPushButton(central);
    hbox->addWidget(reset_button);
    reset_button->setText("Reset");
    connect(reset_button, &QPushButton::pressed, this, &MainWindow::onResetButtonPressed);

    speed_slider_ = new QSlider(Qt::Orientation::Horizontal, central);
    hbox->addWidget(speed_slider_, 1);
    speed_slider_->setRange(MIN_SLIDER_VAL, MAX_SLIDER_VAL);
    speed_slider_->setValue(10);

    racer_line_ = new RacerGraph(central);
    vbox->addWidget(racer_line_, 1);

    addDemoPoints();

    timer_ = new QTimer(this);
    timer_->setInterval(10);
    timer_->setSingleShot(false);
    connect(timer_, &QTimer::timeout, this, &MainWindow::onTimerTimeout);
    timer_->stop();

    std::srand(0);
}

MainWindow::~MainWindow() {}

void MainWindow::onTimerTimeout()
{
    double speed_mult = (double) speed_slider_->value() / 10.0;
    racer_line_->updateRacer(UPDATE_RATE_SEC, speed_mult);
    update();
}

void MainWindow::onPlayButtonPressed()
{
    if(is_playing_){
        play_button_->setText("Play");
        timer_->stop();
    }
    else{
        play_button_->setText("Pause");
        timer_->start();
    }
    is_playing_ = !is_playing_;
}

void MainWindow::onResetButtonPressed()
{
    timer_->stop();
    play_button_->setText("Play");
    is_playing_ = false;
    addDemoPoints();
    racer_line_->setRacerToStart();
    update();
}

void MainWindow::addDemoPoints()
{
    // std::vector<QPointF> new_demo_points = {};
    // new_demo_points.reserve(25);
    racer_line_->resetData();

    QPointF random_point = {0.0, 0.0};
    for(int i = 0; i < 25; i++){
        random_point.setX((double)(std::rand() % 800)/10.0);
        random_point.setY((double)(std::rand() % 200)/10.0);
        racer_line_->addDataPoint(random_point);
        //new_demo_points.push_back(random_point);
    }

    racer_line_->fitGraph(1,1);
    //racer_line_->resetData(&new_demo_points);
}
