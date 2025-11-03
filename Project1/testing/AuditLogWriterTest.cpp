#include "gtest/gtest.h"
#include "../src/AuditLogWriter.h"
#include "../src/Candidate.h"
#include "../src/Ballot.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <ctime>


class AuditLogWriterTest : public ::testing::Test {
public:
    void SetUp() override {
        // code here will execute just before the test ensues 
        writer = new AuditLogWriter();
    }
    void TearDown() override {
        for (auto* candidate : candidates) {
            delete candidate;
        }
        candidates.clear();

        for (auto* ballot : ballots) {
            delete ballot;
        }
        ballots.clear();

        delete writer;

        for (const auto& filename : createdFiles) {
            if (std::filesystem::exists(filename)) {
                std::filesystem::remove(filename);
            }
        }
        createdFiles.clear();
    }
    
protected:
    AuditLogWriter* writer;
    std::vector<Candidate*> candidates;
    std::vector<Ballot*> ballots;
    std::vector<std::string> createdFiles;

    // helper function to create candidates

    void createCandidates(const std::vector<std::tuple<std::string, std::string>>& candidateInfo) {
        for (const auto& [name, party] : candidateInfo) {
            candidates.push_back(new Candidate(name, party));
        }
    }

    // helper function to create ballots
    void createBallots(const std::vector<int>& candidateIndices) {
        for (size_t i = 0; i < candidateIndices.size(); i++) {
            std::vector<Candidate*> choices;
            if (candidateIndices[i] >= 0 && candidateIndices[i] < static_cast<int>(candidates.size())) {
                choices.push_back(candidates[candidateIndices[i]]);
            }
            ballots.push_back(new Ballot(i, choices));
        }
    }

    //helper function to distribute ballots to candidates
    void distributeBallots() {
        for (Ballot* ballot : ballots) {
            Candidate* cand = ballot->getCandidate();
            if (cand != nullptr) {
                cand->addBallot(ballot);
            }
        }
    }

    // Helper method to read file
    std::string readFile(const std::string& filename) {
        std::ifstream file(filename);
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    //Helper method to find created audit log file
    std::string findFile() {
        for (const auto& entry : std::filesystem::directory_iterator(".")) {
            std::string filename = entry.path().filename().string();
            if (filename.find("SRSElection_") == 0 && filename.find(".txt") != std::string::npos) {
                createdFiles.push_back(filename);
                return filename;
            }
        }
        return "";
    }
};

/**
 * @brief Tests if the constructor properly initializes the object
 * 
 */
TEST_F(AuditLogWriterTest, ConstructorTest) {
    EXPECT_NE(writer, nullptr);
    // Writer should be ready to use after construction
}

/**
 * @brief Tests writeLog create a file with correct name
 * 
 */
TEST_F(AuditLogWriterTest, CorrectNameTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1]};
    
    writer->writeLog(1, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    EXPECT_FALSE(filename.empty());
    EXPECT_TRUE(filename.find("SRSElection_") == 0);
    EXPECT_TRUE(filename.find(".txt") != std::string::npos);
}

/**
 * @brief Tests if the header is correct
 * 
 */
TEST_F(AuditLogWriterTest, CorrectHeaderTest) {
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated;
    
    writer->writeLog(1, 1, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("SRS Election") != std::string::npos);
    // date should be in format: YYYY-MM-DD (expecting to be run in 2025)
    EXPECT_TRUE(content.find("2025") != std::string::npos);
}

/**
 * @brief Tests if all candidates are written
 * 
 */
TEST_F(AuditLogWriterTest, AllCandidateTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    std::vector<Candidate*> elected = {candidates[0], candidates[1]};
    std::vector<Candidate*> eliminated = {candidates[2]};
    
    writer->writeLog(2, 3, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Eddie, Democrat") != std::string::npos);
    EXPECT_TRUE(content.find("Shana, Republican") != std::string::npos);
    EXPECT_TRUE(content.find("Elliot, Independent") != std::string::npos);
}

/**
 * @brief Tests if seats and candidate count are written
 * 
 */
TEST_F(AuditLogWriterTest, SeatsCandidateCountTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1], candidates[2]};
    
    writer->writeLog(1, 3, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Total number of candidates: 3") != std::string::npos);
    EXPECT_TRUE(content.find("Seats to be filled by election: 1") != std::string::npos);
}

/**
 * @brief Tests if elected candidates is in correct format
 * 
 */
TEST_F(AuditLogWriterTest, ElectedCandidateCorrectFormatTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1]};
    
    writer->writeLog(1, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Elected candidates:") != std::string::npos);
    
    // Find position of "Elected candidates:" and verify Eddie appears after it
    size_t electedPos = content.find("Elected candidates:");
    size_t EddiePos = content.find("Eddie");
    EXPECT_LT(electedPos, EddiePos);
}

/**
 * @brief Tests if eliminated candidates are in correct format
 * 
 */
TEST_F(AuditLogWriterTest, EliminatedCandidateCorrectFormatTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1]};
    
    writer->writeLog(1, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Eliminated candidates:") != std::string::npos);

    // Find position of "Eliminated candidates:" and verify Shana appears after it
    size_t eliminatedPos = content.find("Eliminated candidates:");
    size_t ShanaPos = content.find("Shana");
    EXPECT_LT(eliminatedPos, ShanaPos);
}

/**
 * @brief Tests appendBallots() properly append to BallotsPerRound and that it starts
 *        a new round (single round)
 * 
 */
TEST_F(AuditLogWriterTest, AppendBallotsRecordRoundTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 1});
    distributeBallots();
    
    // Append round 1 data
    writer->appendBallots(candidates);
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1]};
    
    writer->writeLog(1, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Round 1") != std::string::npos);
    EXPECT_FALSE(content.find("Round 4") != std::string::npos); // No Round 4

}



/**
 * @brief Tests appendBallots() properly append to BallotsPerRound and that it starts
 *        a new round (multiple rounds)
 * 
 */
TEST_F(AuditLogWriterTest, MultipleRoundsTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Elliot", "Independent"}
    });
    
    createBallots({0, 1, 2});
    distributeBallots();
    
    // Round 1
    writer->appendBallots(candidates);
    
    // Round 2
    writer->appendBallots(candidates);
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1], candidates[2]};
    
    writer->writeLog(1, 3, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Round 1") != std::string::npos);
    EXPECT_TRUE(content.find("Round 2") != std::string::npos);
    EXPECT_FALSE(content.find("Round 4") != std::string::npos); // No Round 4

}

/**
 * @brief Tests if audit log correctly records the order of the ballots if they have been shuffled
 * 
 */
TEST_F(AuditLogWriterTest, BallotOrderRecordingTest) {
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    // Create 10 ballots, each voting for candidates[0]
    createBallots({0, 0, 0, 0, 0, 0, 0, 0, 0, 0});
    //make sure 10 ballots were actually created
    ASSERT_EQ(ballots.size(), 10);

    // Set all shuffle ids to match their id
    for(size_t i = 0; i < ballots.size(); ++i) {
        int newid = ballots[i]->getId();
        ballots[i]->setShuffleId(newid); 
    }
    //shuffle
    ballots[5]->setShuffleId(50);
    //numTimesSame will be 9

    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated;
    //AuditLogWriter checks the first 10 ballots to see if their original id matches their shuffle id
    writer->writeLog(1, 1, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    

    EXPECT_TRUE(content.find("0, 1, 2, 3, 4, 5, 6, 7, 8, 9") != std::string::npos);
}


/**
 * @brief Tests that ballot shuffle order is not recorded when ballots are not shuffled
 * (all 10 first ballots have ID == shuffleId)
 */
TEST_F(AuditLogWriterTest, BallotOrderNotRecordingTest) {
    createCandidates({{"Eddie", "Democrat"}});
    
    // Create 10 ballots, each voting for candidates[0]
    createBallots({0, 0, 0, 0, 0, 0, 0, 0, 0, 0});
    
    ASSERT_EQ(ballots.size(), 10);

    // Set all shuffle ids to match their id
    for(size_t i = 0; i < ballots.size(); ++i) {
        ballots[i]->setShuffleId(ballots[i]->getId()); 
    }
    // numTimesSame will be 10

    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated;
    
    writer->writeLog(1, 1, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    // numTimesSame == 10, so the if statement is skipped
    // The ballot order string should not be printed
    EXPECT_FALSE(content.find("0, 1, 2, 3, 4, 5, 6, 7, 8, 9") != std::string::npos);
}

/**
 * @brief Tests when no candidates are elected
 * 
 */
TEST_F(AuditLogWriterTest, NoElectedTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    std::vector<Candidate*> elected;
    std::vector<Candidate*> eliminated = {candidates[0], candidates[1]};
    
    writer->writeLog(0, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    EXPECT_FALSE(filename.empty());
    
    std::string content = readFile(filename);
    EXPECT_TRUE(content.find("Elected candidates:") != std::string::npos);

    EXPECT_TRUE(content.find("Eliminated candidates:") != std::string::npos);
    EXPECT_TRUE(content.find("Eddie, Democrat") != std::string::npos);
    EXPECT_TRUE(content.find("Shana, Republican") != std::string::npos);
}

/**
 * @brief Tests when no candidates are eliminated
 * 
 */
TEST_F(AuditLogWriterTest, NoEliminatedTest) {
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated;
    
    writer->writeLog(1, 1, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);

    EXPECT_TRUE(content.find("Elected candidates:") != std::string::npos);
    EXPECT_TRUE(content.find("Eddie, Democrat") != std::string::npos);
    
    EXPECT_TRUE(content.find("Eliminated candidates:") != std::string::npos);
}

/**
 * @brief Tests if different filename is created when a file already exists
 * 
 */
TEST_F(AuditLogWriterTest, NewFileNameTest) {
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated;
    
    // Write first log
    writer->writeLog(1, 1, elected, eliminated, ballots);
    std::string file1 = findFile();
    
    // Write second log (should create different filename)
    AuditLogWriter* writer2 = new AuditLogWriter();
    writer2->writeLog(1, 1, elected, eliminated, ballots);
    
    // Find the second file
    std::string file2;
    for (const auto& entry : std::filesystem::directory_iterator(".")) {
        std::string filename = entry.path().filename().string();
        if (filename.find("SRSElection_") == 0 && filename != file1) {
            file2 = filename;
            createdFiles.push_back(filename);
            break;
        }
    }
    
    EXPECT_NE(file1, file2);
    EXPECT_FALSE(file2.empty());
    
    delete writer2;
}

/**
 * @brief Tests if ballot ids are correctly written for proper candidate
 * 
 */
TEST_F(AuditLogWriterTest, BallotCorrectCandidateTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    createBallots({0, 0, 1});
    distributeBallots();
    
    writer->appendBallots(candidates);
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1]};
    
    writer->writeLog(1, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Eddie, Democrat: 0, 1") != std::string::npos);
    EXPECT_TRUE(content.find("Shana, Republican: 2") != std::string::npos);
    EXPECT_FALSE(content.find("Eddie, Democrat: 0, 1, 2") != std::string::npos);
}

/**
 * @brief Tests if AuditLogWriter can handle many candidates
 * 
 */
TEST_F(AuditLogWriterTest, ManyCandidateTest) {
    // Create 20 candidates
    for (int i = 0; i < 200; i++) {
        candidates.push_back(new Candidate("Candidate" + std::to_string(i), "Party" + std::to_string(i % 5)));
    }
    
    std::vector<Candidate*> elected(candidates.begin(), candidates.begin() + 100);
    std::vector<Candidate*> eliminated(candidates.begin() + 100, candidates.end());
    
    writer->writeLog(100, 200, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Total number of candidates: 200") != std::string::npos);
    EXPECT_TRUE(content.find("Candidate0") != std::string::npos);
    EXPECT_TRUE(content.find("Candidate199") != std::string::npos);
}

/**
 * @brief Tests when special characters are in candidate names and parties
 * 
 */
TEST_F(AuditLogWriterTest, SpecialCharTest) {
    createCandidates({
        {"O'Brien", "New-party"},
        {"José García", "Partido Nuevo"}
    });
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1]};
    
    writer->writeLog(1, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("O'Brien, New-party") != std::string::npos);
    EXPECT_TRUE(content.find("José García, Partido Nuevo") != std::string::npos);
}

/**
 * @brief Tests when there are no seats and no candidates
 * 
 */
TEST_F(AuditLogWriterTest, NoSeatNoCandidateTest) {
    std::vector<Candidate*> elected;
    std::vector<Candidate*> eliminated;
    
    writer->writeLog(0, 0, elected, eliminated, ballots);
    
    std::string filename = findFile();
    EXPECT_FALSE(filename.empty());
    
    std::string content = readFile(filename);
    EXPECT_TRUE(content.find("Total number of candidates: 0") != std::string::npos);
    EXPECT_TRUE(content.find("Seats to be filled by election: 0") != std::string::npos);
}

/**
 * @brief Tests when no ballots were assigned to candidates
 * 
 */
TEST_F(AuditLogWriterTest, NoBallotTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    // Append round but candidates have no ballots
    writer->appendBallots(candidates);
    
    std::vector<Candidate*> elected = {candidates[0]};
    std::vector<Candidate*> eliminated = {candidates[1]};
    
    writer->writeLog(1, 2, elected, eliminated, ballots);
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("Round 1") != std::string::npos);
    EXPECT_TRUE(content.find("Eddie, Democrat: ") != std::string::npos);
    EXPECT_TRUE(content.find("Shana, Republican: ") != std::string::npos);
}