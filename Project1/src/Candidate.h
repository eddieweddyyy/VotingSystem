#ifndef CANDIDATE_H
#define CANDIDATE_H

// TODO: Doxygen 

#include <list>
#include <tuple>
#include <string>

class Ballot;

class Candidate {
    private:
        std::string name;
        std::string party;
        std::list<Ballot*> ballots;
        int numBallots;

    public:
        Candidate(std::string name, std::string party);

        std::tuple<std::string, std::string> getInfo();

        std::string getName() { return name; }
        std::string getParty() { return party; }

        int getNumBallots();

        int addBallot(Ballot* ballot);

        std::list<Ballot*> getBallots();

        std::list<Ballot*> removeBallots();
};


#endif
