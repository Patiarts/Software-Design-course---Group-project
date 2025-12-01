// This is the header file for the implementation of Weather Componet
// This component inherits from the HttpClient class
// It provides interface to get temperature data for a city in a day
// Author: Zorhan Salami, zorhan.salami@tuni.fi
// Author:

#ifndef WEATHER_HH
#define WEATHER_HH

#include "http-client.h"

#include <QtCore/QDate>
#include <QtCore/QDateTime>
#include <QtCore/QJsonDocument>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <vector>

// Temperature data for a particular city for a pariticular date
struct WeatherData
{
    QString city_name;
    QDate date;
    std::vector<QDateTime> timestamps;
    std::vector<double> temperatures;
};

class WeatherComponent : public HttpClient
{
    Q_OBJECT
public:
    explicit WeatherComponent(QObject* parent = nullptr);

    /*
     * Fetches data from https://open-meteo.com/en/docs
     * Emits weatherDataReady on sucessfull fetch
     * Emits weatherError on unsucessfull attempt
     */
    void getTemperatureData(const QString& city, const QDate& date);

signals:
    void weatherDataReady(const WeatherData& data);
    void weatherError(const QString& error);

private slots:
    /*
     * Callback to process the JSON data obtained from sucessfull request
     * Emits weatherDataReady
     */
    void handleJson(QJsonDocument& doc) override;

    /*
     * Callback to handle request failure
     * Emits weatherError on unsucessfull attempt
     */
    void handleNetworkError(const QString& error) override;

private:
    /*
     * Given a city, updates the latitude and longitude if city is available
     * Returns a bool to represent result
     */
    bool resolveCoordinates(const QString& city,
                            double& latitude,
                            double& longitude) const;

    /*
     * Builds a url for given latitude, longitude and date
     * Returns the final url which can be used for sending a request
     */
    QString buildRequestUrl(double latitude,
                            double longitude,
                            const QDate& date) const;

    QString m_pending_city;
    QDate m_pending_date;
};

#endif // WEATHER_HH
