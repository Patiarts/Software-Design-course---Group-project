#include "http-client.h"

#include <QtCore/QJsonDocument>
#include <QtCore/QString>

HttpClient::HttpClient(QObject* parent)
    : QObject(parent)
    , manager(new QNetworkAccessManager(this))
{
    connect(manager, &QNetworkAccessManager::finished,
            this, &HttpClient::on_reply_finished);
}

HttpClient::~HttpClient()
{
}

void HttpClient::fetch(const QString& url)
{
    QUrl q_url(url);
    QNetworkRequest req(q_url);
    req.setHeader(QNetworkRequest::ContentTypeHeader,
                  QStringLiteral("application/json"));
    req.setRawHeader("Accept", "application/json");
    manager->get(req);
}

void HttpClient::on_reply_finished(QNetworkReply* reply)
{
    if (reply->error() == QNetworkReply::NoError)
    {
        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);
        emit json_ready(doc);
    }
    else
    {
        emit error_occured(reply->errorString());
    }

    reply->deleteLater();
}

void HttpClient::handleJson(QJsonDocument& doc)
{
    Q_UNUSED(doc);
    // Derived classes should override
}

void HttpClient::handleNetworkError(const QString& error)
{
    Q_UNUSED(error);
    // Derived classes should override
}
