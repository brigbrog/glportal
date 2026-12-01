# Make list for hello window

cmake_minimum_required(VERSION 3.16)
project(GLPortal VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(GLPortal mainWindow.cpp)
target_link_libraries(GLPortal PRIVATE Qt6::Widgets)

set_target_properties(GLPortal PROPERTIES
	MACOSX_BUNDLE ON
	WIN32_EXECUTABLE ON
)



