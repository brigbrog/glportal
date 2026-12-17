# Make list for hello window

cmake_minimum_required(VERSION 3.16)


project(GLPortal LANGUAGES CXX)


configure_file(./baseVertex.glsl ${CMAKE_CURRENT_BINARY_DIR}/baseVertex.glsl COPYONLY)
configure_file(./baseFragment.glsl ${CMAKE_CURRENT_BINARY_DIR}/baseFragment.glsl COPYONLY)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)


find_package(Qt6 REQUIRED COMPONENTS 
	Gui
	OpenGL
	Widgets)


add_executable(glportal)

target_sources(glportal
  PRIVATE
	glportal.cpp

	mainWindow.cpp
	mainWindow.h
	
#	triangleWindow.cpp
#	triangleWindow.h

	trianglePrism.cpp
	trianglePrism.h
)

target_link_libraries(glportal 
  PRIVATE
	Qt6::Gui
	Qt6::OpenGL
	Qt6::Widgets
)

#qt_standard_project_setup()

#qt_add_executable()





