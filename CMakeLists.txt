# Make sure that the build folder does not exist
# Run: cmake -S . -B build
# Run cmake --build build

# On CSE Lab Machine:  
# In build folder: cmake .. -DCMAKE_PREFIX_PATH="$HOME/repo-Team5/Lib/qt_linux/qt_install" -DQt6_DIR="$HOME/repo-Team5/Lib/qt_linux/qt_install/lib/cmake/Qt6"
# In repo folder: cmake --build build

# If failed due to : Test run of "moc" executable "/home/krame965/repo-Team5/Lib/qt_linux/qt_install/libexec/moc" failed.
# ls -l $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/moc
# This will correctly set up the CMake environment

# Build Steps:
# 1. If build folder exists, delete it. Create a new build folder
# 2. cd into the build folder and run: cmake .. -DCMAKE_PREFIX_PATH="$HOME/repo-Team5/Lib/qt_linux/qt_install" -DQt6_DIR="$HOME/repo-Team5/Lib/qt_linux/qt_install/lib/cmake/Qt6"
#    May need to change $HOME if it does not match the actual path
#    If not on CSE Lab machine, may just be able to run cmake ..
# 3. cd out of build folder in to repo-Team5 main folder and run: cmake --build build
#    If this failed due to: 'Test run of "moc" executable "/home/krame965/repo-Team5/Lib/qt_linux/qt_install/libexec/moc" failed.' or something similar:
#    Run: chmod +x $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/*
#    Verify with (should show that it is executable): ls -l $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/moc

# Force Qt lookup inside the repo only
# Use the Qt built inside the repo
set(CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}\\Lib\\qt_linux\\qt_install")
set(Project Project1)

# Prevent fallback to system Qt
set(Qt6_NO_SYSTEM_PATHS ON)



cmake_minimum_required(VERSION 3.16)
project(VotingSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)

# Add executable
set(SOURCES
    Project1/src/AuditLogWriter.cpp
    Project1/src/Ballot.cpp
    Project1/src/BallotFileReader.cpp
    Project1/src/Candidate.cpp
    Project1/src/PluralityVoting.cpp
    Project1/src/STVVoting.cpp
    Project1/src/VotingAlgorithm.cpp
    Project1/src/main.cpp
    Project1/src/Interface.cpp
    Project1/src/MainWindow.cpp
    Project1/src/ResultsPage.cpp
    Project1/src/VotingPage.cpp
    Project1/src/HelpPage.cpp
    Project1/src/Input.cpp
    Project1/src/interface.ui
    Project1/src/helppage.ui
    Project1/src/mainwindow.ui
    Project1/src/resultspage.ui
    Project1/src/votingpage.ui
)
qt_add_executable(VotingSystem 
${CMAKE_SOURCE_DIR}/${SOURCES})

# Link Qt libraries
target_link_libraries(VotingSystem
    PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test
)

# Each QT Test has its own main, so it has to have its own executable
qt_add_executable(HelpPageTest
${Project}/testing/HelpPageTest.cpp
${Project}/src/HelpPage.cpp)
target_link_libraries(HelpPageTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)

qt_add_executable(InterfaceTest
Project1/testing/InterfaceTest.cpp
Project1/src/Interface.cpp
Project1/src/HelpPage.cpp
Project1/src/MainWindow.cpp
Project1/src/ResultsPage.cpp
Project1/src/VotingPage.cpp
Project1/src/PluralityVoting.cpp
Project1/src/VotingAlgorithm.cpp
Project1/src/Candidate.cpp
Project1/src/Ballot.cpp
Project1/src/AuditLogWriter.cpp
Project1/src/Input.cpp
Project1/src/BallotFileReader.cpp
Project1/src/STVVoting.cpp
Project1/src/MunicipalVoting.cpp)

target_link_libraries(InterfaceTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)

qt_add_executable(MainWindowTest
${Project}/testing/MainWindowTest.cpp
${Project}/src/MainWindow.cpp)
target_link_libraries(MainWindowTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)

qt_add_executable(ResultsPageTest
${Project}/testing/ResultsPageTest.cpp
${Project}/src/ResultsPage.cpp)
target_link_libraries(ResultsPageTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)

qt_add_executable(VotingPageTest
${Project}/testing/VotingPageTest.cpp
${Project}/src/VotingPage.cpp)
target_link_libraries(VotingPageTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)

qt_add_executable(SystemTest
Project1/testing/SystemTest.cpp
Project1/src/Interface.cpp
Project1/src/HelpPage.cpp
Project1/src/MainWindow.cpp
Project1/src/ResultsPage.cpp
Project1/src/VotingPage.cpp
Project1/src/PluralityVoting.cpp
Project1/src/VotingAlgorithm.cpp
Project1/src/Candidate.cpp
Project1/src/Ballot.cpp
Project1/src/AuditLogWriter.cpp
Project1/src/Input.cpp
Project1/src/BallotFileReader.cpp
Project1/src/STVVoting.cpp
Project1/src/MunicipalVoting.cpp)
target_link_libraries(SystemTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)



include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_library(Election
  Project1/src/PluralityVoting.cpp
  Project1/src/VotingAlgorithm.cpp
  Project1/src/Candidate.cpp
  Project1/src/Ballot.cpp
  Project1/src/AuditLogWriter.cpp
  Project1/src/Input.cpp
  Project1/src/BallotFileReader.cpp
  Project1/src/STVVoting.cpp
  Project1/src/MunicipalVoting.cpp
)

set(TESTING
Project1/testing/CandidateTest.cpp
Project1/testing/BallotTest.cpp
Project1/testing/BallotFileReaderTest.cpp
Project1/testing/STVVotingTest.cpp
Project1/testing/AuditLogWriterTest.cpp
Project1/testing/InputTest.cpp
Project1/testing/PluralityVotingTest.cpp
Project1/testing/MunicipalVotingTest.cpp
)

target_include_directories(Election
  PUBLIC ${Project}/src
)

qt_add_executable(Test
${CMAKE_SOURCE_DIR}/${TESTING}
${CMAKE_SOURCE_DIR}/${Election}
)

target_link_libraries(
  Test
  PRIVATE
  Election
  GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(Test)
