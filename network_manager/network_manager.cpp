#include "network_manager.h"

/**
 * @brief NetworkManager::NetworkManager
 * @param parent
 */
NetworkManager::NetworkManager(QObject *parent) : QObject{parent} { }

/**
 * @brief NetworkManager::instance
 * @return
 */
NetworkManager &NetworkManager::instance() {

    static NetworkManager networkManager;
    return networkManager;

}

/**
 * @brief NetworkManager::network
 * @return
 */
QNetworkAccessManager *NetworkManager::network() {

    return &manager;

}

/**
 * @brief NetworkManager::request: defines URL, configures HTTP request, sets datatype as JSON and
 *        converts JSON data to array of bytes
 * @param method
 * @param endpoint
 * @param jsonBody
 */
void NetworkManager::request(NetworkManager::HttpMethod method,
                                    const QString &endpoint,
                                    const QJsonObject &jsonBody) {

    // creating url to which request will be sent (endpoint = "/login" | "/user" etc)
    QUrl url("http://localhost:8080" + endpoint);

    // creating request object
    QNetworkRequest request(url);

    // QNetworkRequest::ContentTypeHeader sets type of header as content
    // "application/json" sets body of request as json data
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // declaring pointer to reply
    QNetworkReply *reply = nullptr;

    // decalirng json object to work with
    QJsonDocument doc(jsonBody);

    // converting json to array of bytes. This sequence of bytes will be sent
    QByteArray data = doc.toJson();

    // defining what do we want to send to the server
    switch(method) {

    case HttpMethod::GET:
        this -> manager.get(request);

    case HttpMethod::POST:
        this -> manager.post(request, data);

    case HttpMethod::PUT:
        this -> manager.put(request, data);

    case HttpMethod::DELETE:
        this -> manager.deleteResource(request);
    }

    qDebug() << "Request method called: " << endpoint;


    if (reply == nullptr) {

        qDebug() << "Reply is nullptr";
        return;

    }

    handleReply(reply, endpoint);

}

/**
 * @brief NetworkManager::handleReply
 * @param reply
 * @param endpoint
 */
void NetworkManager::handleReply(QNetworkReply *reply, const QString &endpoint) {
    connect(reply, &QNetworkReply::finished, this, [this, reply, endpoint](){

        // reply was got successfully:
        if (reply -> error() == QNetworkReply::NoError) {

            QByteArray response = reply ->readAll();

            // generating a signal
            emit requestFinished(endpoint, response);
        }

        // failed getting a reply
        else {

            // generating a signal
            emit requestFailed(endpoint, reply -> errorString());

        }


    });

}
