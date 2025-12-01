#include "traffic.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QStringLiteral>

#include <unordered_map>

using StationId = QString;
using StationMap = std::unordered_map<QString, StationId>;

static const QString s_unit = "km/h";

static const StationMap s_city_station_map{
    {"helsinki", "23172"},
    {"espoo", "20002"},
    {"vantaa", "23013"},
    {"tampere", "23471"},
    {"turku", "23258"},
    {"oulu", "24244"},
};

TrafficComponent::TrafficComponent(QObject* parent)
    : HttpClient(parent)
{
    connect(this, &HttpClient::json_ready,
            this, &TrafficComponent::handleJson);
    connect(this, &HttpClient::error_occured,
            this, &TrafficComponent::handleNetworkError);
}

void TrafficComponent::getAverageSpeed(const QString& city)
{
    QString station_id;
    if (!resolveStationId(city, station_id))
    {
        emit trafficError("City " + city + " not supported for traffic data");
        return;
    }

    m_pending_city = city;
    m_pending_station_id = station_id;

    const QString url = buildRequestUrl(station_id);
    fetch(url);
}

bool TrafficComponent::resolveStationId(const QString& city,
                                        QString& station_id) const
{
    const auto it = s_city_station_map.find(city);
    if (it == s_city_station_map.end())
    {
        return false;
    }

    station_id = it->second;
    return true;
}

QString TrafficComponent::buildRequestUrl(const QString& station_id) const
{
    return QStringLiteral("https://tie.digitraffic.fi/api/tms/v1/stations/%1/data")
        .arg(station_id);
}

void TrafficComponent::handleJson(QJsonDocument& doc)
{
    if (!doc.isObject())
    {
        emit trafficError("Unexpected traffic payload format.");
        return;
    }

    const QJsonObject station = doc.object();
    const QJsonArray sensors =
        station.value(QStringLiteral("sensorValues")).toArray();

    double speed_sum = 0.0;
    int speed_count = 0;
    std::vector<double> speeds;

    for (const QJsonValue& sensor_value : sensors)
    {
        const QJsonObject sensor = sensor_value.toObject();
        const QString unit =
            sensor.value(QStringLiteral("unit")).toString();
        if (unit != s_unit)
        {
            continue;
        }

        if (!sensor.contains(QStringLiteral("value")))
        {
            continue;
        }

        double speed = sensor.value(QStringLiteral("value")).toDouble();
        speed_sum += speed;
        speeds.push_back(speed);

        ++speed_count;
    }

    if (speed_count == 0)
    {
        emit trafficError(
            "Traffic dataset contains no speed measurements currently.");
        return;
    }

    TrafficData data;
    data.city_name = m_pending_city;
    data.speeds = speeds;
    data.average_speed = speed_sum / static_cast<double>(speed_count);

    emit trafficDataReady(data);
}

void TrafficComponent::handleNetworkError(const QString& error)
{
    emit trafficError(error);
}
