#include "gtest/gtest.h"
#include "../src/STVBallotErrorWriter.h"
#include "../src/Candidate.h"
#include "../src/Ballot.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <ctime>
#include <set>

class STVBallotErrorWriterTest : public ::testing::Test {
public:

    // Class-level setup (runs once for all tests)
    static void SetUpTestSuite() {
        // Record all existing STVBallotErrors files before tests run
        for (const auto& entry : std::filesystem::directory_iterator(".")) {
            std::string filename = entry.path().filename().string();
            if (filename.find("STVBallotErrors") == 0 && filename.find(".txt") != std::string::npos) {
                preExistingFiles.insert(filename);
            }
        }
    }
    void SetUp() override {
        // code here will execute just before the test ensues 
        writer = new STVBallotErrorWriter();
    }
    void TearDown() override {
        for (auto* candidate : candidates) {
            delete candidate;
        }
        candidates.clear();

        for (auto* ballot : invalidBallots) {
            delete ballot;
        }
        invalidBallots.clear();

        delete writer;

        for (const auto& filename : createdFiles) {
            if (std::filesystem::exists(filename) && 
                preExistingFiles.find(filename) == preExistingFiles.end()) {
                std::filesystem::remove(filename);
            }
        }
        createdFiles.clear();
    }
    
protected:
    STVBallotErrorWriter* writer;
    std::vector<Candidate*> candidates;
    std::vector<Ballot*> invalidBallots;
    std::vector<std::string> createdFiles;
    static std::set<std::string> preExistingFiles;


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
            for (int j = 0; j < choices.size(); j++) {
                if (choices[j] != nullptr) {
                    nonNullChoices.push_back(choices[j]);
                }
            }
    
            invalidBallots.push_back(new Ballot(i + 1, nonNullChoices));
            choices.clear();
            nonNullChoices.clear();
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
            if (filename.find("STVBallotErrors") == 0 && filename.find(".txt") != std::string::npos) {

                if (preExistingFiles.find(filename) != preExistingFiles.end()) {
                    continue;
                }
                
                // Skip if already tracked in this test
                if (std::find(createdFiles.begin(), createdFiles.end(), filename) != createdFiles.end()) {
                    continue;
                }
                
                // This is a new file created by the test!
                createdFiles.push_back(filename);
                return filename;
            }
        }
        return "";
    }
};

std::set<std::string> STVBallotErrorWriterTest::preExistingFiles;



/**
 * @brief Tests if the constructor properly initializes the object
 * 
 */
TEST_F(STVBallotErrorWriterTest, ConstructorTest) {
    EXPECT_NE(writer, nullptr);
    // Writer should be ready to use after construction
}

/**
 * @brief Tests writeLog create a file with correct name
 * 
 */
TEST_F(STVBallotErrorWriterTest, CorrectNameTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    writer->writeLog(invalidBallots, candidates.size());
    
    std::string filename = findFile();
    EXPECT_FALSE(filename.empty());
    EXPECT_TRUE(filename.find("STVBallotErrors") == 0);
    EXPECT_TRUE(filename.find(".txt") != std::string::npos);
}

/**
 * @brief Tests writeLog create a file with correct name
 * 
 */
TEST_F(STVBallotErrorWriterTest, CorrectBallotTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"},
        {"Cole", "Independent"},
        {"Em", "Green"}
    });

    createBallots({ {0},
                    {1},
                    {2},
                    {3, 2},
                    {2, 1},
                    {3, 0}});
    
    writer->writeLog(invalidBallots, candidates.size());
    
    std::string filename = findFile();
    ASSERT_FALSE(filename.empty());
    std::string content = readFile(filename);
    ASSERT_FALSE(content.empty());
    
    EXPECT_TRUE(content.find("INVALID STV BALLOTS") != std::string::npos);
    EXPECT_TRUE(content.find("1. Eddie (Democrat). 25% of total candidates (4) ranked") != std::string::npos);
    EXPECT_TRUE(content.find("2. Shana (Republican). 25% of total candidates (4) ranked") != std::string::npos);
    EXPECT_TRUE(content.find("3. Cole (Independent). 25% of total candidates (4) ranked") != std::string::npos);
    EXPECT_TRUE(content.find("4. Em (Green), Cole (Independent). 50% of total candidates (4) ranked") != std::string::npos);
    EXPECT_TRUE(content.find("5. Cole (Independent), Shana (Republican). 50% of total candidates (4) ranked") != std::string::npos);
    EXPECT_TRUE(content.find("6. Em (Green), Eddie (Democrat). 50% of total candidates (4) ranked") != std::string::npos);
}

/**
 * @brief Tests if different filename is created when a file already exists
 * 
 */
TEST_F(STVBallotErrorWriterTest, NewFileNameTest) {
    createCandidates({
        {"Eddie", "Democrat"}
    });
    
    // Write first log
    writer->writeLog(invalidBallots, candidates.size());
    std::string file1 = findFile();
    
    // Write second log (should create different filename)
    STVBallotErrorWriter* writer2 = new STVBallotErrorWriter();
    writer->writeLog(invalidBallots, candidates.size());
    
    // Find the second file
    std::string file2;
    for (const auto& entry : std::filesystem::directory_iterator(".")) {
        std::string filename = entry.path().filename().string();
        if (filename.find("STVBallotErrors") == 0 && filename != file1) {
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
 * @brief Tests when there are no candidates
 * 
 */
TEST_F(STVBallotErrorWriterTest, NoCandidateTest) {

    writer->writeLog(invalidBallots, 0);
    
    // No file should be found since no file should be created if numCandidates is 0
    std::string filename = findFile();
    EXPECT_EQ(filename, "");
}

/**
 * @brief Tests when no ballots were assigned to candidates
 * 
 */
TEST_F(STVBallotErrorWriterTest, NoBallotTest) {
    createCandidates({
        {"Eddie", "Democrat"},
        {"Shana", "Republican"}
    });
    
    writer->writeLog(invalidBallots, candidates.size());
    
    std::string filename = findFile();
    std::string content = readFile(filename);
    
    EXPECT_TRUE(content.find("INVALID STV BALLOTS") != std::string::npos);
    EXPECT_TRUE(content.find("1. ") == std::string::npos);
}