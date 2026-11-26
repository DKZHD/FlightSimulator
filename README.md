## Flight Simulator
A small C++ flight simulation application built with TempoUI. The demo showcases a plane flying from Oslo to Sydney. All airports are defined within a yaml file inside `assets/countries/countries.yaml`

Built upon a custom UI library with the name TempoUI.

## Build and run
Tested on Windows with MinGW (C++23), CMake, and Ninja.

```bash
cmake -S . -G Ninja -B build
```
```bash
cmake --build build
```
```bash
cd build
```
```bash
.\FlightSimulator.exe
```
Note the change to build directory before running the executable. This project uses relative paths which requires this process.

# Try the Demo
By default the simulation is paused. Press play or one of the speed multiplier buttons to see the plane fly from Oslo to Sydney. Every airport can be interacted with and will display a simulated local time as well as its coordinates in longitude and latitude. 

# Screenshot
![screenshot](assets/documentation/screenshot.png)