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

    racer_widget_ = new RacerWidget(central);
    vbox->addWidget(racer_widget_, 1);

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
    racer_widget_->doTimeStep(UPDATE_RATE_SEC, speed_mult);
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
    racer_widget_->restart();
    update();
}
