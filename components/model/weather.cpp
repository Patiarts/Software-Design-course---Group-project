#include "weather.h"

#include <utility>
#include <unordered_map>

#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QLatin1Char>
#include <QtCore/QStringLiteral>

using Coordinate = std::pair<double, double>;

static const std::unordered_map<QString, Coordinate> s_city_coordinates
{
    {"helsinki", {60.1695, 24.9354}},
    {"espoo", {60.2055, 24.6559}},
    {"vantaa", {60.2934, 25.0378}},
    {"tampere", {61.4978, 23.7610}},
    {"turku", {60.4518, 22.2666}},
    {"oulu", {65.0121, 25.4651}}
};

WeatherComponent::WeatherComponent(QObject* parent)
    : HttpClient(parent)
{
    connect(this, &HttpClient::json_ready,
            this, &WeatherComponent::handleJson);
    connect(this, &HttpClient::error_occured,
            this, &WeatherComponent::handleNetworkError);
}

void WeatherComponent::getTemperatureData(const QString& city,
                                          const QDate& date)
{
    double latitude = 0.0;
    double longitude = 0.0;
    if (!resolveCoordinates(city, latitude, longitude))
    {
        emit weatherError("City " + city + " not supported for weather data");

        return;
    }

    m_pending_city = city;
    m_pending_date = date;

    const QString url = buildRequestUrl(latitude, longitude, m_pending_date);
    fetch(url);
}

bool WeatherComponent::resolveCoordinates(const QString& city,
                                          double& latitude,
                                          double& longitude) const
{
    if (s_city_coordinates.find(city) == s_city_coordinates.end())
    {
        return false;
    }

    const Coordinate coord = s_city_coordinates.at(city);
    latitude = coord.first;
    longitude = coord.second;

    return true;
}

QString WeatherComponent::buildRequestUrl(double latitude,
                                          double longitude,
                                          const QDate& date) const
{
    const QString date_str = date.toString(Qt::ISODate);
    const QString template_url =
        QStringLiteral("https://api.open-meteo.com/v1/forecast"
                       "?latitude=%1"
                       "&longitude=%2"
                       "&hourly=temperature_2m"
                       "&start_date=%3"
                       "&end_date=%3");

    return template_url.arg(latitude, 0, 'f', 4)
        .arg(longitude, 0, 'f', 4)
        .arg(date_str);
}

void WeatherComponent::handleJson(QJsonDocument& doc)
{
    if (!doc.isObject())
    {
        emit weatherError("Unexpected weather payload format.");
        return;
    }

    const QJsonObject root = doc.object();
    const QJsonObject hourly = root.value(QStringLiteral("hourly")).toObject();
    const QJsonArray timestamps = hourly.value(QStringLiteral("time")).toArray();
    const QJsonArray temperatures =
        hourly.value(QStringLiteral("temperature_2m")).toArray();

    if (timestamps.isEmpty() || timestamps.size() != temperatures.size())
    {
        emit weatherError("Incomplete weather dataset received.");
        return;
    }

    WeatherData data;
    data.city_name = m_pending_city;
    data.date = m_pending_date;

    data.timestamps.reserve(timestamps.size());
    data.temperatures.reserve(temperatures.size());

    for (int i = 0; i < timestamps.size(); ++i)
    {
        const QString timestamp_str = timestamps.at(i).toString();
        const QDateTime timestamp =
            QDateTime::fromString(timestamp_str, Qt::ISODate);

        data.timestamps.push_back(timestamp);
        data.temperatures.push_back(temperatures.at(i).toDouble());
    }

    emit weatherDataReady(data);
}

void WeatherComponent::handleNetworkError(const QString& error)
{
    emit weatherError(error);
}
