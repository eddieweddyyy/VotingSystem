# Make sure that the build folder does not exist
# Run: cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:\Qt\6.9.2\mingw_64"
# Run cmake --build build

# This will correctly set up the CMake environment

# Before able to run the .exe, need to open the "Qt 6.9.2 (MinGW 13.1.0 64-bit)" terminal and run "windeployqt VotingSystem.exe" in order for the .\VotingSystem.exe to open windows.

cmake_minimum_required(VERSION 3.16)
project(VotingSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt
set(CMAKE_PREFIX_PATH "Project1/Include/cmake")
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)
# find_package(GTest REQUIRED)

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
    Project1/src/Interface.ui
    Project1/src/HelpPage.ui
    Project1/src/MainWindow.ui
    Project1/src/ResultsPage.ui
    Project1/src/VotingPage.ui
)
qt_add_executable(VotingSystem 
${CMAKE_SOURCE_DIR}/${SOURCES})

# Link Qt libraries
target_link_libraries(VotingSystem
    PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test
)

# Each QT Test has its own main, so it has to have its own executable
qt_add_executable(HelpPageTest
Project1/testing/HelpPageTest.cpp
Project1/src/HelpPage.cpp)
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
Project1/testing/MainWindowTest.cpp
Project1/src/MainWindow.cpp)
target_link_libraries(MainWindowTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)

qt_add_executable(ResultsPageTest
Project1/testing/ResultsPageTest.cpp
Project1/src/ResultsPage.cpp)
target_link_libraries(ResultsPageTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)

qt_add_executable(VotingPageTest
Project1/testing/VotingPageTest.cpp
Project1/src/VotingPage.cpp)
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
# Project1/testing/CandidateTest.cpp
Project1/testing/BallotTest.cpp
Project1/testing/BallotFileReaderTest.cpp
Project1/testing/STVVotingTest.cpp
Project1/testing/AuditLogWriterTest.cpp
Project1/testing/InputTest.cpp
Project1/testing/PluralityVotingTest.cpp
Project1/testing/MunicipalVotingTest.cpp
)

target_include_directories(Election
  PUBLIC Project1/src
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