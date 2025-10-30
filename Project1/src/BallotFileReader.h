#ifndef BALLOT_FILE_READER_H
#define BALLOT_FILE_READER_H

// TODO: Doxygen
// TODO: finish impl

#include <string>
#include <list>
#include "Ballot.h"
#include "Candidate.h"


class BallotFileReader {
    private:
        std::list<Ballot*> ballots;
        std::list<Candidate*> candidates;
        std::string fileName;

    public:
        BallotFileReader(std::string fileName);

        std::list<Ballot*> getBallots();

        std::list<Candidate*> getCandidates();

        int read(int ballotStartId);
};


#endif
