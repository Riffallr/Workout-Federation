cmake_minimum_required(VERSION 3.15)

project(WorkoutFederation VERSION 1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED 20)

set(PostgreSQL_ROOT "C:/Program Files/PostgreSQL/19")
set(PostgreSQL_ADDITIONAL_VERSIONS "19")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)
find_package(PostgreSQL REQUIRED)

qt_standard_project_setup()

qt_add_executable(WorkoutFederation main.cpp mainwindow.cpp mainwindow.h mainwindow.ui databasemanager.h databasemanager.cpp logindialog.h logindialog.cpp app.rc)

if(WIN32)
    set_target_properties(WorkoutFederation PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

qt_add_resources(WorkoutFederation "resources" PREFIX "/" FILES style.qss app_icon.png)

target_link_libraries(WorkoutFederation PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Sql PostgreSQL::PostgreSQL)

