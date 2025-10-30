#ifndef BALLOT_H
#define BALLOT_H

// TODO: Doxygen 


#include <list>
#include <tuple>
#include <string>

class Candidate;


class Ballot {
    private:
        int id;
        int shuffleId;
        std::list<std::tuple<std::string, std::string>> candidates;

    public:
        Ballot(int id, std::list<std::tuple<std::string, std::string>> candidates);

        int getId();

        int getShuffleId();

        std::tuple<std::string, std::string>* getCandidate();

        std::tuple<std::string, std::string>* popCandidate();
};

#endif

