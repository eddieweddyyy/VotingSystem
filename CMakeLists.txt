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
set(CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/Lib/qt_linux/qt_install")
set(Project Project2)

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
    ${Project}/src/AuditLogWriter.cpp
    ${Project}/src/STVBallotErrorWriter.cpp
    ${Project}/src/Ballot.cpp
    ${Project}/src/BallotFileReader.cpp
    ${Project}/src/Candidate.cpp
    ${Project}/src/PluralityVoting.cpp
    ${Project}/src/STVVoting.cpp
    ${Project}/src/MunicipalVoting.cpp
    ${Project}/src/VotingAlgorithm.cpp
    ${Project}/src/main.cpp
    ${Project}/src/Interface.cpp
    ${Project}/src/MainWindow.cpp
    ${Project}/src/ResultsPage.cpp
    ${Project}/src/VotingPage.cpp
    ${Project}/src/HelpPage.cpp
    ${Project}/src/Input.cpp
    ${Project}/src/interface.ui
    ${Project}/src/helppage.ui
    ${Project}/src/mainwindow.ui
    ${Project}/src/resultspage.ui
    ${Project}/src/votingpage.ui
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
add_test(NAME HelpPageTest COMMAND HelpPageTest)

qt_add_executable(InterfaceTest
${Project}/testing/InterfaceTest.cpp
${Project}/src/Interface.cpp
${Project}/src/HelpPage.cpp
${Project}/src/MainWindow.cpp
${Project}/src/ResultsPage.cpp
${Project}/src/VotingPage.cpp
${Project}/src/PluralityVoting.cpp
${Project}/src/VotingAlgorithm.cpp
${Project}/src/Candidate.cpp
${Project}/src/Ballot.cpp
${Project}/src/AuditLogWriter.cpp
${Project}/src/STVBallotErrorWriter.cpp
${Project}/src/Input.cpp
${Project}/src/BallotFileReader.cpp
${Project}/src/STVVoting.cpp
${Project}/src/MunicipalVoting.cpp)

target_link_libraries(InterfaceTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)
add_test(NAME InterfaceTest COMMAND InterfaceTest)

qt_add_executable(MainWindowTest
${Project}/testing/MainWindowTest.cpp
${Project}/src/MainWindow.cpp
${Project}/src/Interface.cpp
${Project}/src/HelpPage.cpp
${Project}/src/MainWindow.cpp
${Project}/src/ResultsPage.cpp
${Project}/src/VotingPage.cpp
${Project}/src/PluralityVoting.cpp
${Project}/src/VotingAlgorithm.cpp
${Project}/src/Candidate.cpp
${Project}/src/Ballot.cpp
${Project}/src/AuditLogWriter.cpp
${Project}/src/STVBallotErrorWriter.cpp
${Project}/src/Input.cpp
${Project}/src/BallotFileReader.cpp
${Project}/src/STVVoting.cpp
${Project}/src/MunicipalVoting.cpp)
target_link_libraries(MainWindowTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)
add_test(NAME MainWindowTest COMMAND MainWindowTest)

qt_add_executable(ResultsPageTest
${Project}/testing/ResultsPageTest.cpp
${Project}/src/ResultsPage.cpp)
target_link_libraries(ResultsPageTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)
add_test(NAME ResultsPageTest COMMAND ResultsPageTest)

qt_add_executable(VotingPageTest
${Project}/testing/VotingPageTest.cpp
${Project}/src/VotingPage.cpp)
target_link_libraries(VotingPageTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)
add_test(NAME VotingPageTest COMMAND VotingPageTest)

qt_add_executable(SystemTest
${Project}/testing/SystemTest.cpp
${Project}/src/Interface.cpp
${Project}/src/HelpPage.cpp
${Project}/src/MainWindow.cpp
${Project}/src/ResultsPage.cpp
${Project}/src/VotingPage.cpp
${Project}/src/PluralityVoting.cpp
${Project}/src/VotingAlgorithm.cpp
${Project}/src/Candidate.cpp
${Project}/src/Ballot.cpp
${Project}/src/AuditLogWriter.cpp
${Project}/src/STVBallotErrorWriter.cpp
${Project}/src/Input.cpp
${Project}/src/BallotFileReader.cpp
${Project}/src/STVVoting.cpp
${Project}/src/MunicipalVoting.cpp)
target_link_libraries(SystemTest PRIVATE Qt6::Gui Qt6::Test Qt6::Widgets)
add_test(NAME SystemTest COMMAND SystemTest)


include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_library(Election
  ${Project}/src/PluralityVoting.cpp
  ${Project}/src/VotingAlgorithm.cpp
  ${Project}/src/Candidate.cpp
  ${Project}/src/Ballot.cpp
  ${Project}/src/AuditLogWriter.cpp
  ${Project}/src/STVBallotErrorWriter.cpp
  ${Project}/src/Input.cpp
  ${Project}/src/BallotFileReader.cpp
  ${Project}/src/STVVoting.cpp
  ${Project}/src/MunicipalVoting.cpp
)

set(TESTING
${Project}/testing/CandidateTest.cpp
${Project}/testing/BallotTest.cpp
${Project}/testing/BallotFileReaderTest.cpp
${Project}/testing/STVVotingTest.cpp
${Project}/testing/AuditLogWriterTest.cpp
${Project}/testing/STVBallotErrorWriterTest.cpp
${Project}/testing/InputTest.cpp
${Project}/testing/PluralityVotingTest.cpp
${Project}/testing/MunicipalVotingTest.cpp
)

target_include_directories(Election
  PUBLIC ${Project}/src
)

qt_add_executable(Test
${CMAKE_SOURCE_DIR}/${TESTING}
${CMAKE_SOURCE_DIR}/${ELECTION}
)

target_link_libraries(
  Test
  PRIVATE
  Election
  GTest::gtest_main
)
add_test(NAME Test COMMAND Test)

include(GoogleTest)

gtest_discover_tests(Test)
