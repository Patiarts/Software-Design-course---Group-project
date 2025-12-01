#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QSlider>
#include <QTimer>
#include <QVBoxLayout>
#include <vector>
#include "datechoicewidget.h"
#include "racerwidget.h"

// Animation-controlling time step constants.
// These are essential to making the RacerGraph animate
// at relatively similar speeds across different refresh rates.
// Inspired by game development experience, but not quite the same thing.
const int UPDATE_RATE_MS = 16;
const double UPDATE_RATE_SEC = (double)UPDATE_RATE_MS / 1000.0;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QDate chosenDate() const;
    bool raceIsOver() const;
    const std::vector<RacerWidget*>& racerWidgets() const;

    /*
     * Added by Zorhan
     * Resets all racers to start position, fits graphs to synchronize ranges,
     * and updates the display. This is called by the controller when new data arrives.
     */
    void resetRacersAndFitGraphs();

signals:
    void dateSelectionChanged(QDate date);
    void citySelectionChanged(RacerWidget* source);
    // Added by Zorhan
    // Signals for when a racer is added or removed from the window.
    void racerAdded(RacerWidget* racer);
    void racerRemoved(RacerWidget* racer);

private slots:
    void onTimerTimeout();
    void onAddRacerPressed();
    void onPlayButtonPressed();
    void onResetButtonPressed();
    void onCloseRacerPressed(RacerWidget* source);
    void onRacerReachedEnd();

    void onDateChanged();
    void onCityChanged(RacerWidget* source);

private:
    void reset();
    void updateRacerPositions();
    void fitRacerGraphs();

    QWidget* central_ = nullptr;
    std::vector<RacerWidget*> racer_widgets_ = {};
    QVBoxLayout* racers_vbox_ = nullptr;
    QPushButton* add_racer_button_ = nullptr;

    QPushButton* play_button_ = nullptr;
    bool is_playing_ = false;

    QSlider* speed_slider_ = nullptr;
    const int MIN_SLIDER_VAL = 1;
    const int MAX_SLIDER_VAL = 50;

    DateChoiceWidget* date_chooser_ = nullptr;

    QTimer* timer_ = nullptr;

    // static void testGetRacerWidgets(MainWindow* mw){
    //     const std::vector<RacerWidget*> rws = mw->racerWidgets();
    //     for(RacerWidget* rw : rws){
    //         rw->graph()->setLineColor(0x00FF88);
    //     }
    // }
};

#endif // MAINWINDOW_H
