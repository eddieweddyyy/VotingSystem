// #include "gtest/gtest.h"
#include <gtest/gtest.h>
#include "../src/STVVoting.h"
#include "../src/Candidate.h"
#include "../src/Ballot.h"
#include <vector>
#include <algorithm>

class STVVotingTest : public ::testing::Test {
public:
    void SetUp() override {
        // code here will execute just before the test ensues 
        voting = nullptr;
        candidates.clear();
        ballots.clear();
    }
protected:
    STVVoting* voting;
    std::vector<Candidate*> candidates;
    std::vector<Ballot*> ballots;

    // helper function to create candidates
    void createCandidates(const std::vector<std::tuple<std::string, std::string>>& candidateInfo) {
        for (const auto& [name, party] : candidateInfo) {
            candidates.push_back(new Candidate(name, party));
        }
    }

    // helper function to create ballots from vectors of candidate choices
    void createBallots(const std::vector<std::vector<int>>& candidateIndices) {
        for (size_t i = 0; i < candidateIndices.size(); i++) {
            std::vector<Candidate*> choices {};
            choices.assign(candidates.size(), nullptr);
    
            for (size_t j = 0; j < candidateIndices[i].size(); j++) {
                if (candidateIndices[i][j] >= 0) {
                    choices[j] = candidates[candidateIndices[i][j]];
                }
            }
    
            std::vector<Candidate*> nonNullChoices {};
            for (size_t j = 0; j < choices.size(); j++) {
                if (choices[j] != nullptr) {
                    nonNullChoices.push_back(choices[j]);
                }
            }
    
            ballots.push_back(new Ballot(i + 1, nonNullChoices));
            choices.clear();
            nonNullChoices.clear();
        }
    }
};

/**
 * @brief Tests if the constructor properly initializes the object
 * 
 */
TEST_F(STVVotingTest, ConstructorTest) {
    STVVoting* voting = new STVVoting(3, 5);
    
    EXPECT_EQ(voting->getSeats(), 3);
    EXPECT_EQ(voting->getNumBallots(), 0);
    EXPECT_TRUE(voting->getWinners().empty());
    EXPECT_TRUE(voting->getEliminated().empty());
}

/**
 * @brief Tests displayResults() output for correctness and format
 * 
 */
TEST_F(STVVotingTest, DisplayResultsTest) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // Droop = 4 (9 / (2 + 1) -> 3, + 1 = 4), Since all candidates will have the same number of votes after the first distribution round, the candidate that will be eliminated
    // Since (2, Elliott) has receivedd his ballots last (highest ID), he should be eliminated, with Eddie and Shana getting elected.
    createBallots(
        {
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 0},
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("---STV Election Results---") != std::string::npos);
    EXPECT_TRUE(result.find("Total Ballots: 9") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Seats: 2") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Candidates: 3") != std::string::npos);
    
    EXPECT_TRUE(result.find("Elected Candidates:") != std::string::npos);
    EXPECT_TRUE(result.find("1. Shana of the Republican Party.") != std::string::npos);
    EXPECT_TRUE(result.find("2. Eddie of the Democrat Party") != std::string::npos);
    
    EXPECT_TRUE(result.find("Eliminated Candidates:") != std::string::npos);
    EXPECT_TRUE(result.find("1. Elliott of the Independent Party") != std::string::npos);
}

/**
 * @brief Test to ensure shuffle functions correctly
 * 
 */
TEST_F(STVVotingTest, ShuffleTest) {
    voting = new STVVoting(2, 3);

    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });

    std::vector<std::vector<int>> ballot;
    for (int i = 0; i < 1000; i++) {
        ballot.push_back({0, 1, 2});
    }
    createBallots(ballot);

    std::vector<Ballot*> shuffled = voting->shuffleBallots(ballots);
    int numsame = 0;
    for (size_t i = 0; i < shuffled.size(); i++) {
        // Since shuffleid should be set, it should never be 0
        ASSERT_TRUE(shuffled[i]->getShuffleId() != 0);

        // count number of id == shuffleid, since we can't assume shufflid will never equal id (random), 
        // but we can guess with higher probability that shuffleid will mostly not equal id
        if (shuffled[i]->getShuffleId() == shuffled[i]->getId()) {
            numsame += 1;
        }
    }

    // check that less than 1% of ballots have the same shuffleid as id
    ASSERT_TRUE(numsame < 10);
}

/**
 * @brief Tests basic calculateWinners() with one seat and a single winner
 * 
 */
TEST_F(STVVotingTest, SingleWinnerTest) {
    voting = new STVVoting(1, 3);
    
    // Create 3 candidates
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    createBallots({
        {0, 1, 2},
        {0, 1},
        {1, 0},
        {2, 1, 0},
        {2, 0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    //since droop is 3, this should go through one round, eliminate candidate 1 (Shana), redistribute her vote to 0 (Eddie), and then elect Eddie with 3 votes
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 2);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 3);
}

/**
 * @brief Tests basic calculateWinners() with multiple seats and multiple winners
 * 
 */
TEST_F(STVVotingTest, MultipleWinnersTest) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // Since droop is 4 (10 / (2 + 1) -> 3, + 1 -> 4), 2 (Elliott) should be elected in the first round, then his 5th vote will be counted for 0 (Eddie), 
    // who should also get elected. The remaining candidate (1, Shana) will be eliminated because there are only 2 seats available
    createBallots({
        {0, 1, 2},
        {1, 2, 0},
        {2, 1, 0},
        {2, 0, 1},
        {2, 0, 1},
        {0, 2, 1},
        {2, 1, 0}, // Elliott elected here
        {1, 2, 0},
        {2, 0, 1}, // vote goes to Eddie r1, 
        {0, 2, 1}}); // Eddie is elected r1, so Winners = Elliott, Eddie, Eliminated = Shana
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Elliott");
    EXPECT_EQ(winners[1]->getName(), "Eddie");
    EXPECT_EQ(eliminated[0]->getName(), "Shana");
}

/**
 * @brief Tests when number of candidates equals number of seats (all should be elected)
 * 
 */
TEST_F(STVVotingTest, SeatsEqualCandidatesTest) {
    voting = new STVVoting(3, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // droop is 3 (10/ (3 + 1) -> 2, + 1 -> 3). This should just elect everyone in order
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 0},  
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1},
        {1, 2, 0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[1]->getName(), "Shana");
    EXPECT_EQ(winners[2]->getName(), "Elliott");
}

/**
 * @brief Tests tieBreaker() is called when there is a tie for elimination based on number of ballots - tests that correct candidate is eliminated
 * 
 */
TEST_F(STVVotingTest, TieBreakerID) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // Droop = 4 (9 / (2 + 1) -> 3, + 1 = 4), Since all candidates will have the same number of votes after the first distribution round, the candidate that will be eliminated
    // Since (2, Elliott) has receivedd his ballots last (highest ID), he should be eliminated, with Eddie and Shana getting elected.
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 1},
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);
    
    // First eliminated should be 
    std::string eliminatedFirst = eliminated[0]->getName();
    EXPECT_TRUE(eliminatedFirst == "Elliott");
    
}

/**
 * @brief Tests tieBreaker() with a candidate having fewer ballots assigned to them than the others.
 * 
 */
TEST_F(STVVotingTest, NumBallotTieBreaker) {
    voting = new STVVoting(2, 4);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"},
        {"Cole", "Green"}
    });
    
    // Droop = 4 (9 / (2+1) = 3, + 1 = 4). On first pass: Eddie gets elected, 2 votes to Shana, 2 to Elliott, 1 to Cole. 
    // Cole is eliminated because of having the least amount of votes, vote goes to Eddie (on winners) -> goes to Shana
    // Shana has 3 votes, Elliott has 2, Elliott is eliminated, votes go to Shana -> Shana is elected. Winners = Eddie, Shana. Eliminated = Cole, Elliott
    createBallots({
        {0, 1, 2, 3},
        {0, 2, 1, 3},
        {0, 1, 2, 3},
        {0, 2, 1, 3},
        {1, 0, 2, 3},
        {1, 2, 0, 3},
        {2, 1, 0, 3},
        {2, 1, 0, 3},
        {3, 0, 1, 2}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 2);

    std::string winnerOne = winners[0]->getName();
    std::string winnerTwo = winners[1]->getName();
    std::string elimOne = eliminated[0]->getName();
    std::string elimTwo = eliminated[1]->getName();

    EXPECT_EQ(winnerOne, "Eddie");
    EXPECT_EQ(winnerTwo, "Shana");
    EXPECT_EQ(elimOne, "Cole");
    EXPECT_EQ(elimTwo, "Elliott");
}

/**
 * @brief Tests in case of no ballots
 * 
 */
TEST_F(STVVotingTest, EmptyBallotTest) {
    voting = new STVVoting(1, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // No ballots created; less ballots than seats
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // With no ballots (or more generally less ballots than seats), droop quota will be > than the number of ballots available (eventually), meaning not enough 
    // candidates can ever be elected to finish the election. This should be recognized, returning an empty winners/eliminated list instead of infinitely looping
    ASSERT_EQ(winners.size(), 0);
    ASSERT_EQ(eliminated.size(), 0);
}

/**
 * @brief Tests STV Election with only one candidate
 * 
 */
TEST_F(STVVotingTest, SingleCandidateTest) {
    voting = new STVVoting(1, 1);
    
    // Droop = 2 (3 / (1 + 1) -> 1, + 1 = 2)
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    createBallots({
        {0}, 
        {0}, 
        {0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_TRUE(winners[0]->getName() == "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 2); // Only 2 ballots are counted since droop = 2, third ballot is unnecessary
}

/**
 * @brief Tests when the number of seats are more than number of candidates
 * 
 */
TEST_F(STVVotingTest, MoreSeatsTest) {
    voting = new STVVoting(5, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Droop = 2 (9 / (5+1) = 1, + 1 = 2), Should elect Eddie then Shana
    createBallots({
        {0, 1},
        {0, 1},
        {0, 1},
        {1, 0},
        {1, 0},
        {1, 0},
        {1, 0},
        {1, 0},
        {0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Should elect all candidates
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_TRUE(winners[0]->getName() == "Eddie");
    EXPECT_TRUE(winners[1]->getName() == "Shana");
}

/**
 * @brief Tests if the ballots are distributed to right candidates properly
 * 
 */
TEST_F(STVVotingTest, BallotVerificationTest) {
    voting = new STVVoting(3, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // droop is 3 (10/ (3 + 1) -> 2, + 1 -> 3). This should just elect everyone in order with each candidate receiving 3 votes
    // (the last vote will not be counted, since all candidates will already be elected) 
    // (This also tests to ensure that we don't try to access a nonexistant remaining non-winning/eliminated candidate in a situation like this 
    // where no candidates are left but there are ballots remaining)
    // This also tests that no candidates are eliminated if all candidates are already winners/eliminated, since eliminateCandidate() will be called with 0 candidates remaining
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 0},
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1},
        {1, 2, 0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);  // 3 winners
    ASSERT_EQ(eliminated.size(), 0);

    EXPECT_EQ(winners[0]->getNumBallots(), 3);  // Eddie
    EXPECT_EQ(winners[1]->getNumBallots(), 3);  // Shana
    EXPECT_EQ(winners[2]->getNumBallots(), 3);  // Elliott
}

/**
 * @brief Tests when ballot has nullptr
 * 
 */
TEST_F(STVVotingTest, NullBallotTest) {
    voting = new STVVoting (1, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Droop = 3 (5 / (1 + 1) -> 2, + 1 -> 3)
    createBallots(
        {{0, 1},
        {0, 1},
        {0, 1},
        {1, 0}});
    
    // Add a ballot with no candidates
    std::vector<Candidate*> empty;
    ballots.push_back(new Ballot(5, empty));
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    //ignore empty ballot
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 1);

    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(eliminated[0]->getName(), "Shana");
}


/**
 * @brief Tests many ballots for candidates
 * 
 */
TEST_F(STVVotingTest, ManyBallotsTest) {
    voting = new STVVoting(1, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Droop = 501 (1000 / (1 + 1) = 500, + 1 = 501), So Eddie should have 501 ballots assigned by the end.
    std::vector<std::vector<int>> ballot;
    for (int i = 0; i < 600; i++) {
        ballot.push_back({0, 1});
    }
    for (int i = 0; i < 400; i++) {
        ballot.push_back({1, 0});
    }
    createBallots(ballot);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 501);

    ASSERT_EQ(eliminated.size(), 1);
    EXPECT_EQ(eliminated[0]->getName(), "Shana");
}

/**
 * @brief Tests winners are elected in correct order
 * 
 */
TEST_F(STVVotingTest, CorrectOrderTest) {
    voting = new STVVoting(3, 4);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"},
        {"Cole", "New"}
    });
    
    // Droop = 7 (25 / (3+1) = 6, + 1 = 7), So 
    // First round: Elliott elected, Cole elected (7, 7 >= 7). Cole's extra votes go to Eddie, Shana eliminated (fewest votes, 5 votes vs Eddie's 6 with Cole's extras)
    // Second round: Eddie elected with Shana's votes redistributed to him
    std::vector<std::vector<int>> ballot;
    for (int i = 0; i < 3; i++) ballot.push_back({0, 1, 2, 3});  // Eddie

    for (int i = 0; i < 7; i++) ballot.push_back({2, 0, 1, 3});  // Elliott

    for (int i = 0; i < 5; i++) ballot.push_back({1, 0, 2, 3});  // Shana

    for (int i = 0; i < 10; i++) ballot.push_back({3, 0, 1, 2}); // Cole
    
    createBallots(ballot);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);
    ASSERT_EQ(eliminated.size(), 1);

    EXPECT_EQ(winners[0]->getName(), "Elliott");
    EXPECT_EQ(winners[1]->getName(), "Cole");
    EXPECT_EQ(winners[2]->getName(), "Eddie");

    // All winners should have droop (7) ballots.
    EXPECT_EQ(winners[0]->getNumBallots(), 7);
    EXPECT_EQ(winners[1]->getNumBallots(), 7);
    EXPECT_EQ(winners[2]->getNumBallots(), 7);

    EXPECT_EQ(eliminated[0]->getName(), "Shana");
}

/**
 * @brief Tests with candidates with same parties
 * 
 */
TEST_F(STVVotingTest, SamePartyTest) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Democrat"},
        {"Elliott", "Democrat"}
    });
    
    // droop is 4 (10 / (2+1) -> 3, + 1 -> 4). This should elect 0 (Eddie), then 1 (Shana), and eliminate 2 (Elliott)
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {0, 1, 2},
        {1, 0, 2},
        {1, 2, 0},
        {1, 2, 0},
        {1, 2, 0},
        {2, 0, 1},
        {2, 1, 0}});    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);

    EXPECT_TRUE(winners[0]->getParty() == "Democrat");
    EXPECT_TRUE(winners[1]->getParty() == "Democrat");

    EXPECT_TRUE(eliminated[0]->getParty() == "Democrat");
}


/**
 * @brief Tests when no seats are available
 * 
 */
TEST_F(STVVotingTest, NoSeatTest) {
    voting = new STVVoting(0, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // regardless of ballots, all candidates should be eliminated with no seats
    createBallots({
        {0, 1},
        {0, 1},
        {0, 1},
        {0, 1},
        {1, 0},
        {1, 0},
        {1, 0},
        {1, 0},
        {0, 1},
        {1, 0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    EXPECT_EQ(winners.size(), 0);
    EXPECT_EQ(eliminated.size(), 2);
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
=======
// #include "gtest/gtest.h"
#include <gtest/gtest.h>
#include "../src/STVVoting.h"
#include "../src/Candidate.h"
#include "../src/Ballot.h"
#include <vector>
#include <algorithm>

class STVVotingTest : public ::testing::Test {
public:
    void SetUp() override {
        // code here will execute just before the test ensues 
        voting = nullptr;
    }
protected:
    STVVoting* voting;
    std::vector<Candidate*> candidates;
    std::vector<Ballot*> ballots;
    // helper function to create candidates
    void createCandidates(const std::vector<std::tuple<std::string, std::string>>& candidateInfo) {
        for (const auto& [name, party] : candidateInfo) {
            candidates.push_back(new Candidate(name, party));
        }
    }

    // helper function to create ballots from vectors of candidate choices
    void createBallots(const std::vector<std::vector<int>>& candidateIndices) {
        for (size_t i = 0; i < candidateIndices.size(); i++) {
            std::vector<Candidate*> choices;
            for (size_t j = 0; j < candidateIndices[i].size(); i++) {
                if (candidateIndices[i][j] >= 0 && candidateIndices[i][j] < static_cast<int>(candidates.size())) {
                    choices.push_back(candidates[candidateIndices[i][j]]);
                }
            }
            ballots.push_back(new Ballot(i + 1, choices));
            choices.clear();
        }
    }
};

/**
 * @brief Tests if the constructor properly initializes the object
 * 
 */
TEST_F(STVVotingTest, ConstructorTest) {
    voting = new STVVoting(3, 5);
    
    EXPECT_EQ(voting->getSeats(), 3);
    EXPECT_EQ(voting->getNumBallots(), 0);
    EXPECT_TRUE(voting->getWinners().empty());
    EXPECT_TRUE(voting->getEliminated().empty());
}

/**
 * @brief Tests displayResults() output format and content
 * 
 */
TEST_F(STVVotingTest, DisplayResultsTest) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // Droop = 4 (9 / (2 + 1) -> 3, + 1 = 4), Since all candidates will have the same number of votes after the first distribution round, the candidate that will be eliminated
    // Since (2, Elliott) has receivedd his ballots last (highest ID), he should be eliminated, with Eddie and Shana getting elected.
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 1},
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("---STV Election Results---") != std::string::npos);
    EXPECT_TRUE(result.find("Total Ballots: 9") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Seats: 2") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Candidates: 3") != std::string::npos);
    
    EXPECT_TRUE(result.find("Elected Candidates:") != std::string::npos);
    EXPECT_TRUE(result.find("1. Eddie of the Democrat Party.") != std::string::npos);
    EXPECT_TRUE(result.find("2. Shana of the Republican Party") != std::string::npos);
    
    EXPECT_TRUE(result.find("Eliminated Candidates:") != std::string::npos);
    EXPECT_TRUE(result.find("1. Elliott of the Independent Party") != std::string::npos);
}

TEST_F(STVVotingTest, ShuffleTest) {
    voting = new STVVoting(2, 3);

    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });

    std::vector<std::vector<int>> ballot;
    for (int i = 0; i < 1000; i++) {
        ballot.push_back({0, 1, 2});
    }
    createBallots(ballot);

    std::vector<Ballot*> shuffled = voting->shuffleBallots(ballots);
    int numsame = 0;
    for (size_t i = 0; i < shuffled.size(); i++) {
        // Since shuffleid should be set, it should never be 0
        ASSERT_TRUE(shuffled[i]->getShuffleId() != 0);

        // count number of id == shuffleid, since we can't assume shufflid will never equal id (random), 
        // but we can guess with higher probability that shuffleid will mostly not equal id
        if (shuffled[i]->getShuffleId() == shuffled[i]->getId()) {
            numsame += 1;
        }
    }

    // check that less than 1% of ballots have the same shuffleid as id
    ASSERT_TRUE(numsame < 10);
}

/**
 * @brief Tests basic calculateWinners() with one seat and a single winner
 * 
 */
TEST_F(STVVotingTest, SingleWinnerTest) {
    voting = new STVVoting(1, 3);
    
    // Create 3 candidates
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    createBallots({
        {0, 1, 2},
        {0, 1},
        {1, 0},
        {2, 1, 0},
        {2, 0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    //since droop is 3, this should go through one round, eliminate candidate 1 (Shana), redistribute her vote to 0 (Eddie), and then elect Eddie with 3 votes
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 2);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 3);
}

/**
 * @brief Tests basic calculateWinners() with multiple seats and multiple winners
 * 
 */
TEST_F(STVVotingTest, MultipleWinnersTest) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // Since droop is 4 (10 / (3 + 1) -> 2, + 1 -> 3), 2 (Elliott) should be elected in the first round, then his 5th vote will be counted for 0 (Eddie), 
    // who should also get elected. The remaining candidate (1, Shana) will be eliminated because there are only 2 seats available
    createBallots({
        {0, 1, 2},
        {1, 2, 0},
        {2, 1, 0},
        {2, 0, 1},
        {2, 0, 1},
        {0, 2, 1},
        {2, 1, 0},
        {1, 2, 0},
        {2, 0, 1},
        {0, 2, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[1]->getName(), "Shana");
    EXPECT_EQ(eliminated[0]->getName(), "Elliott");
}

/**
 * @brief Tests when number of candidates equals number of seats (all should be elected)
 * 
 */
TEST_F(STVVotingTest, SeatsEqualCandidatesTest) {
    voting = new STVVoting(3, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // droop is 3 (10/ (3 + 1) -> 2, + 1 -> 3). This should just elect everyone in order
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 0},
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1},
        {1, 2, 0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[1]->getName(), "Shana");
    EXPECT_EQ(winners[2]->getName(), "Elliott");
}

/**
 * @brief Tests tieBreaker() is called when there is a tie for elimination based on number of ballots - tests that correct candidate is eliminated
 * 
 */
TEST_F(STVVotingTest, TieBreakerID) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // Droop = 4 (9 / (2 + 1) -> 3, + 1 = 4), Since all candidates will have the same number of votes after the first distribution round, the candidate that will be eliminated
    // Since (2, Elliott) has receivedd his ballots last (highest ID), he should be eliminated, with Eddie and Shana getting elected.
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 1},
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);
    
    // First eliminated should be 
    std::string eliminatedFirst = eliminated[0]->getName();
    EXPECT_TRUE(eliminatedFirst == "Elliott");
    
}

/**
 * @brief Tests tieBreaker() with a candiate having fewer ballots assigned to them than the others.
 * 
 */
TEST_F(STVVotingTest, NumBallotTieBreaker) {
    voting = new STVVoting(2, 4);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"},
        {"Cole", "Green"}
    });
    
    // Droop = 4 (9 / (2+1) = 3, + 1 = 4). On first pass: Eddie gets elected, 2 votes to Shana, 2 to Elliott, 1 to Cole. 
    // Cole is eliminated because of having the least amount of votes, vote goes to Eddie (on winners) -> goes to Shana
    // Shana gets Droop, gets elected. Winners = Eddie, Shana. Eliminated = Cole, Elliott
    createBallots({
        {0, 1, 2, 3},
        {0, 2, 1, 3},
        {0, 1, 2, 3},
        {0, 2, 1, 3},
        {1, 0, 2, 3},
        {1, 2, 0, 3},
        {2, 1, 0, 3},
        {2, 1, 0, 3},
        {3, 0, 1, 2}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 2);

    std::string winnerOne = winners[0]->getName();
    std::string winnerTwo = winners[1]->getName();
    std::string elimOne = eliminated[0]->getName();
    std::string elimTwo = eliminated[1]->getName();

    EXPECT_TRUE(winnerOne == "Eddie");
    EXPECT_TRUE(winnerTwo == "Shana");
    EXPECT_TRUE(elimOne == "Cole");
    EXPECT_TRUE(elimTwo == "Elliott");
}

/**
 * @brief Tests in case of empty ballot FINISH
 * 
 */
TEST_F(STVVotingTest, EmptyBallotTest) {
    voting = new STVVoting(1, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // No ballots created; less ballots than seats
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // With no ballots (or more generally less ballots than seats), droop quota will be > than the number of ballots available (eventually), meaning not enough 
    // candidates can ever be elected to finish the election. This should be recognized, returning an empty winners/eliminated list instead of infinitely looping
    ASSERT_EQ(winners.size(), 0);
    ASSERT_EQ(eliminated.size(), 0);
}

/**
 * @brief Tests with only one candidate
 * 
 */
TEST_F(STVVotingTest, SingleCandidateTest) {
    voting = new STVVoting(1, 1);
    
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    createBallots({
        {0}, 
        {0}, 
        {0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_TRUE(winners[0]->getName() == "Eddie");
    ASSERT_EQ(winners[0]->getNumBallots(), 3);
}

/**
 * @brief Tests when the number of seats are more than number of candidates
 * 
 */
TEST_F(STVVotingTest, MoreSeatsTest) {
    voting = new STVVoting(5, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Droop = 2 (9 / (5+1) = 1, + 1 = 2), Should elect Eddie then Shana
    createBallots({
        {0, 1},
        {0, 1},
        {0, 1},
        {1, 0},
        {1, 0},
        {1, 0},
        {1, 0},
        {1, 0},
        {0, 1}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Should elect all candidates
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_TRUE(winners[0]->getName() == "Eddie");
    EXPECT_TRUE(winners[1]->getName() == "Shana");
}

/**
 * @brief Tests if the ballots are distributed to right candidates properly
 * 
 */
TEST_F(STVVotingTest, BallotVerificationTest) {
    voting = new STVVoting(3, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"}
    });
    
    // droop is 3 (10/ (3 + 1) -> 2, + 1 -> 3). This should just elect everyone in order with each candidate receiving 3 votes
    // (the last vote will not be counted, since all candidates will already be elected) 
    // (This also tests to ensure that we don't try to access a nonexistant remaining non-winning/eliminated candidate in a situation like this 
    // where no candidates are left but there are ballots remaining)
    // This also tests that no candidates are eliminated if all candidates are already winners/eliminated, since eliminateCandidate() will be called with 0 candidates remaining
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {1, 0, 2},
        {1, 0, 2},
        {1, 2, 0},
        {2, 1, 0},
        {2, 1, 0},
        {2, 0, 1},
        {1, 2, 0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);  // 3 winners
    ASSERT_EQ(eliminated.size(), 0);

    EXPECT_EQ(winners[0]->getNumBallots(), 3);  // Eddie
    EXPECT_EQ(winners[1]->getNumBallots(), 3);  // Shana
    EXPECT_EQ(winners[2]->getNumBallots(), 3);  // Elliott
}

/**
 * @brief Tests when ballot has nullptr
 * 
 */
TEST_F(STVVotingTest, NullBallotTest) {
    voting = new STVVoting (1, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots(
        {{0, 1},
        {0, 1},
        {0, 1},
        {1, 0}});
    
    // Add a ballot with no candidates
    std::vector<Candidate*> nullpointer;
    ballots.push_back(new Ballot(3, nullpointer));
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    //ignore nullptr
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 1);

    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(eliminated[0]->getName(), "Shana");
}


/**
 * @brief Tests many ballots for candidates
 * 
 */
TEST_F(STVVotingTest, ManyBallotsTest) {
    voting = new STVVoting(1, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Droop = 501 (1000 / (1 + 1) = 500, + 1 = 501), So Eddie should have 501 ballots assigned by the end.
    std::vector<std::vector<int>> ballot;
    for (int i = 0; i < 600; i++) {
        ballot.push_back({0, 1});
    }
    for (int i = 0; i < 400; i++) {
        ballot.push_back({1, 0});
    }
    createBallots(ballot);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 501);

    ASSERT_EQ(eliminated.size(), 1);
    EXPECT_EQ(eliminated[0]->getName(), "Shana");
}

/**
 * @brief Tests winners are elected in correct order
 * 
 */
TEST_F(STVVotingTest, CorrectOrderTest) {
    voting = new STVVoting(3, 4);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliott", "Independent"},
        {"Cole", "New"}
    });
    
    // Droop = 7 (25 / (3+1) = 6, + 1 = 7), So 
    // First round: Elliott elected, Cole elected (7, 10 > 7). Eddie eliminated (fewest votes)
    // Second round: Shana elected with Eddie's votes redistributed to her (skipping Eddie since he's been elected)
    // 1 vote remains unassigned
    std::vector<std::vector<int>> ballot;
    for (int i = 0; i < 3; i++) ballot.push_back({0, 1, 2, 3});  // Eddie

    for (int i = 0; i < 7; i++) ballot.push_back({2, 0, 1, 3});  // Elliott

    for (int i = 0; i < 5; i++) ballot.push_back({1, 0, 2, 3});  // Shana

    for (int i = 0; i < 10; i++) ballot.push_back({3, 0, 1, 2}); // Cole
    
    createBallots(ballot);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);
    ASSERT_EQ(eliminated.size(), 1);

    EXPECT_TRUE(winners[0]->getName() == "Elliott");
    EXPECT_TRUE(winners[1]->getName() == "Cole");
    EXPECT_TRUE(winners[2]->getName() == "Shana");

    // All winners should have droop (7) ballots.
    ASSERT_EQ(winners[0]->getNumBallots(), 7);
    ASSERT_EQ(winners[1]->getNumBallots(), 7);
    ASSERT_EQ(winners[2]->getNumBallots(), 7);

    EXPECT_TRUE(eliminated[0]->getName() == "Eddie");
}

/**
 * @brief Tests with cadidates with same parties
 * 
 */
TEST_F(STVVotingTest, SamePartyTest) {
    voting = new STVVoting(2, 3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Democrat"},
        {"Elliott", "Democrat"}
    });
    
    // droop is 4 (10 / (2+1) -> 3, + 1 -> 4). This should elect 0 (Eddie), then 1 (Shana), and eliminate 2 (Elliott)
    createBallots({
        {0, 1, 2},
        {0, 2, 1},
        {0, 1, 2},
        {0, 1, 2},
        {1, 0, 2},
        {1, 2, 0},
        {1, 2, 0},
        {1, 2, 0},
        {2, 0, 1},
        {2, 1, 0}});    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);

    EXPECT_TRUE(winners[0]->getParty() == "Democrat");
    EXPECT_TRUE(winners[1]->getParty() == "Democrat");

    EXPECT_TRUE(eliminated[0]->getParty() == "Democrat");
}


/**
 * @brief Tests when no seats are available
 * 
 */
TEST_F(STVVotingTest, NoSeatTest) {
    voting = new STVVoting(0, 2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // regardless of ballots, all candidates should be eliminated with no seats
    createBallots({
        {0, 1},
        {0, 1},
        {0, 1},
        {0, 1},
        {1, 0},
        {1, 0},
        {1, 0},
        {1, 0},
        {0, 1},
        {1, 0}});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    EXPECT_EQ(winners.size(), 0);
    EXPECT_EQ(eliminated.size(), 2);
}
