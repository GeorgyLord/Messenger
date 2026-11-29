FILES="coreconnector.cpp coreconnector.h filemanager.cpp filemanager.h databasemanager.cpp databasemanager.h sessionmanager.cpp sessionmanager.h networkmanager.cpp networkmanager.h messagemodel.cpp messagemodel.h packetparser.cpp packetparser.h responses.h hashcrc.cpp hashcrc.h"

cpplint --filter=-legal/copyright $FILES > report.txt 2>&1

echo "Результаты в файле report.txt"
