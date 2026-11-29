// Copyright 2026 BlueBird Team

#ifndef CLIENT_APP_APP_FILEMANAGER_H_
#define CLIENT_APP_APP_FILEMANAGER_H_

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QObject>
#include <QString>
#include <QVariantList>

class NetworkManager;

class FileManager : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantList files READ files NOTIFY filesChanged)

 public:
  static FileManager* instance(QObject* parent = nullptr);

  void setNetworkManager(NetworkManager* nm);

  QString workDir() const { return m_workDir; }
  QVariantList localFiles() const { return m_localFiles; }
  QVariantList files() const { return m_files; }

  Q_INVOKABLE void setWorkDir(const QString& path);
  Q_INVOKABLE void indexFolder();
  Q_INVOKABLE void startTrackFile(int fileID, const QString& filename,
                                  qint64 size, bool status = true);
  Q_INVOKABLE void removeFile(int index);

  void updateDownloadProgress();
  void loadFilesFromDatabase();
  void updateFileInList(const QString& fileName, const QVariantMap& data);

  QString formatSize(qint64 bytes);
  qint64 parseSizeStringToBytes(const QString& sizeStr);

 signals:
  void workDirChanged();
  void localFilesChanged();
  void filesChanged();

 private:
  explicit FileManager(QObject* parent = nullptr);

  NetworkManager* m_networkManager = nullptr;
  QString m_workDir;
  QVariantList m_localFiles;
  QHash<int, QFile*> m_openFiles;

  QVariantList m_files;

  static FileManager* m_instance;
};

#endif  // CLIENT_APP_APP_FILEMANAGER_H_
