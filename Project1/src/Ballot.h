#ifndef BALLOT_H
#define BALLOT_H

#include <vector>
#include <string>

class Candidate;

class Ballot {
    private:
        int id;
        int shuffleId;
        std::vector<Candidate*> candidates;

    public:
        Ballot(int id, std::vector<Candidate*> candidates);

        int getId();

        int getShuffleId();

        Candidate* getCandidate();

        Candidate* popCandidate();
};

#endif

