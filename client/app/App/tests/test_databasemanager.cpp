#include <gtest/gtest.h>
#include <QTemporaryFile>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QCoreApplication>
#include <QDebug>
#include "databasemanager.h"

class DatabaseManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Создаём объект DatabaseManager
        m_db = new DatabaseManager();
        
        // Создаём временный файл
        tempFile.open();
        dbPath = tempFile.fileName();
        
        // Инициализируем БД (через объект)
        bool result = m_db->initialize(dbPath);
        ASSERT_TRUE(result) << "Не удалось инициализировать БД";
    }

    void TearDown() override {
        delete m_db;
        QSqlDatabase::database().close();
        QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
        tempFile.close();
    }

    QTemporaryFile tempFile;
    QString dbPath;
    DatabaseManager* m_db;
};

TEST_F(DatabaseManagerTest, CreateTables) {
    QSqlQuery query;
    
    bool result = query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='local_messages'");
    ASSERT_TRUE(result);
    ASSERT_TRUE(query.next());
    EXPECT_EQ(query.value(0).toString(), "local_messages");
    
    result = query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='local_chats'");
    ASSERT_TRUE(result);
    ASSERT_TRUE(query.next());
    EXPECT_EQ(query.value(0).toString(), "local_chats");
}

TEST_F(DatabaseManagerTest, CreateChat) {
    bool result = m_db->createChat("TestUser");
    EXPECT_TRUE(result);
}

int main(int argc, char **argv) {
    // Инициализируем QCoreApplication (НЕОБХОДИМО для Qt SQL)
    QCoreApplication app(argc, argv);
    
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    
    return result;
}