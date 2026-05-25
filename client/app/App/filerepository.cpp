#include "filerepository.h"

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QSqlError>
#include <QSqlQuery>

// FileRepository::FileRepository() {}

QString FileRepository::getCreateTableSql() {
  return R"(
        CREATE TABLE IF NOT EXISTS local_files (
            id_local INTEGER PRIMARY KEY AUTOINCREMENT,
            id_server INTEGER DEFAULT -1,
            filename TEXT,
            local_path TEXT UNIQUE,
            filesize_bytes INTEGER DEFAULT 0,
            progress REAL DEFAULT 0.0,
            is_download INTEGER DEFAULT 0,
            status TEXT,
            crc32 TEXT,
            added_at INTEGER
        )
    )";
}

bool FileRepository::saveFileRecord(const QString& filename,
                                    const QString& path, qint64 size,
                                    double progress, const QString& status,
                                    bool isDownload) {
  qDebug() << "[DM] сохраняю в бд запись об отслеживаемом файле: " << filename
           << "size (байт) =" << size;
  QSqlQuery query;
  query.prepare(R"(
        INSERT OR REPLACE INTO local_files
        (filename, local_path, filesize_bytes, progress, status, is_download, added_at)
        VALUES (:name, :path, :size, :prog, :stat, :is_dl, :time)
    )");

  query.bindValue(":name", filename);
  query.bindValue(":path", path);
  query.bindValue(":size", size);
  query.bindValue(":prog", progress);
  query.bindValue(":stat", status);
  query.bindValue(":is_dl", isDownload ? 1 : 0);
  query.bindValue(":time", QDateTime::currentSecsSinceEpoch());

  if (!query.exec()) {
    qDebug() << "[DB] Ошибка сохранения файла:" << query.lastError().text();
    return false;
  }
  return true;
}

bool FileRepository::updateFileProgress(const QString& path, double progress,
                                        const QString& status) {
  QSqlQuery query;
  query.prepare(
      "UPDATE local_files SET progress = :prog, status = :stat WHERE "
      "local_path = :path");
  query.bindValue(":prog", progress);
  query.bindValue(":stat", status);
  query.bindValue(":path", path);
  return query.exec();
}

QList<QVariantMap> FileRepository::getAllFiles() {
  QList<QVariantMap> files;
  QSqlQuery query(
      "SELECT filename, local_path, filesize_bytes, progress, is_download, "
      "status FROM local_files");

  while (query.next()) {
    QVariantMap fileData;
    fileData["fileName"] = query.value(0).toString();
    fileData["localPath"] = query.value(1).toString();
    fileData["fileSize"] = query.value(2).toLongLong();
    fileData["progress"] = query.value(3).toDouble();
    fileData["isDownload"] = query.value(4).toBool();
    fileData["status"] = query.value(5).toString();
    fileData["speed"] = "0 КБ/с";

    files.append(fileData);
  }
  return files;
}

bool FileRepository::deleteFileRecord(const QString& path) {
  if (path.isEmpty()) return false;

  QSqlQuery query;
  query.prepare("DELETE FROM local_files WHERE local_path = :path");
  query.bindValue(":path", path);

  if (!query.exec()) {
    qDebug() << "[DB] Ошибка удаления файла из БД:" << query.lastError().text();
    return false;
  }

  qDebug() << "[DB] Файл удален из базы:" << path;
  return true;
}
bool FileRepository::clearSharedFiles(const QString& folderPath) {
  if (folderPath.isEmpty()) {
    return false;
  }

  QSqlQuery query;
  query.prepare(
      "DELETE FROM local_files WHERE is_download = 0 AND local_path LIKE "
      ":path");

  QString pattern = folderPath;
  if (!pattern.endsWith('/') && !pattern.endsWith('\\')) {
    pattern += "/";
  }
  pattern += "%";

  query.bindValue(":path", pattern);

  if (!query.exec()) {
    qDebug() << "[DB] Ошибка очистки файлов папки:" << folderPath
             << query.lastError().text();
    return false;
  }

  qDebug() << "[DB] Старые раздачи из папки удалены:" << folderPath;
  return true;
}
bool FileRepository::openFolderAndSelectFile(const QString& localPath) {
  qDebug() << "[DM->openFolderAndSelectFile]";
  if (localPath.isEmpty()) {
    return false;
  }

  QFileInfo fileInfo(localPath);
  if (!fileInfo.exists()) {
    qDebug() << "Путь не существует:" << localPath;
    return false;
  }

  QString nativePath = QDir::toNativeSeparators(localPath);
  return QProcess::startDetached("explorer.exe", {"/select,", nativePath});
}

