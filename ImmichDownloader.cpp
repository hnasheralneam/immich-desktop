#include "ImmichDownloader.h"
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QUrl>

QString savedAlbumId = "935c2720-f319-430f-9615-97450ecc9efc";

void ImmichDownloader::fetchAlbum(const QString& server, const QString& key, const QString& album) {
    m_serverUrl = server;
    if (m_serverUrl.endsWith('/')) m_serverUrl.chop(1); // Clean up URL
    m_apiKey = key;

    m_downloadedImages.clear();
    emit imagesUpdated();
    emit statusMessage("1/3: Fetching album list...");

    QNetworkRequest req(QUrl(m_serverUrl + "/api/albums"));
    req.setRawHeader("x-api-key", m_apiKey.toUtf8());
    req.setRawHeader("Accept", "application/json");

    auto reply = m_netManager.get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply, album]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            emit statusMessage("Error: " + reply->errorString());
            return;
        }

        QJsonArray albums = QJsonDocument::fromJson(reply->readAll()).array();
        QString targetId;

        // Find the album ID that matches the user's input
        for (const QJsonValue& val : albums) {
            QJsonObject obj = val.toObject();
            if (obj["albumName"].toString() == album) {
                targetId = obj["id"].toString();
                break;
            }
        }

        if (targetId.isEmpty()) {
            emit statusMessage("Error: Album not found.");
        } else {
            fetchAssetsForAlbum(targetId);
        }
    });
}

void ImmichDownloader::fetchAssetsForAlbum(const QString& albumId) {
    emit statusMessage("2/3: Album found. Fetching asset list...");
    savedAlbumId = albumId;

    QNetworkRequest req(QUrl(m_serverUrl + "/api/albums/" + albumId));
    req.setRawHeader("x-api-key", m_apiKey.toUtf8());
    req.setRawHeader("Content-Type", "application/json");
    req.setRawHeader("Accept", "application/json");
    req.setRawHeader("WithoutAssets", "true");

    QJsonObject payload;
    payload["albumId"] = albumId;

    auto reply = m_netManager.get(req, QJsonDocument(payload).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            emit statusMessage("Error fetching assets: " + reply->errorString());
            return;
        }

        // 3. Parse the response as an Object, then extract the "assets" Array
        QJsonObject albumInfo = QJsonDocument::fromJson(reply->readAll()).object();
        QJsonArray assets = albumInfo["assets"].toArray();

        if (assets.isEmpty()) {
            emit statusMessage("Album is empty or no assets found.");
            return;
        }

        emit statusMessage(QString("3/3: Downloading %1 images...").arg(assets.size()));

        for (const QJsonValue& val : assets) {
            downloadAsset(val.toObject()["id"].toString());
        }
    });
}

void ImmichDownloader::downloadAsset(const QString& assetId) {
    QNetworkRequest req(QUrl(m_serverUrl + "/api/assets/" + assetId + "/original"));
    req.setRawHeader("x-api-key", m_apiKey.toUtf8());

    auto reply = m_netManager.get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply, assetId]() {
        reply->deleteLater();
        if (reply->error() == QNetworkReply::NoError) {
            // Save to standard OS Pictures folder
            QString saveDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/albums/" + savedAlbumId;
            QDir().mkpath(saveDir);

            QString filePath = saveDir + "/" + assetId + ".jpg";
            QFile file(filePath);

            if (file.open(QIODevice::WriteOnly)) {
                file.write(reply->readAll());
                file.close();

                // Format the path so QML can read it easily (file:///C:/...)
                m_downloadedImages.append(QUrl::fromLocalFile(filePath).toString());
                emit imagesUpdated(); // Tell the UI to refresh
            }
        }
    });
}


void ImmichDownloader::loadAssets() {
    qDebug() << QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/albums/";

    QString saveDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/albums/" + savedAlbumId;
    QDir dir(saveDir);

    qDebug() << saveDir + " is the path";
    qDebug() << dir.absolutePath();

    // If the folder doesn't exist yet, there's nothing to load
    if (!dir.exists()) {
        emit statusMessage("Ready. No existing images found.");
        return;
    }

    // Filter the directory to only look for image files
    QStringList filters;
    filters << "*.jpg" << "*.jpeg" << "*.png" << "*.webp" << "*.heic";
    dir.setNameFilters(filters);

    // Ensure we only grab files, ignoring sub-directories or symlinks
    dir.setFilter(QDir::Files | QDir::NoSymLinks);

    // Get the list of file information objects
    QFileInfoList files = dir.entryInfoList();

    m_downloadedImages.clear();

    for (const QFileInfo& fileInfo : files) {
        // Convert the absolute file path into a file:/// URL for QML
        m_downloadedImages.append(QUrl::fromLocalFile(fileInfo.absoluteFilePath()).toString());
    }

    emit imagesUpdated(); // Refresh the UI
    emit statusMessage(QString("Loaded %1 existing images from disk.").arg(files.size()));
}
