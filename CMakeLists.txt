cmake_minimum_required(VERSION 3.14)
project(repo-Team5)

# GoogleTest requires at least C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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
)

target_include_directories(Election
  PUBLIC Project1/src
)

add_executable(
  PluralityVotingTest
  Project1/testing/PluralityVotingTest.cpp
<<<<<<< Updated upstream
  #AuditLogWriterTest
  #Project1/testing/AuditLogWriterTest.cpp
)
target_link_libraries(
  PluralityVotingTest
  #AuditLogWriterTest
=======
  AuditLogWriterTest
  Project1/testing/AuditLogWriterTest.cpp
)
target_link_libraries(
  PluralityVotingTest
  AuditLogWriterTest
>>>>>>> Stashed changes
  PRIVATE
  Election
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(PluralityVotingTest)
<<<<<<< Updated upstream
#gtest_discover_tests(AuditLogWriterTest)
=======
gtest_discover_tests(AuditLogWriterTest)
>>>>>>> Stashed changes
