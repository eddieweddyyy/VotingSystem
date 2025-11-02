#ifndef STVVOTING_H_
#define STVVOTING_H_

#include "VotingAlgorithm.h"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <list>
#include <tuple>
#include <string>

class STVVoting : public VotingAlgorithm {
    public:

        /**
         * @brief eliminate candidate with the fewest ballots
         * 
         */
        void eliminateCanddiate() override;

        /**
         * @brief display resutls of STV election
         * 
         */
        void displayResults() override;

        /**
         * @brief genereate audit log for STV election
         * 
         * @param ballots
         */
        void generateAuditLog(std::list<Ballot> ballots);

        /**
         * @brief shuffle ballot order
         * 
         * @param ballots
         * @return shuffled ballots
         */
        std::list<Ballot> shuffleBallots(std::list<Ballot> ballots);

        /**
         * @brief enable ballot shuffling for STV election
         * 
         */
        void enableShuffle();

        /**
         * @brief disable ballot shuffling for STV election
         * 
         */
        void disableShuffle();

        /**
         * @brief 
         * 
         * @param ballots 
         * @param candidates 
         * @return std::tuple<std::list<Candidate>, std::list<Candidate>> 
         */
        std::tuple<std::list<Candidate>, std::list<Candidate>> calculateWinners(std::list<Ballots> ballots, std::list<Candidate> candidates) override;

    protected:

        /**
         * @brief Construct a new Plurality Voting object
         * 
         * @param tiedCandidates
         * @return Candidate
         */
        Candidate tieBreaker(std::list<Candiate> tiedCandidates);

    private:

        /**
         * @brief 
         * 
         * @param number of seats up for election
         * @param number of ballots
         * @return Droop Quota 
         */
        int calcDroopQuota(int numSeats, int ballotNum)

}
#endif  // STVVOTING_H_