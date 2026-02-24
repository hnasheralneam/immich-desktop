#ifndef IMMICHDOWNLOADER_H
#define IMMICHDOWNLOADER_H

#include <QObject>
#include <QStringList>
#include <QNetworkAccessManager>
#include <qqml.h>

class ImmichDownloader : public QObject {
    Q_OBJECT
    QML_ELEMENT
    // Expose the list of local file paths to QML
    Q_PROPERTY(QStringList downloadedImages READ downloadedImages NOTIFY imagesUpdated)

public:
    explicit ImmichDownloader(QObject* parent = nullptr) : QObject(parent) {}

    // Called when you press the button in QML
    Q_INVOKABLE void setServerInfo(const QString& serverUrl, const QString& apiKey);
    Q_INVOKABLE void fetchAlbum(const QString& albumName);

    QStringList downloadedImages() const { return m_downloadedImages; }

    Q_INVOKABLE void loadAssets();

signals:
    void imagesUpdated();
    void statusMessage(QString message); // To show progress in the UI

private:
    void fetchAssetsForAlbum(const QString& albumId);
    void downloadAsset(const QString& assetId);

    QNetworkAccessManager m_netManager;
    QString m_serverUrl;
    QString m_apiKey;
    QStringList m_downloadedImages;
};

#endif
