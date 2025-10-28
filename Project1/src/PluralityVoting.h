#ifndef PLURALITYVOTING_H_
#define PLURALITYVOTING_H_

#include "VotingAlgorithm.h"
#include <list>
#include <tuple>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iostream>

class Ballot;
class Candidate;

class PluralityVoting : public VotingAlgorithm {
    public:
    /**
     * @brief Construct a new Plurality Voting object
     * 
     * @param numSeats
     */
        PluralityVoting(int numSeats);
    /**
     * @brief 
     * 
     * @param ballots 
     * @param candidates 
     * @return std::tuple<std::list<Candidate*>, std::list<Candidate*>> 
     */
        std::tuple<std::list<Candidate*>, std::list<Candidate*>> calculateWinners(std::list<Ballots*> ballots, std::list<Candidate*> candidateList) override;
        
    protected:
        /**
     * @brief Random coin toss to choose the winner in case of a tie between two candidates
     * 
     * @param candidateList 
     * @return Candiadate* 
     */
        Candiadate* tieBreaker(std::list<Candidate*> candidateList) override;
};

#endif  // PLURALITYVOTING_H_