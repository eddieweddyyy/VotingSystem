# Voting System Implementation
**Em Kramer, Elliott Levine, Eddie Jang, Cole Hansen**

## Getting Started
### To Build On Local Machine:

Download Qt (For Mac)

    brew install qt@6

Delete build folder if exists

    rm -rf build

Comment out:

    set(CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}\\Lib\\qt_linux\\qt_install")
    set(Qt6_NO_SYSTEM_PATHS ON)
Delete build folder if exists -> rm -rf build

    cmake -S . -B build
    cmake --build build

### To build in CSE Lab Machine:

Delete build folder if exists

    rm -rf build

Create build folder
    
    mkdir build
Go into the build folder

    cd build
Make

    cmake .. -DCMAKE_PREFIX_PATH="$HOME/repo-Team5/Lib/qt_linux/qt_install"-DQt6_DIR="$HOME/repo-Team5/Lib/qt_linux/qt_install/lib/cmake/Qt6"

Change $HOME if it does not match the actual path
    
    cd ..
    cmake --build build

### Prepare the data for run

Copy and paste the csv files from src into build

### To run the system:

On terminal in directory repo-Team5/build:

    ./VotingSystem

### To run the test:

on terminal in directory repo-Team5/build:

    ./HelpPageTest
    ./InterfaceTest
    ./MainWindowTest
    ./ResultsPageTest
    ./SystemTest
    ./test or ./ctest

### If build failed due to:

    'Test run of "moc" executable "$HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/moc" failed.' or something similar:
#### Run: 

    chmod +x $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/*
Verify with (should show that it is executable): 

    ls -l $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/moc

## Special Issue
There is currently an occasional bug when running SystemTest, MainWindowTest, or InterfaceTest. Be sure to repeat the process until getting the correct result (passing all the test without an error) until the bug is handled.
