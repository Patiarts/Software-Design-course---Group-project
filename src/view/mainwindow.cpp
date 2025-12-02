#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDate>
#include <QStringList>
#include <ctime>
#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(800, 500);

    central_ = new QWidget(this);
    setCentralWidget(central_);
    QVBoxLayout* vbox = new QVBoxLayout(central_);
    QHBoxLayout* hbox = new QHBoxLayout(central_);
    vbox->addLayout(hbox);

    play_button_ = new QPushButton(central_);
    hbox->addWidget(play_button_);
    play_button_->setText("Play");
    connect(play_button_, &QPushButton::pressed, this, &MainWindow::onPlayButtonPressed);

    QPushButton* reset_button = new QPushButton(central_);
    hbox->addWidget(reset_button);
    reset_button->setText("Reset");
    connect(reset_button, &QPushButton::pressed, this, &MainWindow::onResetButtonPressed);

    speed_slider_ = new QSlider(Qt::Orientation::Horizontal, central_);
    hbox->addWidget(speed_slider_, 1);
    speed_slider_->setRange(MIN_SLIDER_VAL, MAX_SLIDER_VAL);
    speed_slider_->setValue(10);

    date_chooser_ = new DateChoiceWidget(central_);
    hbox->addWidget(date_chooser_);
    connect(date_chooser_, &DateChoiceWidget::dateChanged, this, &MainWindow::onDateChanged);

    racers_vbox_ = new QVBoxLayout(central_);
    vbox->addLayout(racers_vbox_);

    add_racer_button_ = new QPushButton;
    add_racer_button_->setText("Add city");
    connect(add_racer_button_, &QPushButton::pressed, this, &MainWindow::onAddRacerPressed);
    vbox->addWidget(add_racer_button_);
    vbox->addStretch(1);

    timer_ = new QTimer(this);
    timer_->setInterval(UPDATE_RATE_MS);
    timer_->setSingleShot(false);
    connect(timer_, &QTimer::timeout, this, &MainWindow::onTimerTimeout);
    timer_->stop();

    std::srand(0);
}

MainWindow::~MainWindow() {}

bool MainWindow::raceIsOver() const
{
    bool all_at_end = true;
    for(RacerWidget* rw : racer_widgets_){
        if(rw->graph()->racerProgress() < 1.0){
            all_at_end = false;
            break;
        }
    }
    return all_at_end;
}

QDate MainWindow::chosenDate() const
{
    if (date_chooser_)
    {
        return date_chooser_->chosenDate();
    }
    return QDate::currentDate();
}

const std::vector<RacerWidget *> &MainWindow::racerWidgets() const
{
    return racer_widgets_;
}

void MainWindow::onTimerTimeout()
{
    double speed_mult = (double) speed_slider_->value() / 10.0;
    for(RacerWidget* rw : racer_widgets_){
        rw->doTimeStep(UPDATE_RATE_SEC, speed_mult);
    }
    updateRacerPositions();
    update();
}

void MainWindow::onAddRacerPressed()
{
    RacerWidget* new_racer = new RacerWidget(central_);
    
    racer_widgets_.push_back(new_racer);
    racers_vbox_->addWidget(new_racer);
    connect(new_racer, &RacerWidget::closeButtonPressed, this, &MainWindow::onCloseRacerPressed);
    connect(new_racer, &RacerWidget::cityChoiceChanged, this, &MainWindow::onCityChanged);
    connect(new_racer, &RacerWidget::racerAtEnd, this, &MainWindow::onRacerReachedEnd);
    // Added by Zorhan
    // Emit signal that a racer has been added to the window.
    emit racerAdded(new_racer);
    reset();
}

void MainWindow::onPlayButtonPressed()
{
    if(is_playing_ || racer_widgets_.empty() || raceIsOver()){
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
    reset();
}

void MainWindow::onCloseRacerPressed(RacerWidget *source)
{
    std::vector<RacerWidget*>::iterator to_go = std::find(racer_widgets_.begin(), racer_widgets_.end(), source);
    if(to_go == racer_widgets_.end()) return;
    racer_widgets_.erase(to_go);
    racers_vbox_->removeWidget(source);
    source->hide();
    source->deleteLater();
    // Added by Zorhan
    // Emit signal that a racer has been removed from the window.
    emit racerRemoved(source);
    reset();
}

void MainWindow::onRacerReachedEnd()
{

    if(raceIsOver()){
        is_playing_ = true;
        onPlayButtonPressed();
    }
}

void MainWindow::onDateChanged()
{
    reset();
    emit dateSelectionChanged(date_chooser_->chosenDate());
    // testGetRacerWidgets(this);
}

void MainWindow::onCityChanged(RacerWidget *source)
{
    reset();
    emit citySelectionChanged(source);
}

void MainWindow::reset()
{
    timer_->stop();
    play_button_->setText("Play");
    is_playing_ = false;
    for(RacerWidget* rw : racer_widgets_){
        rw->restart();
    }
    fitRacerGraphs();
    update();
}

void MainWindow::updateRacerPositions()
{
    // Racer positions are determined based on their x-coordinate only.
    // There is the option to track this based on completion progress (by calling racerProgress()),
    // but this results in unchanging positions in the race, as every racer progresses
    // at a constant rate.
    auto progressCmp = [](RacerWidget* a, RacerWidget* b)->bool
                         { return a->graph()->racerPosX() > b->graph()->racerPosX(); };
    std::sort(racer_widgets_.begin(), racer_widgets_.end(), progressCmp);

    for(size_t i = 0; i < racer_widgets_.size(); i++){
        racer_widgets_[i]->setPos(i+1);
    }
}

void MainWindow::fitRacerGraphs()
{
    if(racer_widgets_.empty()) return;

    QRectF max_range = racer_widgets_[0]->graph()->graphBounds();

    for(RacerWidget* rw : racer_widgets_)
    {
        QRectF rw_range = rw->graph()->graphBounds();
        if(rw_range.x() < max_range.x()) max_range.moveLeft(rw_range.x());
        if(rw_range.y() < max_range.y()) max_range.moveTop(rw_range.y());
        if(rw_range.width() > max_range.width()) max_range.setWidth(rw_range.width());
        if(rw_range.height() > max_range.height()) max_range.setHeight(rw_range.height());
    }

    // Add a slight margin to top and bottom. (last minute change)
    max_range.moveTop(max_range.y() - 0.5);
    max_range.setHeight(max_range.height() +1);

    for(RacerWidget* rw : racer_widgets_)
    {
        rw->graph()->setRange(max_range);
    }
}

// Added by Zorhan
// Function to udpate display after new data is fetched.
void MainWindow::resetRacersAndFitGraphs()
{
    if(racer_widgets_.empty()) return;

    // Restart all racers
    for(RacerWidget* rw : racer_widgets_)
    {
        rw->restart();
    }

    // Fit graphs to synchronize ranges
    fitRacerGraphs();

    // Update the display
    update();
}
