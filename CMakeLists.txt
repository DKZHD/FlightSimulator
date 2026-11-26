cmake_minimum_required(VERSION 3.20)
project(FlightSimulator)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


include(FetchContent)

FetchContent_Declare(
	TempoUI
	GIT_REPOSITORY https://github.com/DKZHD/TempoUI
	GIT_TAG v1.0.1
)
FetchContent_MakeAvailable(TempoUI)

set(SOURCE_FILES
        src/Plane/Plane.h
        src/Plane/Plane.cpp
        src/Airport/Airport.cpp
        src/Airport/Airport.h
        src/main.cpp
        src/AirportRegistry/AirportRegistry.cpp
        src/AirportRegistry/AirportRegistry.h
        src/UI/UI.cpp
        src/UI/UI.h
        src/PlaneRegistry/PlaneRegistry.cpp
        src/PlaneRegistry/PlaneRegistry.h
        src/Geometry/Geometry.cpp
        src/Geometry/Geometry.h
)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME} PRIVATE TempoUI glfw stdc++exp)

TempoUI_Resources(${PROJECT_NAME})