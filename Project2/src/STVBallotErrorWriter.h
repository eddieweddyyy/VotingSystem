#ifndef STV_BALLOT_ERROR_WRITER_H
#define STV_BALLOT_ERROR_WRITER_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <map>

class Ballot;
class Candidate;

class STVBallotErrorWriter {
    private:
        std::time_t date;

    public:
        /**
         * @brief Constructor
         */
        STVBallotErrorWriter();

        /**
         * @brief Writes the ballot errors log to a file
         *  
         * @param invalidBallots 
         * 
         * @param numCandidates
         */
        void writeLog(std::vector<Ballot*> ballots, int numCandidates);
};

#endif
