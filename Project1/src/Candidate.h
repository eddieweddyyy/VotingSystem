#ifndef CANDIDATE_H
#define CANDIDATE_H

// TODO: Doxygen 

#include <vector>
#include <tuple>
#include <string>

class Ballot;

class Candidate {
    private:
        std::string name;
        std::string party;
        std::vector<Ballot*> ballots;
        int numBallots;

    public:
        Candidate(std::string name, std::string party);

        std::tuple<std::string, std::string> getInfo();

        std::string getName() { return name; }
        std::string getParty() { return party; }

        int getNumBallots();

        int addBallot(Ballot* ballot);

        std::vector<Ballot*> getBallots();

        std::vector<Ballot*> removeBallots();
};


#endif
