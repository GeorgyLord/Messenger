#include <gtest/gtest.h>
#include "packetparser.h"

class PacketParserTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(PacketParserTest, ParseLoginResponse) {
    QByteArray data = "230:logged in userID:123\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 230);
    EXPECT_EQ(response->message, "logged in");
    
    auto loginResp = response.staticCast<LoginResponse>();
    EXPECT_EQ(loginResp->userID, 123);
}

TEST_F(PacketParserTest, ParseLoginResponseWithDifferentUserId) {
    QByteArray data = "230:logged in userID:456\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_FALSE(response->isError);
    EXPECT_EQ(response->code, 230);
    
    auto loginResp = response.staticCast<LoginResponse>();
    EXPECT_EQ(loginResp->userID, 456);
}

TEST_F(PacketParserTest, ParseErrorResponse) {
    QByteArray data = "400:Bad Request\n";
    auto response = PacketParser::parseCode(data);
    
    EXPECT_TRUE(response->isError);
    EXPECT_EQ(response->code, 400);
    EXPECT_EQ(response->message, "Bad Request");
}

TEST_F(PacketParserTest, IsResponseDetection) {
    QByteArray responseData = "200:online userID:123\n";
    EXPECT_TRUE(PacketParser::isResponse(responseData));
    
    QByteArray commandData = "MESS\tAlice\tHello";
    EXPECT_FALSE(PacketParser::isResponse(commandData));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}