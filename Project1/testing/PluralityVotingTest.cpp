#include "gtest/gtest.h"
#include "../src/PluralityVoting.h"
#include "../src/Candidate.h"
#include "../src/Ballot.h"
#include <vector>
#include <algorithm>

class PluralityVotingTest : public ::testing::Test {
public:
    void SetUp() override {
        // code here will execute just before the test ensues 
        voting = nullptr;
    }
protected:
    PluralityVoting* voting;
    std::vector<Candidate*> candidates;
    std::vector<Ballot*> ballots;
// helper function to create candidates
    void createCandidates(const std::vector<std::tuple<std::string, std::string>>& candidateInfo) {
        for (const auto& [name, party] : candidateInfo) {
            candidates.push_back(new Candidate(name, party));
        }
    }

    // helper function to create ballots with first choice candidates

    void createBallots(const std::vector<int>& candidateIndices) {
        for (size_t i = 0; i < candidateIndices.size(); i++) {
            std::vector<Candidate*> choices;
            if (candidateIndices[i] >= 0 && candidateIndices[i] < static_cast<int>(candidates.size())) {
                choices.push_back(candidates[candidateIndices[i]]);
            }
            ballots.push_back(new Ballot(i + 1, choices));
        }
    }
};

/**
 * @brief Tests if the constructor properly initializes the object
 * 
 */
TEST_F(PluralityVotingTest, ConstructorTest) {
    voting = new PluralityVoting(3);
    
    EXPECT_EQ(voting->getSeats(), 3);
    EXPECT_EQ(voting->getNumBallots(), 0);
    EXPECT_TRUE(voting->getWinners().empty());
    EXPECT_TRUE(voting->getEliminated().empty());
}

/**
 * @brief Tests basic calculateWinners() with one seat and a single winner
 * 
 */
TEST_F(PluralityVotingTest, SingleWinnerTest) {
    voting = new PluralityVoting(1);
    
    // Create 3 candidates
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    // Eddie gets 5 votes, Shana gets 3, Elliot gets 2
    createBallots({0, 0, 0, 0, 0, 1, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 2);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 5);
}

/**
 * @brief Tests basic calculateWinners() with multiple seats and multiple winners
 * 
 */
TEST_F(PluralityVotingTest, MultipleWinnersTest) {
    voting = new PluralityVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    // Eddie: 6, Shana: 4, Elliot: 2
    createBallots({0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[1]->getName(), "Shana");
    EXPECT_EQ(eliminated[0]->getName(), "Elliot");
}

/**
 * @brief Tests when number of candidates equals number of seats (all should be elected)
 * 
 */
TEST_F(PluralityVotingTest, SeatsEqualCandidatesTest) {
    voting = new PluralityVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({0, 0, 0, 1, 1, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);
    ASSERT_EQ(eliminated.size(), 0);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[1]->getName(), "Shana");
    EXPECT_EQ(winners[2]->getName(), "Elliot");
}

/**
 * @brief Tests tieBreaker() is called when there is a tie - check if it returns one of the tied candidates
 * 
 */
TEST_F(PluralityVotingTest, TieBreakerTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Both candidates get 3 votes each
    createBallots({0, 0, 0, 1, 1, 1});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 1);
    
    // Winner should be either Eddie or Shana
    std::string winnerName = winners[0]->getName();
    EXPECT_TRUE(winnerName == "Eddie" || winnerName == "Shana");
}

/**
 * @brief Tests tieBreaker() with only candidates that have multiple ties
 * 
 */
TEST_F(PluralityVotingTest, OnlyMultipleTieTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    // All candidates get 2 votes each
    createBallots({0, 0, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 2);
    std::string winnerName = winners[0]->getName();
    EXPECT_TRUE(winnerName == "Eddie" || winnerName == "Shana" || winnerName == "Elliot");
}

/**
 * @brief Tests tieBreaker() with candidates that have multiple ties and candidates not tied
 * 
 */
TEST_F(PluralityVotingTest, MultipleTieTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"},
        {"Cole", "New"}
    });
    
    createBallots({0, 0, 1, 1, 2, 2, 3});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 3);
    std::string winnerName = winners[0]->getName();
    EXPECT_TRUE(winnerName == "Eddie" || winnerName == "Shana" || winnerName == "Elliot");
}


/**
 * @brief Tests in case of empty ballot
 * 
 */
TEST_F(PluralityVotingTest, EmptyBallotTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // No ballots created
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // With no ballots, all candidates should have 0 votes
    // TieBreaker() has been called and randomly assign the winner
    ASSERT_EQ(winners.size(), 1);
    ASSERT_EQ(eliminated.size(), 1);
}

/**
 * @brief Tests with only one candidate
 * 
 */
TEST_F(PluralityVotingTest, SingleCandidateTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    createBallots({0, 0, 0});
    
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
TEST_F(PluralityVotingTest, MoreSeatsTest) {
    voting = new PluralityVoting(5);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 0, 1, 1});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    // Should elect all candidates
    ASSERT_EQ(winners.size(), 2);
    ASSERT_EQ(eliminated.size(), 0);
}

/**
 * @brief Tests if the ballots are distributed to right candidates properly
 * 
 */
TEST_F(PluralityVotingTest, BallotVerificationTest) {
    voting = new PluralityVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    // Eddie: 4, Shana: 3, Elliot: 2
    createBallots({0, 0, 0, 0, 1, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    EXPECT_EQ(winners[0]->getNumBallots(), 4);  // Eddie
    EXPECT_EQ(winners[1]->getNumBallots(), 3);  // Shana
    EXPECT_EQ(eliminated[0]->getNumBallots(), 2);  // Elliot
}

/**
 * @brief Tests when ballot has nullptr
 * 
 */
TEST_F(PluralityVotingTest, NullBallotTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 1});
    
    // Add a ballot with no candidates
    std::vector<Candidate*> nullpointer;
    ballots.push_back(new Ballot(3, nullpointer));
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    //ignore nullptr
    ASSERT_EQ(winners.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
}


/**
 * @brief Tests many ballots for candidates
 * 
 */
TEST_F(PluralityVotingTest, ManyBallotsTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    std::vector<int> ballot;
    for (int i = 0; i < 600; i++) {
        ballot.push_back(0);
    }
    for (int i = 0; i < 400; i++) {
        ballot.push_back(1);
    }
    createBallots(ballot);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 1);
    EXPECT_EQ(winners[0]->getName(), "Eddie");
    EXPECT_EQ(winners[0]->getNumBallots(), 600);
}

/**
 * @brief Tests winners are elected in correct order
 * 
 */
TEST_F(PluralityVotingTest, CorrectOrderTest) {
    voting = new PluralityVoting(3);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"},
        {"Cole", "New"}
    });
    
    // Cole: 10, Elliot: 7, Shana: 5, Eddie: 3
    std::vector<int> ballot;
    for (int i = 0; i < 3; i++) ballot.push_back(0);  // Eddie
    for (int i = 0; i < 7; i++) ballot.push_back(2);  // Elliot
    for (int i = 0; i < 5; i++) ballot.push_back(1);  // Shana
    for (int i = 0; i < 10; i++) ballot.push_back(3); // Cole
    
    createBallots(ballot);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 3);
    EXPECT_EQ(winners[0]->getName(), "Cole");
    EXPECT_EQ(winners[1]->getName(), "Elliot");
    EXPECT_EQ(winners[2]->getName(), "Shana");
}

/**
 * @brief Tests with cadidates with same parties
 * 
 */
TEST_F(PluralityVotingTest, SamePartyTest) {
    voting = new PluralityVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Democrat"},
        {"Elliot", "Democrat"}
    });
    
    createBallots({0, 0, 0, 1, 1, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    ASSERT_EQ(winners.size(), 2);
    EXPECT_EQ(winners[0]->getParty(), "Democrat");
    EXPECT_EQ(winners[1]->getParty(), "Democrat");
}


/**
 * @brief Tests when no seats are available
 * 
 */
TEST_F(PluralityVotingTest, NoSeatTest) {
    voting = new PluralityVoting(0);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 1, 1});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    
    EXPECT_EQ(winners.size(), 0);
    EXPECT_EQ(eliminated.size(), 2);
}

/**
 * @brief Tests displayResults() output format and content
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsBasicTest) {
    voting = new PluralityVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({0, 0, 0, 0, 0, 1, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("---Plurality Voting Election Results---") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Ballots: 10") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Seats: 2") != std::string::npos);
    EXPECT_TRUE(result.find("Number of Candidates: 3") != std::string::npos);
    
    EXPECT_TRUE(result.find("Elected Candidates:") != std::string::npos);
    EXPECT_TRUE(result.find("Eddie") != std::string::npos);
    EXPECT_TRUE(result.find("Shana") != std::string::npos);
    
    EXPECT_TRUE(result.find("Non-Elected Candidates:") != std::string::npos);
    EXPECT_TRUE(result.find("Elliot") != std::string::npos);
}

/**
 * @brief Tests displayResults() percentage calculations are correct
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsPercentageTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 0, 0, 0, 0, 1, 1, 1, 1});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("60.00% of votes") != std::string::npos);
    
    EXPECT_TRUE(result.find("40.00% of votes") != std::string::npos);
}

/**
 * @brief Tests displayResults() with exact percentage calculations
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsExactPercentageTest) {
    voting = new PluralityVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({0, 0, 0, 0, 1, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("44.44% of votes") != std::string::npos);
    EXPECT_TRUE(result.find("33.33% of votes") != std::string::npos);
    EXPECT_TRUE(result.find("22.22% of votes") != std::string::npos);
}

/**
 * @brief Tests displayResults() with no ballots (edge case)
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsNoBallotTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // No ballots
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("Number of Ballots: 0") != std::string::npos);
    EXPECT_TRUE(result.find("0.00% of votes") != std::string::npos);
}

/**
 * @brief Tests displayResults() with single candidate
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsSingleCandidateTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    createBallots({0, 0, 0, 0, 0});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("Eddie") != std::string::npos);
    EXPECT_TRUE(result.find("100.00% of votes") != std::string::npos);
    EXPECT_TRUE(result.find("Elected Candidates:") != std::string::npos);
    
    size_t nonElectedPos = result.find("Non-Elected Candidates:");
    if (nonElectedPos != std::string::npos) {
        std::string afterNonElected = result.substr(nonElectedPos + 23); // 23 = length of "Non-Elected Candidates:"
        EXPECT_TRUE(afterNonElected.find("1.") == std::string::npos);
    }
}

/**
 * @brief Tests displayResults() with all candidates tied
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsAllTiedTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({0, 0, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    int count = 0;
    size_t pos = 0;
    std::string searchStr = "33.33% of votes";
    while ((pos = result.find(searchStr, pos)) != std::string::npos) {
        count++;
        pos += searchStr.length();
    }
    EXPECT_EQ(count, 3);
}

/**
 * @brief Tests displayResults() with many ballots (large numbers)
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsManyBallotsTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Eddie: 600 (60%), Shana: 400 (40%)
    std::vector<int> ballot;
    for (int i = 0; i < 600; i++) ballot.push_back(0);
    for (int i = 0; i < 400; i++) ballot.push_back(1);
    createBallots(ballot);
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("Number of Ballots: 1000") != std::string::npos);
    EXPECT_TRUE(result.find("60.00% of votes") != std::string::npos);
    EXPECT_TRUE(result.find("40.00% of votes") != std::string::npos);
}

/**
 * @brief Tests displayResults() ordering of candidates
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsOrderTest) {
    voting = new PluralityVoting(2);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    // Eddie: 5, Shana: 3, Elliot: 2
    createBallots({0, 0, 0, 0, 0, 1, 1, 1, 2, 2});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    size_t eddiePos = result.find("Eddie");
    size_t shanaPos = result.find("Shana");
    size_t elliotPos = result.find("Elliot");
    
    ASSERT_TRUE(eddiePos != std::string::npos);
    ASSERT_TRUE(shanaPos != std::string::npos);
    ASSERT_TRUE(elliotPos != std::string::npos);
    
    EXPECT_LT(eddiePos, shanaPos);
    
    size_t nonElectedPos = result.find("Non-Elected Candidates:");
    EXPECT_GT(elliotPos, nonElectedPos);
}

/**
 * @brief Tests displayResults() with zero seats
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsNoSeatsTest) {
    voting = new PluralityVoting(0);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 0, 1, 1});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("Number of Seats: 0") != std::string::npos);
    
    size_t electedPos = result.find("Elected Candidates:");
    size_t nonElectedPos = result.find("Non-Elected Candidates:");
    
    ASSERT_TRUE(electedPos != std::string::npos);
    ASSERT_TRUE(nonElectedPos != std::string::npos);
    
    EXPECT_TRUE(result.find("Eddie") > nonElectedPos);
    EXPECT_TRUE(result.find("Shana") > nonElectedPos);
}

/**
 * @brief Tests displayResults() format consistency with party names
 * 
 */
TEST_F(PluralityVotingTest, DisplayResultsPartyFormatTest) {
    voting = new PluralityVoting(1);
    
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 1});
    
    auto [winners, eliminated] = voting->calculateWinners(ballots, candidates);
    std::string result = voting->displayResults();
    
    EXPECT_TRUE(result.find("of the Democrat Party") != std::string::npos);
    EXPECT_TRUE(result.find("of the Republican Party") != std::string::npos);
}
