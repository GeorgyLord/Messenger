#include <gtest/gtest.h>
#include "packetparser.h"

class PacketParserTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// ============================================
// ТЕСТЫ ДЛЯ isResponse()
// ============================================

TEST_F(PacketParserTest, IsResponseDetection) {
    QByteArray responseData = "200:online userID=123\n";
    EXPECT_TRUE(PacketParser::isResponse(responseData));
    
    QByteArray commandData = "MESS\t123\tAlice\t456\tHello World\n";
    EXPECT_FALSE(PacketParser::isResponse(commandData));
}

// ============================================
// ТЕСТЫ ДЛЯ parseLogin() (КОД 230)
// ФОРМАТ: "230: userID=123 logged in"
// ============================================

TEST_F(PacketParserTest, ParseLoginResponse) {
    QByteArray data = "230: userID=123 logged in\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 230);
    EXPECT_EQ(response->message, "logged in");
    
    auto loginResp = response.staticCast<LoginResponse>();
    EXPECT_EQ(loginResp->userID, 123);
}

TEST_F(PacketParserTest, ParseLoginResponseWithDifferentUserId) {
    QByteArray data = "230: userID=456 logged in\n";
    auto response = PacketParser::parseCode(data);
    
    auto loginResp = response.staticCast<LoginResponse>();
    EXPECT_EQ(loginResp->userID, 456);
}

// ============================================
// ТЕСТЫ ДЛЯ parseStatusUser() (КОД 200)
// ФОРМАТ: "online userID=123"
// ============================================

TEST_F(PacketParserTest, ParseStatusUserOnline) {
    QByteArray data = "200:online userID=123\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 200);
    EXPECT_EQ(response->message, "online");
    
    auto statusResp = response.staticCast<StatusUserResponse>();
    EXPECT_EQ(statusResp->userID, 123);
    EXPECT_TRUE(statusResp->isOnline);
}

TEST_F(PacketParserTest, ParseStatusUserOffline) {
    QByteArray data = "200:offline userID=456\n";
    auto response = PacketParser::parseCode(data);
    
    auto statusResp = response.staticCast<StatusUserResponse>();
    EXPECT_EQ(statusResp->userID, 456);
    EXPECT_FALSE(statusResp->isOnline);
}

// ============================================
// ТЕСТЫ ДЛЯ parseStatusMess() (КОД 200 delivered)
// ФОРМАТ: "delivered messID=789"
// ============================================

TEST_F(PacketParserTest, ParseStatusMess) {
    QByteArray data = "200:delivered messID=789\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 200);
    EXPECT_EQ(response->message, "delivered");
    
    auto statusResp = response.staticCast<StatusIdMessResponse>();
    EXPECT_EQ(statusResp->messID, 789);
}

// ============================================
// ТЕСТЫ ДЛЯ parseRegister() (КОД 201)
// ============================================

TEST_F(PacketParserTest, ParseRegisterResponse) {
    QByteArray data = "201:Created\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 201);
    EXPECT_EQ(response->message, "Created");
}

// ============================================
// ТЕСТЫ ДЛЯ parseFileShare() (КОД 201 fileID)
// ФОРМАТ: "shared fileID=999"
// ============================================

TEST_F(PacketParserTest, ParseFileShare) {
    QByteArray data = "201:shared fileID=999\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 201);
    EXPECT_EQ(response->message, "shared");
    
    auto fileResp = response.staticCast<FileShareResponse>();
    EXPECT_EQ(fileResp->fileID, 999);
}

// ============================================
// ТЕСТЫ ДЛЯ parseUnreg() (КОД 204)
// ============================================

TEST_F(PacketParserTest, ParseUnregResponse) {
    QByteArray data = "204:No content\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 204);
    EXPECT_EQ(response->message, "No content");
}

// ============================================
// ТЕСТЫ ДЛЯ parseFileDel() (КОД 204 fileID)
// ФОРМАТ: "removed fileID=888"
// ============================================

TEST_F(PacketParserTest, ParseFileDel) {
    QByteArray data = "204:removed fileID=888\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 204);
    EXPECT_EQ(response->message, "removed");
    
    auto fileResp = response.staticCast<FileDelResponse>();
    EXPECT_EQ(fileResp->fileID, 888);
}

// ============================================
// ТЕСТЫ ДЛЯ parseExit() (КОД 221)
// ============================================

TEST_F(PacketParserTest, ParseExitResponse) {
    QByteArray data = "221:Successful exit\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 221);
    EXPECT_EQ(response->message, "Successful exit");
}

// ============================================
// ТЕСТЫ ДЛЯ parseReceivedCommand() И parseReceivedMessage()
// ФОРМАТ: "MESS\t{id}\t{senderName}\t{user_id}\t{text}"
// ============================================

TEST_F(PacketParserTest, ParseReceivedCommand_ValidMessage) {
    QByteArray data = "MESS\t123\tAlice\t456\tHello World\n";
    QVariant result = PacketParser::parseReceivedCommand(data);
    
    EXPECT_TRUE(result.canConvert<QSharedPointer<Message>>());
    
    auto msg = result.value<QSharedPointer<Message>>();
    EXPECT_EQ(msg->sender, "Alice");
    EXPECT_EQ(msg->text, "Hello World");
}

TEST_F(PacketParserTest, ParseReceivedCommand_NotAMessage) {
    QByteArray data = "NOT_MESS\tsome data\n";
    QVariant result = PacketParser::parseReceivedCommand(data);
    
    EXPECT_FALSE(result.isValid());
}

// ============================================
// ПАРАМЕТРИЗОВАННЫЕ ТЕСТЫ ДЛЯ КОДОВ ОШИБОК
// ============================================

class ErrorCodeParamTest : public PacketParserTest,
                           public ::testing::WithParamInterface<std::tuple<int, QString>> {};

TEST_P(ErrorCodeParamTest, ParseVariousErrorCodes) {
    int code = std::get<0>(GetParam());
    QString message = std::get<1>(GetParam());
    
    QByteArray data = QString("%1:%2\n").arg(code).arg(message).toUtf8();
    auto response = PacketParser::parseCode(data);
    
    EXPECT_TRUE(response->isError);
    EXPECT_EQ(response->code, code);
    EXPECT_EQ(response->message, "unknown response.");
}

INSTANTIATE_TEST_SUITE_P(
    ErrorCodes,
    ErrorCodeParamTest,
    ::testing::Values(
        std::make_tuple(400, "Bad Request"),
        std::make_tuple(401, "Unauthorized"),
        std::make_tuple(403, "Forbidden"),
        std::make_tuple(404, "Not Found"),
        std::make_tuple(500, "Internal Server Error"),
        std::make_tuple(503, "Service Unavailable")
    )
);

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
