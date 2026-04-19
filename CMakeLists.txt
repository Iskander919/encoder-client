cmake_minimum_required(VERSION 3.16)

project(security_client LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Sql Network)

add_executable(security_client
  main.cpp
  guestwindow/guestwindow.cpp
  mainwindow/mainwindow.cpp
  signindialog/signindialog.cpp
  signindialog/signindialog.h
  signupdialog/signupdialog.cpp
  signupdialog/signupdialog.h
  userwindow/userwindow.cpp
  network_manager/network_manager.cpp
  network_manager/network_manager.h
)

target_link_libraries(security_client PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(security_client PRIVATE Qt6::Network)

target_include_directories(security_client PRIVATE
  guestwindow
  mainwindow
  signindialog
  signupdialog
  userwindow
  network_manager
)

include(GNUInstallDirs)
install(TARGETS security_client
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
