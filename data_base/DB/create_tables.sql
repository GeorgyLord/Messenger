use server_db;

create table Users (
    User varchar(32) not null primary key,
    Passwd varchar(32) not null,
    IsAdmin boolean not null default false,
    Description varchar(256) not null default ''

);
