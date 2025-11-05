/**
 * @file CandidateTest.cpp
 * @author Cole Hansen
 * @brief Unit tests for the Ballot file class via googletest.
 */
#include "gtest/gtest.h"
#include "../src/Ballot.h"
#include "../src/Candidate.h"

class CandidateTest : public ::testing::Test {};

/**
 * @brief Check if we get the right constructor args
 */
TEST_F(CandidateTest, Constructor) {
    Candidate* cand = new Candidate("Eddie", "New socialist");
    ASSERT_EQ(cand->getName(), "Eddie");
    ASSERT_EQ(cand->getParty(), "New socialist");
}

/**
 * @brief Test if add ballot increases size
 */
TEST_F(CandidateTest, AddBallot) {
    // Arbitrary ballot/candidate args
    std::vector<Candidate*> ballotCandidates = {
        new Candidate("Zohran", "Socialist"),
        new Candidate("Em", "New Socialist"),
    };
    // Create Candidate
    Candidate* cand = new Candidate(ballotCandidates[0]->getName(), ballotCandidates[1]->getParty());
    // Create Ballot
    Ballot* ballot = new Ballot(1, ballotCandidates);
    // Add ballot to candidate
    cand->addBallot(ballot);
    // Remove ballots and test if the vector is the same size.
    std::vector<Ballot*> removed = cand->removeBallots();
    ASSERT_EQ(removed.size(), ballotCandidates.size());
    ASSERT_EQ(cand->getBallots().size(), 0);
}

/**
 * @brief Test if getnumballots changes
 */
TEST_F(CandidateTest, GetNumBallots) {
    // Arbitrary ballot/candidate args
    std::vector<Candidate*> ballotCandidates = {
        new Candidate("Zohran", "Socialist"),
        new Candidate("Em", "New Socialist"),
    };
    // Create Candidate
    Candidate* cand = new Candidate(ballotCandidates[0]->getName(), ballotCandidates[1]->getParty());
    // Create Ballot
    Ballot* ballot = new Ballot(1, ballotCandidates);
    // Test ballots is 0
    ASSERT_EQ(cand->getNumBallots(), 0);
    // Add a ballot
    cand->addBallot(ballot);
    // Test ballots is 1
    ASSERT_EQ(cand->getNumBallots(), 1);
    // Remove ballots
    cand->removeBallots();
    // Test ballots is 0
    ASSERT_EQ(cand->getNumBallots(), 0);
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
