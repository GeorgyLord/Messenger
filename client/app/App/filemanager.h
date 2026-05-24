#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QObject>
#include <QString>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QVariantList>
#include <QDir>

// #include "networkmanager.h"

class NetworkManager;


class FileManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList files READ files NOTIFY filesChanged)

public:
    static FileManager* instance(QObject *parent = nullptr);
    //explicit FileManager(QObject *parent = nullptr);

    void setNetworkManager(NetworkManager* nm);

    QString workDir() const {
        return m_workDir;
    }
    QVariantList localFiles() const {
        return m_localFiles;
    }
    QVariantList files() const {
        return m_files;
    }

    Q_INVOKABLE void setWorkDir(const QString &path);
    Q_INVOKABLE void indexFolder();
    Q_INVOKABLE void startTrackFile(int fileID, const QString &filename, qint64 size, bool status=true);
    Q_INVOKABLE void removeFile(int index);

    void updateDownloadProgress();
    void loadFilesFromDatabase();
    void updateFileInList(const QString &fileName, const QVariantMap &data);

signals:
    void workDirChanged();
    void localFilesChanged();
    void filesChanged();

private:
    explicit FileManager(QObject *parent = nullptr);

    quint32 calculateCRC32(const QString &path);

    NetworkManager* m_networkManager = nullptr;
    QString m_workDir;
    QVariantList m_localFiles;
    QHash<int, QFile*> m_openFiles;

    QVariantList m_files;
    QString formatSize(qint64 bytes);

    static FileManager* m_instance;
    qint64 parseSizeStringToBytes(const QString &sizeStr);

};

#endif // FILEMANAGER_H
