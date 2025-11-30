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

    void doTimeStep(float delta, float speed_mult);
    void newDemoPoints();
    void addCityOption(const QString& new_option);
    void addCityOptions(const QStringList &options);
    QString chosenCity() const;
    void restart();

    bool setTemperatureData(const std::vector<double>& datapoints);
    void setRacerSpeed(double speed);

    RacerGraph* graph();
    int pos() const;
    void setPos(int new_pos);

public slots:

signals:
    void cityChoiceChanged(RacerWidget* source);
    void racerAtEnd(RacerWidget* source);
    void closeButtonPressed(RacerWidget* source);

private slots:
    inline void onCityBoxTextChanged(const QString&) { emit cityChoiceChanged(this); }
    inline void onRacerReachedEnd() { emit racerAtEnd(this); }
    inline void onCloseButtonPressed() { emit closeButtonPressed(this); }

private:
    void updatePosText();
    void addDemoPoints();

    // Subwidgets
    QComboBox* city_box_ = nullptr;
    QLabel* race_pos_label_ = nullptr;
    QLabel* speed_label_ = nullptr;
    RacerGraph* racer_graph_ = nullptr;

    int race_pos_ = 1;
};

#endif // RACERWIDGET_H
