#ifndef BALLOT_FILE_READER_H
#define BALLOT_FILE_READER_H

#include <vector>
#include <string>
#include <fstream>

class Ballot;
class Candidate;

class BallotFileReader {
    private:
        std::string ballotFileName;
        std::vector<Ballot*> ballots {};
        std::vector<Candidate*> candidates {};
        std::vector<Ballot*> invalidBallots {};

    public:
        /**
         * @brief Constructor
         * 
         * @param ballotFileName the name of the ballot file to read in.
         */
        BallotFileReader(std::string ballotFileName);

        /**
         * @brief Get the ballots read in from the file.
         * 
         * Must have called read() before.
         * 
         * @return std::vector<Ballot*> 
         */
        std::vector<Ballot*> getBallots();

        /**
         * @brief Get the invalid ballots read in from the file.
         * 
         * Must have called read() before.
         * 
         * @return std::vector<Ballot*> 
         */
        std::vector<Ballot*> getInvalidBallots();

        /**
         * @brief Get the candidates read in from the file.
         * 
         * Must have called read() before.
         * 
         * @return std::vector<Candidate*> 
         */
        std::vector<Candidate*> getCandidates();
        
        /**
         * @brief Read in the ballot file. 
         * 
         * Creates ballot and candidates internally accessible
         * via getBallots() and getCandidates().
         * 
         * Should only be called once.
         * 
         * @param startBallotId The starting id to assign ballot objects.
         * @return int The new starting id, incremented by the number of ballots created.
         */
        int read(int startBallotId);
};

#endif
