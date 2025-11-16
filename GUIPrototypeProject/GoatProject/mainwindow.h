#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QSlider>
#include <QTimer>
#include "racergraph.h"

// Animation-controlling time step constants.
// These are essential to making the RacerGraph animate
// at relatively similar speeds across different refresh rates.
// Inspired by game development experience, but not quite the same thing.
const int UPDATE_RATE_MS_ = 10;
const double UPDATE_RATE_SEC = (double)UPDATE_RATE_MS_ / 1000.0;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void onTimerTimeout();
    void onPlayButtonPressed();
    void onResetButtonPressed();

private:
    void addDemoPoints();

    RacerGraph* racer_line_;

    QPushButton* play_button_;
    bool is_playing_ = false;

    QSlider* speed_slider_;
    const int MIN_SLIDER_VAL = 1;
    const int MAX_SLIDER_VAL = 50;

    QTimer* timer_;
};
#endif // MAINWINDOW_H
