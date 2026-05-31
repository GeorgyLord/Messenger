// Copyright 2026 BlueBird Team

#include "filemanager.h"  // NOLINT

#include <QDebug>
#include <QDirIterator>
#include <QSqlError>
#include <QSqlQuery>
#include <QUrl>

#include "networkmanager.h"  // NOLINT

FileManager* FileManager::m_instance = nullptr;

FileManager* FileManager::instance(QObject* parent) {
  if (!m_instance) {
    m_instance = new FileManager(parent);
  }
  return m_instance;
}

FileManager::FileManager(QObject* parent) : QObject(parent) {}

void FileManager::setWorkDir(const QString& path) {
  qDebug() << "[FileManager->setWorkDir]" << path;
  QString cleanPath =
      QUrl(path).isLocalFile() ? QUrl(path).toLocalFile() : path;

  if (m_workDir != cleanPath) {
    // if (!m_workDir.isEmpty()) {
    //     DatabaseManager::instance()->clearSharedFiles(m_workDir);
    // }

    m_workDir = cleanPath;
    emit workDirChanged();

    indexFolder();
    loadFilesFromDatabase();
    // emit filesChanged();
    qDebug() << "[FileManager->setWorkDir]"
             << "выбрана новая папка раздачи:" << m_workDir;
  } else {
    qDebug() << "[FileManager->setWorkDir]" << "такая папка уже выбрана";
  }
}

QString FileManager::formatSize(qint64 bytes) {
  if (bytes < 1024) {
    return QString::number(bytes) + " B";
  }
  if (bytes < 1024 * 1024) {
    return QString::number(bytes / 1024.0, 'f', 1) + " KB";
  }
  return QString::number(bytes / (1024.0 * 1024.0), 'f', 1) + " MB";
}

void FileManager::updateFileInList(const QString& fileName,
                                   const QVariantMap& data) {
  bool found = false;
  for (int i = 0; i < m_files.size(); ++i) {
    QVariantMap fileMap = m_files[i].toMap();
    if (fileMap["fileName"].toString() == fileName) {
      for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        fileMap[it.key()] = it.value();
      }
      m_files[i] = fileMap;
      found = true;
      break;
    }
  }

  if (!found) {
    m_files.append(data);
  }
  qDebug() << "----------";
  qDebug() << m_files.size();
  emit filesChanged();
}

void FileManager::indexFolder() {
  // qDebug() << "[FileManager->indexFolder]";
  if (m_workDir.isEmpty()) {
    qWarning() << "[FM] Рабочая папка не установлена, индексация невозможна";
    return;
  }
  QDir dir(m_workDir);
  QFileInfoList files = dir.entryInfoList(QDir::Files);

  qDebug() << "[FM] Начинаю индексацию папки:" << m_workDir
           << ". Найдено файлов:" << files.size();

  for (const QFileInfo& fi : files) {
    // QVariantMap fileData;

    QString fileName = fi.fileName();
    QString fullPath = fi.absoluteFilePath();
    qint64 fileSize = fi.size();

    bool success = DatabaseManager::instance()->saveFileRecord(
        fileName, fullPath, fileSize, 0.0, "Раздается", false);
    if (success) {
      qDebug() << "[FM] Файл проиндексирован и сохранен в БД:" << fileName;
    } else {
      qWarning() << "[FM] Ошибка сохранения файла в БД:" << fileName;
    }
    /*
    fileData["fileName"] = fi.fileName();
    fileData["fileSize"] = formatSize(fi.size());
    fileData["progress"] = 1.0;
    fileData["status"] = "Раздается";
    fileData["speed"] = "0 КБ/с";
    fileData["isDownload"] = false;
    fileData["localPath"] = fi.absoluteFilePath();
    */

    // updateFileInList(fi.fileName(), fileData);

    // qDebug() << fileData["fileName"] << fileData["fileSize"] <<
    // fileData["status"] << fileData["localPath"];
  }
}

// startDownload
void FileManager::startTrackFile(int fileID, const QString& file_path,
                                 qint64 size, bool status) {
  qDebug() << "[FM] Начинаю отслеживать файл";

  QString filename = QFileInfo(file_path).fileName();
  DatabaseManager::instance()->saveFileRecord(
      filename, file_path, size, 0.0, status ? "Скачивание" : "Раздается",
      status);

  QVariantMap fileData;
  fileData["fileName"] = filename;
  fileData["fileSize"] = formatSize(size);
  fileData["progress"] = 0.0;
  fileData["status"] = "Раздается";
  fileData["speed"] = "0 КБ/с";
  fileData["isDownload"] = status;
  fileData["localPath"] = file_path;
  // fileData["localPath"] = m_workDir + "/" + filename;

  updateFileInList(filename, fileData);
}

void FileManager::updateDownloadProgress() {
  //QString downloadFolder = m_networkManager->getDownloadFolder();

  /*
  for (int i = 0; i < m_files.size(); ++i) {
      QVariantMap fileMap = m_files[i].toMap();

      if (fileMap["isDownload"].toBool()) {
          QString localPath = fileMap["localPath"].toString();
          QString fileName = fileMap["fileName"].toString();
          QString fullPath = downloadFolder + "/" + fileName;
          //qDebug() << "[FM->updateDownloadProgress] обновление данных для" <<
  i << fileName << fullPath;

          if (QFile::exists(fullPath)) {
              QFileInfo fileInfo(fullPath);
              qint64 currentSize = fileInfo.size();

              QString sizeStr = fileMap["fileSize"].toString();
              qint64 totalSize = parseSizeStringToBytes(sizeStr);

              if (totalSize > 0) {
                  double progress = static_cast<double>(currentSize) /
  totalSize; progress = qMin(1.0, progress);

                  fileMap["progress"] = progress;

                  if (progress >= 1.0) {
                      fileMap["status"] = "Завершено";
                  } else {
                      fileMap["status"] = "Загрузка...";
                  }

                  m_files[i] = fileMap;
                  qDebug() << "[FM] Обновлен прогресс для" << fileName << ":" <<
  (progress * 100) << "% (" << currentSize << "/" << sizeStr << ")";
              }
          }
      }
  }
  */
  // emit filesChanged();

  /*
  bool changed = false;

  for (int i = 0; i < m_files.size(); ++i) {
    QVariantMap fileMap = m_files[i].toMap();
    QString localPath = fileMap["localPath"].toString();
    bool isDownload = fileMap["isDownload"].toBool();

    if (localPath.isEmpty()) continue;

    QFileInfo fileInfo(localPath);
    if (fileInfo.exists()) {
      qint64 currentSizeOnDisk = fileInfo.size();
      qint64 totalSize = parseSizeStringToBytes(fileMap["fileSize"].toString());

      if (totalSize > 0) {
        double newProgress = static_cast<double>(currentSizeOnDisk) / totalSize;
        newProgress = qMin(1.0, newProgress);
        if (qAbs(fileMap["progress"].toDouble() - newProgress) > 0.01 ||
            fileMap["status"].toString() == "Ожидание") {
          fileMap["progress"] = newProgress;

          if (isDownload) {
            if (newProgress >= 1.0) {
              fileMap["status"] = "Завершено";
            } else {
              fileMap["status"] = "Загрузка...";
            }
          } else {
            fileMap["status"] = "Раздается";
          }

          m_files[i] = fileMap;
          changed = true;

          qDebug() << "[FM] Обновлен статус файла"
                   << fileMap["fileName"].toString() << ":"
                   << (newProgress * 100) << "%";
        }
      }
    } else if (isDownload) {
      if (fileMap["status"].toString() != "Ожидание...") {
        fileMap["status"] = "Ожидание...";
        fileMap["progress"] = 0.0;
        m_files[i] = fileMap;
        changed = true;
      }
    }
  }
  if (changed) {
    emit filesChanged();
  }
  */
  bool changed = false;

  for (int i = 0; i < m_files.size(); ++i) {
      QVariantMap fileMap = m_files[i].toMap();
      QString localPath = fileMap["localPath"].toString();
      bool isDownload = fileMap["isDownload"].toBool();

      if (localPath.isEmpty()) continue;

      QFileInfo fileInfo(localPath);
      if (fileInfo.exists()) {
          qint64 currentSizeOnDisk = fileInfo.size();
          qint64 totalSize = parseSizeStringToBytes(fileMap["fileSize"].toString());

          if (totalSize > 0) {
              double newProgress = static_cast<double>(currentSizeOnDisk) / totalSize;
              newProgress = qMin(1.0, newProgress);

              // Сравниваем текущий прогресс в модели с новым
              if (qAbs(fileMap["progress"].toDouble() - newProgress) > 0.01) {
                  fileMap["progress"] = newProgress;

                  // Определяем статус
                  QString newStatus = isDownload ? (newProgress >= 1.0 ? "Завершено" : "Загрузка...") : "Раздается";
                  fileMap["status"] = newStatus;

                  // !!! ВАЖНО: Сохраняем новый прогресс в БД
                  DatabaseManager::instance()->updateFileProgress(localPath, newProgress, newStatus);

                  m_files[i] = fileMap;
                  changed = true;
              }
          }
      }
  }
  if (changed) {
      emit filesChanged();
  }
}

qint64 FileManager::parseSizeStringToBytes(const QString& sizeStr) {
  QStringList parts = sizeStr.split(" ");
  if (parts.size() != 2) return 0;

  double value = parts[0].toDouble();
  QString unit = parts[1];

  if (unit == "B") {
    return static_cast<qint64>(value);
  } else if (unit == "KB") {
    return static_cast<qint64>(value * 1024);
  } else if (unit == "MB") {
    return static_cast<qint64>(value * 1024 * 1024);
  }

  return 0;
}

void FileManager::setNetworkManager(NetworkManager* nm) {
  m_networkManager = nm;
}

void FileManager::loadFilesFromDatabase() {
  qDebug() << "[FM] Загрузка списка файлов из базы данных";

  QList<QVariantMap> dbFiles = DatabaseManager::instance()->getAllFiles();
  m_files.clear();

  for (QVariantMap& fileData : dbFiles) {
    // qint64 bytes = fileData["fileSize"].toLongLong();
    // fileData["fileSize"] = formatSize(bytes);
    // //fileData.remove("fileSizeBytes");
    // fileData["isDownload"] = 0;
    // fileData["fileName"] = "fileName";

    QVariantMap uiItem;
    uiItem["fileName"] = fileData["filename"].toString();
    uiItem["localPath"] = fileData["path"].toString();
    qint64 sizeInBytes = fileData["size"].toLongLong();
    uiItem["fileSize"] = formatSize(sizeInBytes);
    uiItem["progress"] = fileData["progress"].toDouble();
    uiItem["status"] = fileData["status"].toString();
    uiItem["isDownload"] = fileData["is_download"].toBool();
    uiItem["speed"] = "0 B/s";

    m_files.append(uiItem);
  }

  qDebug() << "[FM] Загружено файлов из БД:" << m_files.size();
  emit filesChanged();
}

void FileManager::removeFile(int index) {
  qDebug() << "[FM] удаление отслеживания " << index;
  if (index < 0 || index >= m_files.size()) {
    qWarning() << "[FM] Попытка удаления по неверному индексу:" << index;
    return;
  }

  QVariantMap fileData = m_files[index].toMap();
  QString path = fileData["localPath"].toString();

  if (!path.isEmpty()) {
    DatabaseManager::instance()->deleteFileRecord(path);
  } else {
    qWarning() << "[FM] Не удалось получить путь для удаления из БД";
  }

  m_files.removeAt(index);
  emit filesChanged();

  qDebug() << "[FM] Файл удален из списка. Осталось файлов:" << m_files.size();
}
