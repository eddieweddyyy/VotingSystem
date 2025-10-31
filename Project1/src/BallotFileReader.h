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

    public:
        BallotFileReader(std::string ballotFileName);

        std::vector<Ballot*> getBallots();

        std::vector<Candidate*> getCandidates();
        
        int read(int startBallotId);
};

#endif
