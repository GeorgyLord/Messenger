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
    types.cpp
    types.h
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

qt_generate_deploy_app_script(
    TARGET appApp
    OUTPUT_SCRIPT deploy_script
)

install(SCRIPT ${deploy_script})

set(CPACK_PACKAGE_NAME "BlueBird")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_VENDOR "BlueBirdTeam")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "p2p файлообменник и мессенджер")
set(CPACK_GENERATOR "NSIS")
set(CPACK_NSIS_MUI_ICON "${CMAKE_SOURCE_DIR}/images/BlueBirdIcon.ico")
set(CPACK_NSIS_MUI_UNIICON "${CMAKE_SOURCE_DIR}/images/BlueBirdIcon.ico")

option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    enable_testing()
    
    find_package(GTest REQUIRED)
    
    add_executable(db_test
        tests/test_databasemanager.cpp
        databasemanager.cpp
        sessionmanager.cpp
    )
    
    target_link_libraries(db_test
        PRIVATE 
            Qt6::Core
            Qt6::Sql
            Qt6::Network
            GTest::gtest_main
    )
    
    target_include_directories(db_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME DatabaseManagerTest COMMAND db_test)
    
    add_executable(packetparser_test
        tests/test_packetparser.cpp
        packetparser.cpp
        sessionmanager.cpp
    )
    
    target_link_libraries(packetparser_test
        PRIVATE 
            Qt6::Core
            Qt6::Sql
            GTest::gtest_main
    )
    
    target_include_directories(packetparser_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME PacketParserTest COMMAND packetparser_test)
    
    message(STATUS "Tests enabled")
endif()

include(CPack)