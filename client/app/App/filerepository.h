#ifndef FILEREPOSITORY_H
#define FILEREPOSITORY_H

#include <QList>
#include <QSqlDatabase>
#include <QString>
#include <QVariant>

class FileRepository {
 public:
  static bool saveFileRecord(const QString& filename, const QString& path,
                             qint64 size, double progress,
                             const QString& status, bool isDownload);
  static bool updateFileProgress(const QString& path, double progress,
                                 const QString& status);
  static QList<QVariantMap> getAllFiles();
  static bool deleteFileRecord(const QString& path);
  static bool clearSharedFiles(const QString& folderPath);
  static bool openFolderAndSelectFile(const QString& localPath);
  static QString getCreateTableSql();
};

#endif  // FILEREPOSITORY_H

