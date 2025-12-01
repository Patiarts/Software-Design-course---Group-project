// App Controller - connects model and view components
// Handles data flow between WeatherComponent, TrafficComponent and MainWindow, RacerWidget
// Author: Zorhan Salami, zorhan.salami@tuni.fi
// Author:

#ifndef APP_CONTROLLER_HH
#define APP_CONTROLLER_HH

#include "weather.h"
#include "traffic.h"
#include "mainwindow.h"
#include "racerwidget.h"

#include <QtCore/QDate>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <unordered_map>

class AppController : public QObject
{
    Q_OBJECT
public:
    explicit AppController(QObject* parent = nullptr);
    ~AppController() = default;

    void setMainWindow(MainWindow* main_window);

private slots:
    /*
     * Callback function for when date is changed
     * Calls fetchDataForAllRacers to fetch data for all racers
     */
    void onDateSelectionChanged(QDate date);

    /*
     * Callback functions for when city is changed
     * Calls fetchDataForRacer to fetch data for the racer
     */
    void onCitySelectionChanged(RacerWidget* source);

    /*
     * Callback function for when a racer is added
     * Registers the cities for the racer
     * Calls fetchDataForAllRacers to fetch data for all racers
     */
    void onRacerAdded(RacerWidget* racer);

    /*
     * Callback function for when a racer is removed
     * Cleanup the racer city map to avoid dangling pointers
     */
    void onRacerRemoved(RacerWidget* racer);


    /*
     * Callback function for when weather data is ready
     * Updates the racer widget with the weather data
     * Starts the reset timer to update the display of the racers after 500ms
     */
    void onWeatherDataReady(const WeatherData& data);

    /*
     * Callback function for when fetching weather data fails
     * Logs the error
     */
    void onWeatherError(const QString& error);

    /*
     * Callback function for when traffic data is ready
     * Updates the racer widget with the traffic data
     * Starts the reset timer to update the display of the racers after 500ms
     */
    void onTrafficDataReady(const TrafficData& data);

    /*
     * Callback function for when fetching traffic data fails
     * Logs the error
     */
    void onTrafficError(const QString& error);

    /*
     * Callback function for when the reset timer times out
     * Updates the display of the racers after timeout(500ms)
     */
    void onDelayedReset();

private:
    /*
     * Fetches data for a single racer
     * Registers the city for the racer
     * Fetches weather and traffic data for the racer
     */
    void fetchDataForRacer(RacerWidget* racer, const QDate& date);

    /*
     * Fetches data for all racers
     * Calls fetchDataForRacer for each racer
     */
    void fetchDataForAllRacers(const QDate& date);

    /*
     * Resets the racers to start position
     * Also updates the display of the racers
     */
    void resetRacers();

    WeatherComponent* m_weather_component;
    TrafficComponent* m_traffic_component;
    MainWindow* m_main_window;
    QTimer* m_reset_timer;

    // Map to track which racer widget corresponds to which city
    // Used to route data from model components to the correct view
    std::unordered_map<RacerWidget*, QString> m_racer_city_map;
};

#endif // APP_CONTROLLER_HH
