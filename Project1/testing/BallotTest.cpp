/**
 * @file BallotTest.cpp
 * @author Cole Hansen
 * @brief Unit tests for the Ballot file class via googletest.
 */
#include "gtest/gtest.h"
#include "../src/Ballot.h"
#include "../src/Candidate.h"


class BallotTest : public ::testing::Test {};


/**
 * @brief Test if Ballot::getId() returns the same id from construction.
 */
TEST_F(BallotTest, Id) {
    // Arbitrary id
    int ballotId = 1234;
    std::vector <Candidate*> ballotCandidates {};

    // Create ballot
    Ballot* ballot = new Ballot(ballotId, ballotCandidates);

    // Test that Ballot has the correct id.
    ASSERT_EQ(ballot->getId(), ballotId);
}


/**
 * @brief Test if Ballot::getShuffleId() updates after calling Ballot::setShuffleId()
 */
TEST_F(BallotTest, ShuffleId) {
    // Arbitrary shuffle id
    int testingShuffleId = 1234;

    // Create a ballot
    Ballot* ballot = new Ballot(1, std::vector<Candidate*> {});

    // Set the shuffleId
    ballot->setShuffleId(testingShuffleId);

    // Test that shuffleId is updated
    ASSERT_EQ(ballot->getShuffleId(), testingShuffleId);
}


/**
 * @brief Test if Ballot::getCandidate() returns a nullptr when having no Candidates.
 */
TEST_F(BallotTest, GetCandidateReturnsNullPtr) {
    // Create a ballot with no candidates.
    Ballot* ballot = new Ballot(1, std::vector<Candidate*> {});

    // Test that nullptr is returned.
    EXPECT_EQ(ballot->getCandidate(), nullptr);
}

/**
 * @brief Test if Ballot::getCandidate() returns the correct Candidate.
 * This is determined by the Candidate's order within the vector supplied at Ballot construction.
 */
TEST_F(BallotTest, GetCandidateReturnsCorrectCandidate) {
    // Ballot constructor args with a two-member Candidates vector.
    int ballotId = 1234;
    std::vector<Candidate*> ballotCandidates = {
        new Candidate("Name1", "Party1"),
        new Candidate("Name2", "Party2"),
    };

    // Create the ballot.
    Ballot* ballot = new Ballot(ballotId, ballotCandidates);

    // Test that we get the candidate at index 0.
    ASSERT_EQ(ballot->getCandidate(), ballotCandidates[0]);
}

/**
 * @brief Test if Ballot::popCandidate() returns a nullptr when having no Candidates.
 */
TEST_F(BallotTest, PopCandidateReturnsNullPtr) {
    Ballot* ballot = new Ballot(1, std::vector<Candidate*> {});
    EXPECT_EQ(ballot->popCandidate(), nullptr);
}

/**
 * @brief Test if Ballot:popCandidate() actually removes a Candidate.
 */
TEST_F(BallotTest, PopCandidateActuallyPops) {
    // Ballot constructor args with a single-member Candidates vector.
    int ballotId = 1234;
    std::vector<Candidate*> ballotCandidates = {
        new Candidate("Name1", "Party1"),
    };

    // Create the ballot.
    Ballot* ballot = new Ballot(ballotId, ballotCandidates);

    // Pop a candidate
    Candidate* removed = ballot->popCandidate();

    // Test that we removed the correct Candidate.
    ASSERT_EQ(removed, ballotCandidates[0]);

    // Test that the ballot has no more Candidates.
    ASSERT_EQ(ballot->popCandidate(), nullptr);
}


/**
 * @brief Test if Ballot:popCandidate() removes the Candidates in the order they were supplied from construction.
 */
TEST_F(BallotTest, PopCandidateCorrectOrder) {
    // Ballot constructor args with a three-member Candidates vector.
    int ballotId = 1234;
    std::vector<Candidate*> ballotCandidates = {
        new Candidate("Name1", "Party1"),
        new Candidate("Name2", "Party2"),
        new Candidate("Name3", "Party3"),
    };

    // Create the ballot.
    Ballot* ballot = new Ballot(ballotId, ballotCandidates);

    // Test that we removed each Candidate in the correct order.
    for (int i = 0; i < ballotCandidates.size(); i++) {
        ASSERT_EQ(ballot->popCandidate(), ballotCandidates[i]);
    }

    // Test that there are no more remaining Candidates to pop.
    ASSERT_EQ(ballot->popCandidate(), nullptr);
}


int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
