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
    input->chooseElectionType("Plurality");
    VotingAlgorithm* election = input->getElection();
    ASSERT_NE(election, nullptr);

    PluralityVoting* pluralityVotingElection = static_cast<PluralityVoting*> (input->getElection());
    ASSERT_NE(pluralityVotingElection, nullptr);
}

TEST_F(InputTest, InputSeats) {
    input->chooseElectionType("STV");
    input->inputSeats(5);
    EXPECT_EQ(input->getElection()->getSeats(), 5);
}

TEST_F(InputTest, LoadBallotsFromFile) {
    input->chooseElectionType("Plurality");
    std::vector<std::string> files = {"test_plurality_ballot.csv"};
    
    input->loadBallots(files);
    EXPECT_FALSE(input->getBallots().empty());
    EXPECT_FALSE(input->getCandidates().empty());
}

TEST_F(InputTest, DisplayResultsReturnsString) {
    input->chooseElectionType("Plurality");
    input->inputSeats(1);
    std::vector<std::string> files = {"test_plurality_ballot.csv"};
    input->loadBallots(files);
    input->runElection();
    std::string results = input->displayResults();
    EXPECT_FALSE(results.empty());
}