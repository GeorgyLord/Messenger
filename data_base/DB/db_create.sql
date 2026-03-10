SET NAMES 'utf8mb4';
CREATE USER IF NOT EXISTS 'sasha'@'%' IDENTIFIED BY '12345';
CREATE DATABASE messenger_db CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
GRANT ALL PRIVILEGES ON messenger_db.* TO 'sasha'@'%' WITH GRANT OPTION;

USE messenger_db;

CREATE TABLE Users
(
  ID          INT NOT NULL AUTO_INCREMENT PRIMARY KEY,
  User        VARCHAR(32) NOT NULL UNIQUE,
  Passwd      VARCHAR(32) NOT NULL,
  Description VARCHAR(256) NOT NULL DEFAULT ''
);

INSERT INTO Users (User, Passwd, Description)
  VALUES('user1', '1', 'First test user');
