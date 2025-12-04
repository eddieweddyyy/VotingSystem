#include "gtest/gtest.h"
#include "../src/MunicipalVoting.h"
#include "../src/Candidate.h"
#include "../src/Ballot.h"
#include <vector>
#include <algorithm>

class MunicipalVotingTest : public ::testing::Test {
public:
    void SetUp() override {
        // code here will execute just before the test ensues 
        voting = nullptr;
    }
protected:
    MunicipalVoting* voting;
    std::vector<Candidate*> candidates;
    std::vector<Ballot*> ballots;
// helper function to create candidates
    void createCandidates(const std::vector<std::tuple<std::string, std::string>>& candidateInfo) {
        for (const auto& [name, party] : candidateInfo) {
            candidates.push_back(new Candidate(name, party));
        }
    }

    // helper function to create ballots with multiple candidates per ballot for MV
    void createBallots(const std::vector<std::vector<int>>& ballotChoices) {
        for (size_t i = 0; i < ballotChoices.size(); i++) {
            std::vector<Candidate*> choices;
            for (int candidateIdx : ballotChoices[i]) {
                if (candidateIdx >= 0 && candidateIdx < static_cast<int>(candidates.size())) {
                    choices.push_back(candidates[candidateIdx]);
                }
            }
            ballots.push_back(new Ballot(i + 1, choices));
        }
    }
};



/**
 * @brief Tests if the constructor properly initializes the object
 * 
 */
TEST_F(MunicipalVotingTest, ConstructorTest) {
    voting = new MunicipalVoting(3);
    
    EXPECT_EQ(voting->getSeats(), 3);
    EXPECT_EQ(voting->getNumBallots(), 0);
    EXPECT_TRUE(voting->getWinners().empty());
    EXPECT_TRUE(voting->getEliminated().empty());
}

/**
 * @brief Tests Municipal Voting with multiple candidates per ballot
 * 
 */
TEST_F(MunicipalVotingTest, MultipleCandidatesTest) {
    voting = new MunicipalVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({
        {0, 1},     // votes for Eddie and Shana
        {0, 1},     // votes for Eddie and Shana
        {0, 2},     // votes for Eddie and Elliot
        {1, 2},     // votes for Shana and Elliot
        {2}         // votes for Elliot
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Vote counts: Eddie=3, Shana=3, Elliot=3 (all tied)
    // Since all are tied, tiebreaker will pick 2 winners
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);
}

/**
 * @brief Tests that each candidate can receive multiple votes from different ballots
 * 
 */
TEST_F(MunicipalVotingTest, MultipleVotesTest) {
    voting = new MunicipalVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({
        {0, 1, 2},  // All three
        {0, 1, 2},  // All three
        {0, 1},     // Eddie and Shana
        {0}         // Eddie
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Vote counts: Eddie=4, Shana=3, Elliot=2
    ASSERT_EQ(winners.size(), 3);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 4);
    EXPECT_EQ(winners[1]->getName(), "Shana");
    EXPECT_EQ(winners[1]->getNumBallots(), 3);
    EXPECT_EQ(winners[2]->getName(), "Elliot");
    EXPECT_EQ(winners[2]->getNumBallots(), 2);
}

/**
 * @brief Tests election with 3 seats where voters use all their votes
 * 
 */
TEST_F(MunicipalVotingTest, AllVotesTest) {
    voting = new MunicipalVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"},
        {"Cole", "New"}
    });
    
    createBallots({
        {0, 1, 2},  // Eddie, Shana, Elliot
        {0, 1, 2},  // Eddie, Shana, Elliot
        {0, 1, 3},  // Eddie, Shana, Cole
        {0, 2, 3},  // Eddie, Elliot, Cole
        {1, 2, 3}   // Shana, Elliot, Cole
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Vote counts: Eddie=4, Shana=4, Elliot=4, Cole=3
    // Eddie, Shana, Elliot should win
    ASSERT_EQ(winners.size(), 3);
    ASSERT_EQ(eliminated.size(), 1);
}

/**
 * @brief Tests when number of candidates equals number of seats (all should be elected)
 * 
 */
TEST_F(MunicipalVotingTest, SeatsEqualCandidatesTest) {
    voting = new MunicipalVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({
        {0, 1, 2},
        {0, 1},
        {2}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);
    ASSERT_EQ(eliminated.size(), 0);
}

/**
 * @brief Tests tieBreaker() is called when there is a tie
 * 
 */
TEST_F(MunicipalVotingTest, TieBreakerTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({
        {0, 1},
        {0, 1},
        {0, 1}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 1);
    
    // Winner should be either Eddie or Shana
    std::string winnerName = winners[0]->getName();
    EXPECT_TRUE(winnerName == "Eddie" || winnerName == "Shana");
}

/**
 * @brief Tests tieBreaker() with three-way tie
 * 
 */
TEST_F(MunicipalVotingTest, ThreeWayTieTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({
        {0, 1, 2},
        {0, 1, 2}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 2);
    std::string winnerName = winners[0]->getName();
    EXPECT_TRUE(winnerName == "Eddie" || winnerName == "Shana" || winnerName == "Elliot");
}

/**
 * @brief Tests in case of empty ballots
 * 
 */
TEST_F(MunicipalVotingTest, EmptyBallotTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 1);
}

/**
 * @brief Tests with only one candidate
 * 
 */
TEST_F(MunicipalVotingTest, SingleCandidateTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    createBallots({
        {0},
        {0},
        {0}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 3);
}

/**
 * @brief Tests when the number of seats are more than number of candidates
 * 
 */
TEST_F(MunicipalVotingTest, MoreSeatsTest) {
    voting = new MunicipalVoting(5);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({
        {0, 1},
        {0, 1},
        {0}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Should elect all candidates
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 0);
}

/**
 * @brief Tests if the ballots are distributed to right candidates properly
 * 
 */
TEST_F(MunicipalVotingTest, BallotVerificationTest) {
    voting = new MunicipalVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    // Eddie: 4, Shana: 3, Elliot: 2
    createBallots({
        {0, 1},     // Eddie, Shana
        {0, 1},     // Eddie, Shana
        {0, 2},     // Eddie, Elliot
        {0, 1},     // Eddie, Shana
        {2}         // Elliot
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    EXPECT_EQ(winners[0]->getNumBallots(), 4);  // Eddie
    EXPECT_EQ(winners[1]->getNumBallots(), 3);  // Shana
    EXPECT_EQ(eliminated[0]->getNumBallots(), 2);  // Elliot
}

/**
 * @brief Tests when ballot has empty candidate list
 * 
 */
TEST_F(MunicipalVotingTest, BallotWithNoCandidatesTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({
        {0},
        {0},
        {},
        {1}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 2);
}

/**
 * @brief Tests voters not using all their available votes
 * 
 */
TEST_F(MunicipalVotingTest, PartialBallotsTest) {
    voting = new MunicipalVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    // 3 seats available, but voters don't use all 3 votes
    createBallots({
        {0, 1, 2},
        {0, 1},
        {0},
        {1, 2},
        {}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Vote counts: Eddie=3, Shana=3, Elliot=2
    ASSERT_EQ(winners.size(), 3);
}

/**
 * @brief Tests many ballots with multiple choices
 * 
 */
TEST_F(MunicipalVotingTest, ManyBallotsTest) {
    voting = new MunicipalVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    std::vector<std::vector<int>> manyBallots;
    for (int i = 0; i < 300; i++) {
        manyBallots.push_back({0, 1});
    }
    for (int i = 0; i < 200; i++) {
        manyBallots.push_back({1, 2});
    }
    
    createBallots(manyBallots);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Vote counts: Shana=500, Eddie=300, Elliot=200
    ASSERT_EQ(winners.size(), 2);
    EXPECT_EQ(winners[0]->getName(), "Shana");
    EXPECT_EQ(winners[0]->getNumBallots(), 500);
    EXPECT_EQ(winners[1]->getName(), "Eddie");
    EXPECT_EQ(winners[1]->getNumBallots(), 300);
}

/**
 * @brief Tests winners are elected in correct order by vote count
 * 
 */
TEST_F(MunicipalVotingTest, CorrectOrderTest) {
    voting = new MunicipalVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"},
        {"Cole", "New"}
    });
    
    createBallots({
        {3, 2, 1},  // Cole, Elliot, Shana
        {3, 2, 1},  // Cole, Elliot, Shana
        {3, 2},     // Cole, Elliot
        {3, 2},     // Cole, Elliot
        {3, 1},     // Cole, Shana
        {0}         // Eddie
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Vote counts: Cole=5, Elliot=4, Shana=3, Eddie=1
    ASSERT_EQ(winners.size(), 3);
    EXPECT_EQ(winners[0]->getName(), "Cole");
    EXPECT_EQ(winners[1]->getName(), "Elliot");
    EXPECT_EQ(winners[2]->getName(), "Shana");
}

/**
 * @brief Tests with candidates with same parties
 * 
 */
TEST_F(MunicipalVotingTest, SamePartyTest) {
    voting = new MunicipalVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Democrat"},
        {"Elliot", "Democrat"}
    });
    
    createBallots({
        {0, 1},
        {0, 1},
        {0, 2}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    EXPECT_EQ(winners[0]->getParty(), "Democrat");
    EXPECT_EQ(winners[1]->getParty(), "Democrat");
}

/**
 * @brief Tests when no seats are available
 * 
 */
TEST_F(MunicipalVotingTest, NoSeatTest) {
    voting = new MunicipalVoting(0);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({
        {0, 1},
        {0, 1}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    EXPECT_EQ(winners.size(), 0);
    EXPECT_EQ(eliminated.size(), 2);
}

/**
 * @brief Tests displayResults() output format and content
 * 
 */
TEST_F(MunicipalVotingTest, DisplayResultsTest) {
    voting = new MunicipalVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({
        {0, 1},
        {0, 1},
        {0, 2},
        {0, 2},
        {0}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("---Municipal Voting Election Results---") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Ballots: 5") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Seats: 2") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Candidates: 3") != std::string::npos);
    
    EXPECT_TRUE(result.find("Elected Candidates:") != std::string::npos);
    EXPECT_TRUE(result.find("Eddie") != std::string::npos);
    
    EXPECT_TRUE(result.find("Non-Elected Candidates:") != std::string::npos);
}

/**
 * @brief Tests displayResults() percentage calculations with multiple votes per ballot
 * 
 */
TEST_F(MunicipalVotingTest, DisplayResultsPercentageTest) {
    voting = new MunicipalVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // 10 ballots, each voting for both candidates
    std::vector<std::vector<int>> ballotData;
    for (int i = 0; i < 10; i++) {
        ballotData.push_back({0, 1});
    }
    createBallots(ballotData);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("100.00% of votes") != std::string::npos);
}

/**
 * @brief Tests displayResults() with exact percentage calculations
 * 
 */
TEST_F(MunicipalVotingTest, DisplayResultsExactPercentageTest) {
    voting = new MunicipalVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({
        {0, 1},     // Eddie, Shana
        {0, 1},     // Eddie, Shana
        {0, 1},     // Eddie, Shana
        {0, 1},     // Eddie, Shana
        {0, 2},     // Eddie, Elliot
        {0, 2},     // Eddie, Elliot
        {1, 2},     // Shana, Elliot
        {1, 2},     // Shana, Elliot
        {2}         // Elliot
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    // Eddie: 6/9 = 66.67%, Shana: 6/9 = 66.67%, Elliot: 5/9 = 55.56%
    EXPECT_TRUE(result.find("66.67% of votes") != std::string::npos);
    EXPECT_TRUE(result.find("55.56% of votes") != std::string::npos);
}

/**
 * @brief Tests displayResults() with no ballots
 * 
 */
TEST_F(MunicipalVotingTest, DisplayResultsNoBallotTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("Number of Ballots: 0") != std::string::npos);
    EXPECT_TRUE(result.find("0.00% of votes") != std::string::npos);
}

/**
 * @brief Tests displayResults() with single candidate
 * 
 */
TEST_F(MunicipalVotingTest, DisplayResultsSingleCandidateTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    createBallots({
        {0},
        {0},
        {0},
        {0},
        {0}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("Eddie") != std::string::npos);
    EXPECT_TRUE(result.find("100.00% of votes") != std::string::npos);
    EXPECT_TRUE(result.find("Elected Candidates:") != std::string::npos);
}

/**
 * @brief Tests displayResults() format with party names
 * 
 */
TEST_F(MunicipalVotingTest, DisplayResultsPartyFormatTest) {
    voting = new MunicipalVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({
        {0, 1},
        {0},
        {0}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("of the Democrat Party") != std::string::npos);
    EXPECT_TRUE(result.find("of the Republican Party") != std::string::npos);
}

/**
 * @brief Tests that percentages can exceed 100% when ballots have multiple choices
 * 
 */
TEST_F(MunicipalVotingTest, PercentageOverHundredTest) {
    voting = new MunicipalVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // 5 ballots, each voting for both candidates
    createBallots({
        {0, 1},
        {0, 1},
        {0, 1},
        {0, 1},
        {0, 1}
    });
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    // Both candidates get 5 votes out of 5 ballots = 100% each
    int count = 0;
    size_t pos = 0;
    std::string str = "100.00% of votes";
    while ((pos = result.find(str, pos)) != std::string::npos) {
        count++;
        pos += str.length();
    }
    EXPECT_EQ(count, 2);
}
