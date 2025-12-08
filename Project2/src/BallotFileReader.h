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
        std::vector<Ballot*> invalidBallots {};
        std::vector<Candidate*> candidates {};
        int numSeats;
        std::string electionType; 

        /**
         * @brief Determine if a given list of candidates would be a valid STV ballot.
         * 
         * @return 0 for a valid STV ballot (e.g. 60% of candidates are ranked), 1 otherwise.
         */
        int isValidSTV(std::vector<Candidate*> ballot);

    public:
        /**
         * @brief Constructor
         * 
         * @param ballotFileName the name of the ballot file to read in.
         */
        BallotFileReader(std::string ballotFileName);

        /**
         * @brief Get the election type
         * 
         * Must have called read() before.
         * 
         * Return values include the strings:
         *  "STV": Single Transferable Vote
         *  "PV": Plurality Vote
         *  "MV": Municipal Vote
         * 
         * @return std::string 
         */
        std::string getElectionType();

        /**
         * @brief Get the number of seats for the election being read.
         * 
         * Must have called read() before.
         * 
         * @return int
         */
        int getNumSeats();

        /**
         * @brief Set ballot name to use the same reader for all ballots
         */

        void setBallotFileName(std::string name);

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