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
        m_db = new DatabaseManager();
        tempFile.open();
        dbPath = tempFile.fileName();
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

// Существующие тесты (2)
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

// НОВЫЕ ПАРАМЕТРИЗОВАННЫЕ ТЕСТЫ ДЛЯ createChat (+5)
class CreateChatParamTest : public DatabaseManagerTest, 
                            public ::testing::WithParamInterface<QString> {};

TEST_P(CreateChatParamTest, CreateVariousChats) {
    QString partnerName = GetParam();
    bool result = m_db->createChat(partnerName);
    EXPECT_TRUE(result) << "Не удалось создать чат с: " << partnerName.toStdString();
}

INSTANTIATE_TEST_SUITE_P(
    ChatNames,
    CreateChatParamTest,
    ::testing::Values(
        "Alice",
        "Bob", 
        "Charlie",
        "David",
        "Eve"
    )
);

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}