// This is the header file for the implementation of HTTP Component
// This component is the base class for all the model components
// It provides interface to make a GET request given a url
// Author: Zorhan Salami, zorhan.salami@tuni.fi
// Author:

#ifndef HTTP_CLIENT_HH
#define HTTP_CLIENT_HH

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtNetwork/QtNetwork>
#include <QtCore/QJsonDocument>

class HttpClient : public QObject
{
    Q_OBJECT
public:
    explicit HttpClient(QObject* parent = nullptr);
    ~HttpClient();

    /*
     * Given a url makes a GET req
     * Emits QNetworkAccessManager::finished when the request is over
     */
    void fetch(const QString& url);

signals:
    void json_ready(QJsonDocument& doc);
    void error_occured(const QString& error);

private slots:
    /*
     * Callback to handle the result of GET request form fetch()
     * Emits json_ready on sucessful request
     * Emits error_occured on failure
     */
    void on_reply_finished(QNetworkReply* reply);

    virtual void handleJson(QJsonDocument& doc);
    virtual void handleNetworkError(const QString& error);

private:
    QNetworkAccessManager* manager;
};

#endif // HTTP_CLIENT_HH
