// This is the header file for the implementation of Traffic Componet
// This component inherits from the HttpClient class
// It provides interface to get realtime traffic speed data for a city
// Author: Zorhan Salami, zorhan.salami@tuni.fi
// Author: 

#ifndef TRAFFIC_HH
#define TRAFFIC_HH

#include "http-client.h"

#include <QtCore/QDate>
#include <QtCore/QJsonDocument>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <vector>

// Realtime traffic speed data for a particular city
struct TrafficData
{
    QString city_name;
    std::vector<double> speeds;
    double average_speed = 0.0;
};

class TrafficComponent : public HttpClient
{
    Q_OBJECT
public:
    explicit TrafficComponent(QObject* parent = nullptr);

    /*
     * Fetches data from https://tie.digitraffic.fi/api/tms/v1/stations
     * Emits trafficDataReady on sucessfull fetch
     * Emits trafficError on unsucessfull attempt
     */
    void getAverageSpeed(const QString& city);

signals:
    void trafficDataReady(const TrafficData& data);
    void trafficError(const QString& error);

private slots:
    /*
     * Callback to process the JSON data obtained from sucessfull request
     * Emits trafficDataReady
     */
    void handleJson(QJsonDocument& doc) override;

    /*
     * Callback to handle request failure
     * Emits trafficError on unsucessfull attempt
     */
    void handleNetworkError(const QString& error) override;

private:
    /*
     * Given a city, updates the station_id if available
     * Returns a bool to represent result
     */
    bool resolveStationId(const QString& city, QString& station_id) const;

    /*
     * Builds a url for given station_id
     * Returns the final url which can be used for sending a request
     */
    QString buildRequestUrl(const QString& station_id) const;

    QString m_pending_city;
    QString m_pending_station_id;
};

#endif // TRAFFIC_HH

