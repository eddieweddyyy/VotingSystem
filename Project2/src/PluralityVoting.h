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
         * @brief Calculate winners of the election based on plurality voting alogrithm
         * 
         * @param ballots 
         * @param candidates 
         * @return std::tuple<std::vector<Candidate*>, std::vector<Candidate*>>  tuple of (winners, eliminated)
         */
        std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidatevector) override;

        /**
         * @brief Displays the result of the election
         * 
         * @return std::string the string of what should be displayed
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