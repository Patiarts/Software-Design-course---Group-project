#ifndef RACERWIDGET_H
#define RACERWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QComboBox>
#include <racergraph.h>

class RacerWidget : public QWidget
{
    Q_OBJECT
public:
    explicit RacerWidget(QWidget *parent = nullptr);

    void paintEvent(QPaintEvent* e);

public slots:
    void doTimeStep(float delta, float speed_mult);
    void restart();

private:
    void addDemoPoints();

    // Subwidgets
    QComboBox* city_box_ = nullptr;
    QLabel* race_pos_label_ = nullptr;
    QLabel* speed_label_ = nullptr;
    RacerGraph* racer_graph_ = nullptr;
};

#endif // RACERWIDGET_H
