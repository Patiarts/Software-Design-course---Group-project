#include "app_controller.h"

#include <QtCore/QDate>
#include <QtCore/QDebug>

const QStringList cities = {"helsinki", "espoo", "vantaa", "tampere", "turku", "oulu"};

AppController::AppController(QObject* parent)
    : QObject(parent)
    , m_weather_component(new WeatherComponent(this))
    , m_traffic_component(new TrafficComponent(this))
    , m_main_window(nullptr)
    , m_reset_timer(new QTimer(this))
{
    // Connect model component signals to controller slots
    connect(m_weather_component, &WeatherComponent::weatherDataReady,
            this, &AppController::onWeatherDataReady);
    connect(m_weather_component, &WeatherComponent::weatherError,
            this, &AppController::onWeatherError);

    connect(m_traffic_component, &TrafficComponent::trafficDataReady,
            this, &AppController::onTrafficDataReady);
    connect(m_traffic_component, &TrafficComponent::trafficError,
            this, &AppController::onTrafficError);

    // Setup delayed reset timer (500ms delay)
    m_reset_timer->setSingleShot(true);
    m_reset_timer->setInterval(500);
    connect(m_reset_timer, &QTimer::timeout, this, &AppController::onDelayedReset);
}


void AppController::setMainWindow(MainWindow* main_window)
{
    if (m_main_window == main_window)
    {
        return;
    }

    m_main_window = main_window;

    if (!m_main_window)
    {
        return;
    }

    // Connect view signals to controller slots
    connect(m_main_window, &MainWindow::dateSelectionChanged,
            this, &AppController::onDateSelectionChanged);
    connect(m_main_window, &MainWindow::citySelectionChanged,
            this, &AppController::onCitySelectionChanged);
    connect(m_main_window, &MainWindow::racerAdded,
            this, &AppController::onRacerAdded);
    connect(m_main_window, &MainWindow::racerRemoved,
            this, &AppController::onRacerRemoved);
}

void AppController::onDateSelectionChanged(QDate date)
{
    if (!m_main_window) return;
    fetchDataForAllRacers(date);
}

void AppController::onCitySelectionChanged(RacerWidget* source)
{
    if (!source || !m_main_window) return;

    const QDate date = m_main_window->chosenDate();
    fetchDataForRacer(source, date);
}

void AppController::onRacerAdded(RacerWidget* racer)
{
    if (!racer || !m_main_window)
    {
        return;
    }

    // Just so that the racer graph show in the window
    racer->newDemoPoints();
    racer->addCityOptions(cities);
    fetchDataForAllRacers(QDate::currentDate());
}

void AppController::onRacerRemoved(RacerWidget* racer)
{
    if (!racer || !m_main_window)
    {
        return;
    }
    m_racer_city_map.erase(racer);
}

void AppController::onWeatherDataReady(const WeatherData& data)
{
    bool found_any = false;
    std::vector<double> temperatures = data.temperatures;

    for (const auto& pair : m_racer_city_map)
    {
        if (pair.second == data.city_name)
        {
            RacerWidget* target_racer = pair.first;
            if (target_racer && target_racer->setTemperatureData(temperatures))
            {
                found_any = true;
            }
        }
    }

    if (!found_any)
    {
        qWarning() << "No racer widget found for city:" << data.city_name;
    }
    else if (m_main_window)
    {
        m_reset_timer->start();
    }
}

void AppController::onWeatherError(const QString& error)
{
    qWarning() << "Weather error:" << error;
}

void AppController::onTrafficDataReady(const TrafficData& data)
{
    bool found_any = false;

    for (const auto& pair : m_racer_city_map)
    {
        if (pair.second == data.city_name)
        {
            RacerWidget* target_racer = pair.first;
            if (target_racer)
            {
                target_racer->setRacerSpeed(data.average_speed);
                found_any = true;
            }
        }
    }

    if (!found_any)
    {
        qWarning() << "No racer widget found for city:" << data.city_name;
    }
    else if (m_main_window)
    {
        m_reset_timer->start();
    }
}

void AppController::onTrafficError(const QString& error)
{
    qWarning() << "Traffic error:" << error;
}

void AppController::fetchDataForRacer(RacerWidget* racer, const QDate& date)
{
    if (!racer)
    {
        return;
    }

    const QString city = racer->chosenCity();
    if (city.isEmpty())
    {
        return;
    }

    m_racer_city_map[racer] = city;
    m_weather_component->getTemperatureData(city, date);
    m_traffic_component->getAverageSpeed(city);
}

void AppController::fetchDataForAllRacers(const QDate& date)
{
    if (!m_main_window)
    {
        return;
    }

    const std::vector<RacerWidget*>& racers = m_main_window->racerWidgets();
    for (RacerWidget* racer : racers)
    {
        fetchDataForRacer(racer, date);
    }
}

void AppController::onDelayedReset()
{
    resetRacers();
}

void AppController::resetRacers()
{
    if (m_main_window)
    {
        m_main_window->resetRacersAndFitGraphs();
    }
}

