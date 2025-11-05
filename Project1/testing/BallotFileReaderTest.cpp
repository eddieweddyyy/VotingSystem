/**
 * @file BallotFileReaderTest.cpp
 * @author Cole Hansen
 * @brief Unit tests for the Ballot file class via googletest.
 */
#include "gtest/gtest.h"
#include "../src/Ballot.h"
#include "../src/Candidate.h"
#include "../src/BallotFileReader.h"

class BallotFileReaderTest : public ::testing::Test {};

/**
 * @brief Test no ballots before read
 */
TEST_F(BallotFileReaderTest, TestNoBallotsBeforeRead) {
    // Create bfr with arbitrary name.
    BallotFileReader* bfr = new BallotFileReader("nofile");
    // Get ballots.
    std::vector<Ballot*> ballots = bfr->getBallots();
    // Test no ballots.
    ASSERT_EQ(ballots.size(), 0);
}

/**
 * @brief Test no candidates before read
 */
TEST_F(BallotFileReaderTest, TestNoCandidatesBeforeRead) {
    // Create bfr with arbitrary file name.
    BallotFileReader* bfr = new BallotFileReader("nofile");
    // Get candidates.
    std::vector<Candidate*> cands = bfr->getCandidates();
    // Test no candidates.
    ASSERT_EQ(cands.size(), 0);
}

/**
 * @brief Test we get the right candidate from read
 */
TEST_F(BallotFileReaderTest, RightCandidatesRead) {
    // Create bfr with a real file.
    BallotFileReader* bfr = new BallotFileReader("test_plurality_ballot.csv");
    // Read file.
    bfr->read(0);
    // Get candidates.
    std::vector<Candidate*> cands = bfr->getCandidates();
    // Test we got the right candidate.
    ASSERT_EQ(cands[0]->getName(), "Jody");
    ASSERT_EQ(cands[0]->getParty(), "Republican");
}


/**
 * @brief Test we get the right ballot from read
 */
TEST_F(BallotFileReaderTest, RightBallotsRead) {
    // Create bfr with real file.
    BallotFileReader* bfr = new BallotFileReader("test_plurality_ballot.csv");
    // Read file.
    bfr->read(0);
    // Get ballots
    std::vector<Ballot*> ballots = bfr->getBallots();
    // Test we got the right first ballot candidate.
    ASSERT_EQ(ballots[0]->getCandidate()->getName(), "Mai");
}
