#ifndef STVVOTING_H_
#define STVVOTING_H_

#include "VotingAlgorithm.h"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <list>
#include <tuple>
#include <string>
#include <cmath>

class Ballot;
class Candidate;

class STVVoting : public VotingAlgorithm {
        protected int seats;
        protected int numBallots;
        protected int candidateCount;
        private AuditLogWriter audit;
        private bool shuffleEnabled;

    private:
        /**
         * @brief 
         * 
         * @param number of seats up for election
         * @param number of ballots
         * @return Droop Quota 
         */
        int calcDroopQuota(int numSeats, int ballotNum)

    public:

        /**
         * @brief eliminate candidate with the fewest ballots
         * 
         */
        void eliminateCandidate() override;

        /**
         * @brief display resutls of STV election
         * 
         */
        string displayResults() override;

        /**
         * @brief genereate audit log for STV election
         * 
         * @param ballots
         */
        void generateAuditLog(std::vector<Ballot*> ballots);

        /**
         * @brief shuffle ballot order
         * 
         * @param ballots
         * @return shuffled ballots
         */
        std::vector<Ballot*> shuffleBallots(std::vector<Ballot*> ballots);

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
        std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> calculateWinners(std::vector<Ballots*> ballots, std::vector<Candidate*> candidates) override;

    protected:

        /**
         * @brief Construct a new Plurality Voting object
         * 
         * @param tiedCandidates
         * @return Candidate
         */
        Candidate* tieBreaker(std::vector<Candiate*> tiedCandidates);

}
#endif  // STVVOTING_H_