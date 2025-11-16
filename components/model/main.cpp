// This file is an example for the model components usage

#include "traffic.h"
#include "weather.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QDate>
#include <QtCore/QTextStream>
#include <QtCore/qlogging.h>

bool traffic_done = false;
bool weather_done = false;

void checkAndQuit()
{
    if (traffic_done && weather_done)
    {
        QCoreApplication::quit();
    }
}

void printWeatherData(const WeatherData& data)
{
    weather_done = true;

    QTextStream out(stdout);
    out << "Weather data for " << data.city_name
        << " on " << data.date.toString(Qt::ISODate) << '\n';

    const int count = qMin(data.timestamps.size(),
                           data.temperatures.size());
    for (int i = 0; i < count; ++i)
    {
        out << "  " << data.timestamps.at(i).toString(Qt::ISODate)
            << " -> " << data.temperatures.at(i) << " °C\n";
    }

    checkAndQuit();
}

void printWeatherError(const QString& error)
{
    weather_done = true;

    qWarning() << "Failed to fetch weather data:" << error;
    checkAndQuit();
}

void printTrafficData(const TrafficData& data)
{
    traffic_done = true;

    QTextStream out(stdout);
    out << "Traffic data for " << data.city_name
        << " -> average speed: " << data.average_speed << " km/h\n";

    out << "Speeds:\n";
    for (int i = 0; i < data.speeds.size(); ++i)
    {
        out << data.speeds.at(i) << " km/h\n";
    }
    checkAndQuit();
}

void printTrafficError(const QString& error)
{
    traffic_done = true;

    qWarning() << "Failed to fetch traffic data:" << error;
    checkAndQuit();
}

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);

    WeatherComponent weather(&app);
    TrafficComponent traffic(&app);

    QObject::connect(&weather,
                     &WeatherComponent::weatherDataReady,
                     &app,
                     &printWeatherData
                     );

    QObject::connect(&weather,
                     &WeatherComponent::weatherError,
                     &app,
                     &printWeatherError);

    QObject::connect(&traffic,
                     &TrafficComponent::trafficDataReady,
                     &app,
                     &printTrafficData);

    QObject::connect(&traffic,
                     &TrafficComponent::trafficError,
                     &app,
                     &printTrafficError);

    const QString city = QStringLiteral("helsinki");
    const QDate today = QDate::currentDate();
    const QDate yesterday = today.addDays(-2);

    weather.getTemperatureData(city, today);
    traffic.getAverageSpeed(city);

    return app.exec();
}
