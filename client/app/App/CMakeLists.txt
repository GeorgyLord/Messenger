cmake_minimum_required(VERSION 3.16)

project(App VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Sql)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appApp
    main.cpp
    networkmanager.cpp
    networkmanager.h
)

qt_add_qml_module(appApp
    URI App
    QML_FILES
        Main.qml
        SOURCES
        SOURCES coreconnector.h coreconnector.cpp
        SOURCES
        RESOURCES
        RESOURCES
        QML_FILES Login.qml
        QML_FILES Filesharer.qml
        QML_FILES Settings.qml
        QML_FILES Dialog.qml
        SOURCES messagemodel.h messagemodel.cpp
        SOURCES databasemanager.h databasemanager.cpp
        SOURCES networkmanager.h networkmanager.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.set_target_properties(appApp PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appApp
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appApp
    PRIVATE Qt6::Quick
    Qt6::Sql
)

include(GNUInstallDirs)
install(TARGETS appApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
