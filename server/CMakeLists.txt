cmake_minimum_required (VERSION 3.10)
project (ServerMessenger CXX)

set (TARGET server-messenger)
set (SOURCE_DIR src)

set (SRC_FILES
	${SOURCE_DIR}/main.cpp
	${SOURCE_DIR}/data_base.cpp
	${SOURCE_DIR}/server.cpp
	${SOURCE_DIR}/controller.cpp
	${SOURCE_DIR}/old_logger.cpp
)

set (LIB_FILES mysqlclient)

include_directories (/usr/include/mysql)

add_executable (${TARGET} ${SRC_FILES})
target_link_libraries (${TARGET} ${LIB_FILES})
