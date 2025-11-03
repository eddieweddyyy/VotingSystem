#ifndef PLURALITYVOTING_H_
#define PLURALITYVOTING_H_

#include "VotingAlgorithm.h"
#include <vector>
#include <tuple>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <iomanip>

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
         * @return std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> 
         */
        std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidatevector) override;

        /**
         * @brief 
         * 
         * @return std::string 
         */
        std::string displayResults() override;
        
    protected:
        /**
         * @brief Random coin toss to choose the winner in case of a tie between two candidates
         * 
         * @param candidatevector 
         * @return Candiadate* 
         */
        Candidate* tieBreaker(std::vector<Candidate*> candidatevector) override;
};

#endif  // PLURALITYVOTING_H_