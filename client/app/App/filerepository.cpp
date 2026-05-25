// Copyright 2026 BlueBird Team

#include "filerepository.h"  // NOLINT

#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QSqlError>
#include <QSqlQuery>

bool FileRepository::openFolderAndSelectFile(const QString& localPath) {
#ifdef Q_OS_WIN
    QString cmd = QString("explorer.exe /select,\"%1\"")
                      .arg(QDir::toNativeSeparators(localPath));
    return QProcess::startDetached(cmd);
#elif defined(Q_OS_MAC)
    QString cmd = QString("open -R \"%1\"")
                      .arg(QDir::toNativeSeparators(localPath));
    return QProcess::startDetached(cmd);
#elif defined(Q_OS_LINUX)
    QString cmd = QString("xdg-open \"%1\"")
                      .arg(QFileInfo(localPath).absolutePath());
    return QProcess::startDetached(cmd);
#else
    Q_UNUSED(localPath);
    return false;
#endif
}

QString FileRepository::getCreateTableSql() {
    return R"(
        CREATE TABLE IF NOT EXISTS local_files (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            filename TEXT NOT NULL,
            path TEXT NOT NULL UNIQUE,
            size INTEGER,
            progress REAL DEFAULT 0.0,
            status TEXT,
            is_download INTEGER DEFAULT 0,
            timestamp INTEGER
        )
    )";
}

bool FileRepository::saveFileRecord(const QString& filename,
                                    const QString& path,
                                    qint64 size,
                                    double progress,
                                    const QString& status,
                                    bool isDownload) {
    QSqlQuery query;
    query.prepare(R"(
        INSERT OR REPLACE INTO local_files
        (filename, path, size, progress, status, is_download, timestamp)
        VALUES (:filename, :path, :size, :progress, :status,
                :is_download, :timestamp)
    )");

    query.bindValue(":filename", filename);
    query.bindValue(":path", path);
    query.bindValue(":size", size);
    query.bindValue(":progress", progress);
    query.bindValue(":status", status);
    query.bindValue(":is_download", isDownload ? 1 : 0);
    query.bindValue(":timestamp", QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qDebug() << "FileRepository: Ошибка сохранения записи файла:"
                 << query.lastError().text();
        return false;
    }

    return true;
}

bool FileRepository::updateFileProgress(const QString& path,
                                        double progress,
                                        const QString& status) {
    QSqlQuery query;
    query.prepare(R"(
        UPDATE local_files
        SET progress = :progress, status = :status
        WHERE path = :path
    )");

    query.bindValue(":progress", progress);
    query.bindValue(":status", status);
    query.bindValue(":path", path);

    if (!query.exec()) {
        qDebug() << "FileRepository: Ошибка обновления прогресса файла:"
                 << query.lastError().text();
        return false;
    }

    return true;
}

QList<QVariantMap> FileRepository::getAllFiles() {
    QList<QVariantMap> files;
    QSqlQuery query(
        "SELECT id, filename, path, size, progress, status, is_download, "
        "timestamp FROM local_files ORDER BY timestamp DESC");

    while (query.next()) {
        QVariantMap file;
        file["id"] = query.value(0);
        file["filename"] = query.value(1);
        file["path"] = query.value(2);
        file["size"] = query.value(3);
        file["progress"] = query.value(4);
        file["status"] = query.value(5);
        file["is_download"] = query.value(6).toBool();
        file["timestamp"] = query.value(7);
        files.append(file);
    }

    return files;
}

bool FileRepository::deleteFileRecord(const QString& path) {
    QSqlQuery query;
    query.prepare("DELETE FROM local_files WHERE path = :path");
    query.bindValue(":path", path);

    if (!query.exec()) {
        qDebug() << "FileRepository: Ошибка удаления записи файла:"
                 << query.lastError().text();
        return false;
    }

    return true;
}

bool FileRepository::clearSharedFiles(const QString& folderPath) {
    QDir dir(folderPath);
    if (!dir.exists()) {
        qDebug() << "FileRepository: Папка не существует:" << folderPath;
        return false;
    }

    // Удаляем файлы из папки
    QStringList files = dir.entryList(QDir::Files);
    bool success = true;
    for (const QString& file : files) {
        if (!dir.remove(file)) {
            qDebug() << "FileRepository: Не удалось удалить файл:" << file;
            success = false;
        }
    }

    // Очищаем записи в БД
    QSqlQuery query;
    if (!query.exec("DELETE FROM local_files")) {
        qDebug() << "FileRepository: Ошибка очистки записей файлов:"
                 << query.lastError().text();
        success = false;
    }

    return success;
}
