![pipeline status](https://gitlab.informatics.ru/2025-2026/hse/s105d/final-project-team-2/badges/main/pipeline.svg)

# P2P Мессенджер с файлообменником
Кроссплатформенный мессенджер с текстовыми сообщениями и передачей файлов.
Сервер на чистом C, клиент на Qt/QML. Поддержка Windows и Linux.
## 👥 Команда

|             Роль             |        Имя        |
|------------------------------|-------------------|
| Тимлид, сервер, криптография | Александр Курасов |
|           GUI, QML           | Елкин Георгий |
|   Клиентский движок (C++/Qt) | Чжао Исюань |
|       Фулстак, связка        | Стрельцов Андрей |
|           Фронтенд           | Алексей Туховский |

## 🛠 Стек технологий

- Сервер: C++, сокеты, MySQL
- Клиент: C++17, Qt 6 (QtNetwork, QtSql, QtQuick)
- GUI: QML
- Протокол: собственный
- Базы данных: MySQL (сервер), SQLite (клиент)

## 📁 Архитектура

- server/ — центральный сервер (C++)
- client/ — клиентская часть
  - app - главное приложение
  - linux - daemon Linux
  - windows - служба Windows
- common/ — общие заголовки и протоколы
- testing - тесты
- docs - документация
- data_base - базы данных

## 🚀 Сборка и запуск

### Сервер (Linux)
```bash
chmod +x requirements.sh
./requirements.sh
```

Далее нужно прогнать SQL - скрипт через mysql и запустить его

```bash
sudo systemctl status mysql
sudo systemctl start mysql
sudo systemctl enable mysql
sudo mysql -u root < db_create.sql
```

Далее нужно запустить сервер
```bash
./server-messenger
```

### Клиент (Windows)
В терминале MSYS2 64:

```bash
pacman -S mingw-w64-x86_64-gtest
```

## Как работать с Git
- Устанавливаем git bash по видеоролику
- Через git clone в qt creator клонируем проект
- Запускаем проект через Cmake.txt
- Собираем и запускаем приложение

## Лицензия

--------