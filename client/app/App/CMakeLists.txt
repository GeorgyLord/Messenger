cmake_minimum_required(VERSION 3.16)

project(App VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Quick Sql Network)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appApp
    main.cpp
    coreconnector.cpp
    coreconnector.h
    messagemodel.cpp
    messagemodel.h
    databasemanager.cpp
    databasemanager.h
    networkmanager.cpp
    networkmanager.h
    packetparser.cpp
    packetparser.h
    responses.h
    sessionmanager.cpp
    sessionmanager.h
    filemanager.cpp
    filemanager.h
)

# ============================================
# КОПИРОВАНИЕ КАРТИНОК ИЗ ИСХОДНИКОВ В ПАПКУ СБОРКИ
# ============================================
add_custom_command(TARGET appApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/images
        $<TARGET_FILE_DIR:appApp>/images
    COMMENT "Copying images from source to build directory"
)

qt_add_qml_module(appApp
    URI App
    QML_FILES
        Main.qml
        Login.qml
        Filesharer.qml
        Settings.qml
        Dialog.qml
        Authorization.qml
    SOURCES
        filemanager.h
        filemanager.cpp
        SOURCES hashcrc.h hashcrc.cpp
)

set_target_properties(appApp PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appApp
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appApp
    PRIVATE 
        Qt6::Core
        Qt6::Quick
        Qt6::Sql
        Qt6::Network
)

include(GNUInstallDirs)
install(TARGETS appApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/images/
    DESTINATION ${CMAKE_INSTALL_BINDIR}/images
    FILES_MATCHING
    PATTERN "*.png"
    PATTERN "*.jpg"
    PATTERN "*.svg"
    PATTERN "*.ico"
)

set(MINGW_BIN_DIR "C:/msys64/mingw64/bin")
install(FILES
    "${MINGW_BIN_DIR}/libgcc_s_seh-1.dll"
    "${MINGW_BIN_DIR}/libstdc++-6.dll"
    "${MINGW_BIN_DIR}/libwinpthread-1.dll"
    "${MINGW_BIN_DIR}/libmd4c.dll"
    "${MINGW_BIN_DIR}/libfreetype-6.dll"
    "${MINGW_BIN_DIR}/libharfbuzz-0.dll"
    "${MINGW_BIN_DIR}/libpng16-16.dll"
    "${MINGW_BIN_DIR}/zlib1.dll"
    "${MINGW_BIN_DIR}/libb2-1.dll"
    "${MINGW_BIN_DIR}/libdouble-conversion.dll"
    "${MINGW_BIN_DIR}/libicuin78.dll"
    "${MINGW_BIN_DIR}/libpcre2-16-0.dll"
    "${MINGW_BIN_DIR}/libicuuc78.dll"
    "${MINGW_BIN_DIR}/libzstd.dll"
    "${MINGW_BIN_DIR}/libbz2-1.dll"
    "${MINGW_BIN_DIR}/libbrotlidec.dll"
    "${MINGW_BIN_DIR}/libgraphite2.dll"
    "${MINGW_BIN_DIR}/libglib-2.0-0.dll"
    "${MINGW_BIN_DIR}/libbrotlicommon.dll"
    "${MINGW_BIN_DIR}/libintl-8.dll"
    "${MINGW_BIN_DIR}/libpcre2-8-0.dll"
    "${MINGW_BIN_DIR}/libiconv-2.dll"
    "${MINGW_BIN_DIR}/libicudt78.dll"
    "${MINGW_BIN_DIR}/libsqlite3-0.dll"
    DESTINATION ${CMAKE_INSTALL_BINDIR}
)

set(WINDEPLOYQT_EXECUTABLE "C:/msys64/mingw64/bin/windeployqt.exe")
install(CODE "
    execute_process(
        COMMAND \"${WINDEPLOYQT_EXECUTABLE}\"
            --dir \"\${CMAKE_INSTALL_PREFIX}/bin\"
            --qmldir \"${CMAKE_CURRENT_SOURCE_DIR}\"
            \"\${CMAKE_INSTALL_PREFIX}/bin/appApp.exe\"
        COMMAND_ECHO STDOUT
        RESULT_VARIABLE _deploy_result
    )
    if(NOT \${_deploy_result} EQUAL 0)
        message(FATAL_ERROR \"windeployqt failed with code \${_deploy_result}\")
    endif()

    if(EXISTS \"\${CMAKE_INSTALL_PREFIX}/bin/qml\")
        file(COPY \"\${CMAKE_INSTALL_PREFIX}/bin/qml/\" DESTINATION \"\${CMAKE_INSTALL_PREFIX}/bin\")
        file(REMOVE_RECURSE \"\${CMAKE_INSTALL_PREFIX}/bin/qml\")
    endif()
")

set(CPACK_PACKAGE_NAME "BlueBird")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_VENDOR "BlueBirdTeam")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "p2p файлообменник и мессенджер")
if(WIN32)
    set(CPACK_GENERATOR "NSIS")
    set(CPACK_PACKAGE_NAME "BlueBird")
    set(CPACK_PACKAGE_INSTALL_DIRECTORY "BlueBird")
    set(CPACK_NSIS_MUI_ICON "${CMAKE_SOURCE_DIR}/images/BlueBirdIcon.ico")
    set(CPACK_NSIS_MUI_UNIICON "${CMAKE_SOURCE_DIR}/images/BlueBirdIcon.ico")
    set(CPACK_NSIS_MENU_LINKS "bin/appApp.exe" "BlueBird Messanger")
    set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
    set(CPACK_NSIS_DISPLAY_NAME "BlueBird Messanger")
endif()

option(BUILD_TESTS "Build unit tests" ON)
option(ENABLE_COVERAGE "Enable code coverage" OFF)

if(BUILD_TESTS)
    enable_testing()
    
    find_package(GTest REQUIRED)
    
    set(TEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../testing)
    
    if(ENABLE_COVERAGE)
        set(COVERAGE_FLAGS -fprofile-arcs -ftest-coverage)
        set(COVERAGE_LIB gcov)
        message(STATUS "Code coverage enabled")
    else()
        set(COVERAGE_FLAGS "")
        set(COVERAGE_LIB "")
    endif()
    
    # DatabaseManager тесты
    add_executable(db_test
        ${TEST_DIR}/test_databasemanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/databasemanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/sessionmanager.cpp
    )
    target_compile_options(db_test PRIVATE ${COVERAGE_FLAGS})
    target_link_libraries(db_test
        PRIVATE 
            Qt6::Core
            Qt6::Sql
            Qt6::Network
            GTest::gtest_main
            ${COVERAGE_LIB}
    )
    target_include_directories(db_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME DatabaseManagerTest COMMAND db_test)
    
    # PacketParser тесты
    add_executable(packetparser_test
        ${TEST_DIR}/test_packetparser.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/packetparser.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/sessionmanager.cpp
    )
    target_compile_options(packetparser_test PRIVATE ${COVERAGE_FLAGS})
    target_link_libraries(packetparser_test
        PRIVATE 
            Qt6::Core
            Qt6::Sql
            GTest::gtest_main
            ${COVERAGE_LIB}
    )
    target_include_directories(packetparser_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME PacketParserTest COMMAND packetparser_test)
    
    # SessionManager тесты
    add_executable(session_test
        ${TEST_DIR}/test_sessionmanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/sessionmanager.cpp
    )
    target_compile_options(session_test PRIVATE ${COVERAGE_FLAGS})
    target_link_libraries(session_test
        PRIVATE 
            Qt6::Core
            GTest::gtest_main
            ${COVERAGE_LIB}
    )
    target_include_directories(session_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME SessionManagerTest COMMAND session_test)
    
    # NetworkManager тесты
    add_executable(network_test
        ${TEST_DIR}/test_networkmanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/networkmanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/packetparser.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/sessionmanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/databasemanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/filemanager.cpp
    )
    target_compile_options(network_test PRIVATE ${COVERAGE_FLAGS})
    target_link_libraries(network_test
        PRIVATE 
            Qt6::Core
            Qt6::Sql
            Qt6::Network
            GTest::gtest_main
            ${COVERAGE_LIB}
    )
    target_include_directories(network_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME NetworkManagerTest COMMAND network_test)

    # CoreConnector тесты
    add_executable(core_test
        ${TEST_DIR}/test_coreconnector.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/coreconnector.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/networkmanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/messagemodel.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/databasemanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/sessionmanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/packetparser.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/filemanager.cpp
    )
    target_compile_options(core_test PRIVATE ${COVERAGE_FLAGS})
    target_link_libraries(core_test
        PRIVATE 
            Qt6::Core
            Qt6::Sql
            Qt6::Network
            GTest::gtest_main
            ${COVERAGE_LIB}
    )
    target_include_directories(core_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME CoreConnectorTest COMMAND core_test)
    
    # ============================================
    # MessageModel тесты
    # ============================================
    add_executable(messagemodel_test
        ${TEST_DIR}/test_messagemodel.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/messagemodel.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/databasemanager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/sessionmanager.cpp
    )
    target_compile_options(messagemodel_test PRIVATE ${COVERAGE_FLAGS})
    target_link_libraries(messagemodel_test
        PRIVATE 
            Qt6::Core
            Qt6::Sql
            Qt6::Network
            GTest::gtest_main
            ${COVERAGE_LIB}
    )
    target_include_directories(messagemodel_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME MessageModelTest COMMAND messagemodel_test)
    
    message(STATUS "Tests enabled")
endif()

include(CPack)
