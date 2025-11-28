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
 * @brief Test we get the correct election type strings from ballot files on line 1.
 * 
 * Uses test files:
 * bfr_header_test_mv_3.csv     (MV, 3 seats)
 * bfr_header_test_stv_2.csv    (STV, 2 seats)
 * bfr_header_test_pv_1.csv     (PV, 1 seat)
 */
TEST_F(BallotFileReaderTest, HeaderElectionType) {
    // Create readers for each election type.
    BallotFileReader* mv = new BallotFileReader("bfr_header_test_mv_3.csv");
    BallotFileReader* stv = new BallotFileReader("bfr_header_test_stv_2.csv");
    BallotFileReader* pv = new BallotFileReader("bfr_header_test_pv_1.csv");
    // Read in each election type.
    mv->read(0);
    stv->read(0);
    pv->read(0);
    // Check we have the correct election types.
    ASSERT_EQ(mv->getElectionType(), "MV");
    ASSERT_EQ(stv->getElectionType(), "STV");
    ASSERT_EQ(pv->getElectionType(), "PV");
}

/**
 * @brief Test we get the correct number of seats from ballot files on line 2.
 * 
 * Uses test files:
 * bfr_header_test_mv_3.csv     (MV, 3 seats)
 * bfr_header_test_stv_2.csv    (STV, 2 seats)
 * bfr_header_test_pv_1.csv     (PV, 1 seat)
 */
TEST_F(BallotFileReaderTest, HeaderNumSeats) {
    // Create readers for files with 3, 2, 1 seats, respectively.
    BallotFileReader* seats3 = new BallotFileReader("bfr_header_test_mv_3.csv");
    BallotFileReader* seats2 = new BallotFileReader("bfr_header_test_stv_2.csv");
    BallotFileReader* seats1 = new BallotFileReader("bfr_header_test_pv_1.csv");
    // Read in each file.
    seats3->read(0);
    seats2->read(0);
    seats1->read(0);
    // Check we have the correct number of seats.
    ASSERT_EQ(seats3->getNumSeats(), 3);
    ASSERT_EQ(seats2->getNumSeats(), 2);
    ASSERT_EQ(seats1->getNumSeats(), 1);
}

/**
 * @brief Test no ballots before read
 * 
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
 * 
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
 * 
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
 * 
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

/**
 * @brief Test the invalid ballots are recognizzed in read
 * 
 */
TEST_F(BallotFileReaderTest, STVSixtyPercentTest) {
    // Create bfr with real file.
    BallotFileReader* bfr = new BallotFileReader("stv_sixtypercent_test_1.csv");
    // Read file.
    bfr->read(0);
    // Get ballots
    std::vector<Ballot*> ballots = bfr->getBallots();
    std::vector<Ballot*> invalidBallots = bfr->getInvalidBallots();
    // for (Ballot* currb : ballots) {
    //     std::cout << "Bal: " + currb->getCandidate()->getName() + "\n";
    // }
    // for (Ballot* currb : invalidBallots) {
    //     std::cout << "InvBal: " + currb->getCandidate()->getName() + "\n";
    // }

    // Test the correct number of ballots are recognized as invalid
    ASSERT_EQ(ballots.size(), 7);
    ASSERT_EQ(invalidBallots.size(), 13);

    // Test we got the right first ballot candidate.
    ASSERT_EQ(ballots[0]->getCandidate()->getName(), "Shana");
    ASSERT_EQ(invalidBallots[0]->getCandidate()->getName(), "Mai");
}

/**
 * @brief Test the invalid ballots are recognizzed in read
 * 
 */
TEST_F(BallotFileReaderTest, SimpleSixtyPercentTest) {
    // Create bfr with real file.
    BallotFileReader* bfr = new BallotFileReader("stv_sixtypercent_test_2.csv");
    // Read file.
    bfr->read(0);
    // Get ballots
    std::vector<Ballot*> ballots = bfr->getBallots();
    std::vector<Ballot*> invalidBallots = bfr->getInvalidBallots();
    // for (Ballot* currb : ballots) {
    //     std::cout << "Bal: " + currb->getCandidate()->getName() + "\n";
    // }
    // for (Ballot* currb : invalidBallots) {
    //     std::cout << "InvBal: " + currb->getCandidate()->getName() + "\n";
    // }

    // Test the correct number of ballots are recognized as invalid
    ASSERT_EQ(ballots.size(), 1);
    ASSERT_EQ(invalidBallots.size(), 1);

    // Test we got the right first ballot candidate.
    ASSERT_EQ(ballots[0]->getCandidate()->getName(), "Shana");
    ASSERT_EQ(invalidBallots[0]->getCandidate()->getName(), "Joe");
}

// Main for individual file testing
// g++ BallotFileReaderTest.cpp ../src/Ballot.cpp ../src/Candidate.cpp ../src/BallotFileReader.cpp -lgtest -g -o bfr; ./bfr; rm bfr
int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
