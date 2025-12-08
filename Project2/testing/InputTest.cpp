#include "gtest/gtest.h"
#include "../src/Input.h"
#include <vector>
#include <algorithm>

class InputTest : public ::testing::Test {
protected:
    Input* input;
    void SetUp() override {
        input = new Input();
    }
    void TearDown() override{
        delete input;
    }
};

TEST_F(InputTest, ChooseElectionTypeSTV) {
    input->chooseElectionType("STV");
    VotingAlgorithm* election = input->getElection();
    ASSERT_NE(election, nullptr);

    STVVoting* stvVotingElection = static_cast<STVVoting*> (input->getElection());
    ASSERT_NE(stvVotingElection, nullptr);
}

TEST_F(InputTest, ChooseElectionTypePlurality) {
    input->chooseElectionType("PV");
    VotingAlgorithm* election = input->getElection();
    ASSERT_NE(election, nullptr);

    PluralityVoting* pluralityVotingElection = static_cast<PluralityVoting*> (input->getElection());
    ASSERT_NE(pluralityVotingElection, nullptr);
}


TEST_F(InputTest, ChooseElectionTypeMV) {
    input->chooseElectionType("MV");
    VotingAlgorithm* election = input->getElection();
    ASSERT_NE(election, nullptr);

    MunicipalVoting* mvVotingElection = static_cast<MunicipalVoting*> (input->getElection());
    ASSERT_NE(mvVotingElection, nullptr);
}

TEST_F(InputTest, InputSeats) {
    input->inputSeats(5);
    input->chooseElectionType("STV");
    EXPECT_EQ(input->getElection()->getSeats(), 5);
}

TEST_F(InputTest, LoadBallotsFromFile) {
    std::vector<std::string> files = {"test_plurality_ballot.csv"};
    
    input->loadBallots(files);
    input->chooseElectionType("PV");
    EXPECT_FALSE(input->getBallots().empty());
    EXPECT_FALSE(input->getCandidates().empty());
}

TEST_F(InputTest, DisplayResultsReturnsStringPlurality) {
    input->inputSeats(1);
    std::vector<std::string> files = {"test_plurality_ballot.csv"};
    input->loadBallots(files);
    input->chooseElectionType("PV");

    input->runElection();
    std::string results = input->displayResults();
    EXPECT_FALSE(results.empty());
}

TEST_F(InputTest, DisplayResultsReturnsStringSTV) {
    input->inputSeats(1);
    std::vector<std::string> files = {"test_stv_ballot.csv"};
    input->loadBallots(files);
    input->chooseElectionType("STV");

    input->runElection();
    std::string results = input->displayResults();
    EXPECT_FALSE(results.empty());
}

TEST_F(InputTest, DisplayResultsReturnsStringMV) {
    input->inputSeats(1);
    std::vector<std::string> files = {"test_mv_ballot.csv"};
    input->loadBallots(files);
    input->chooseElectionType("MV");

    input->runElection();
    std::string results = input->displayResults();
    EXPECT_FALSE(results.empty());
}