// this is a Singleton class
/*
 * Этот класс содержит метод для создания HTTP-запроса
 * (request(HttpMethod method, const QString &endpoint, const QJsonObject = {})). Внутри данного метода
 * вызывается метод handleReply. Если пришел ответ от сервера, то генерируется сигнал, содержащий
 */
#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <QObject>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrl>
#include <QDebug>

class NetworkManager : public QObject {

Q_OBJECT

public:

    enum class HttpMethod {
        GET,
        POST,
        PUT,
        DELETE
    };

    /* this method returns instance of NetworkManager. It is static so there will be
       single instance of this class for the whole app
       this method retuns a reference to NetworkManager and not its copy
    */
    static NetworkManager &instance();

    QNetworkAccessManager *network();

    /*method that sends requests to server*/
    void request(NetworkManager::HttpMethod method, const QString &endpoint, const QJsonObject &jsonBody = {});

    /*method that handles replies from the server*/
    void handleReply(QNetworkReply *reply, const QString &endpoint);

private:

    explicit NetworkManager(QObject *parent = nullptr);
    QNetworkAccessManager manager;


signals:
    void requestFinished(QString endpoint, QByteArray response);
    void requestFailed(QString endpoint, QString error);

};

#endif // NETWORK_MANAGER_H
