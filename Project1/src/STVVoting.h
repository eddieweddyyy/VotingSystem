#ifndef STVVOTING_H_
#define STVVOTING_H_

#include "Ballot.h"
#include "Candidate.h"
#include "AuditLogWriter.h"
#include "VotingAlgorithm.h"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <random>
#include <list>
#include <tuple>
#include <string>
#include <cmath>

class Ballot;
class Candidate;

class STVVoting : public VotingAlgorithm {

    private:
        AuditLogWriter audit;
        bool shuffleEnabled;
        /**
         * @brief 
         * 
         * @param number of seats up for election
         * @param number of ballots
         * @return Droop Quota 
         */
        int calcDroopQuota(int numSeats, int ballotNum);

    public:

        /**
         * @brief Construct a new STV Voting object
         * 
         * @param numSeats
         * @param candNum
         */
        STVVoting(int numSeats, int candNum);

        /**
         * @brief eliminate candidate with the fewest ballots
         * 
         */
        void eliminateCandidate();

        /**
         * @brief display resutls of STV election
         * 
         */
        std::string displayResults() override;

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
        std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidates) override;

    protected:
        int seats;
        int numBallots;
        int candidateCount;

        /**
         * @brief Construct a new Plurality Voting object
         * 
         * @param tiedCandidates
         * @return Candidate
         */
        Candidate* tieBreaker(std::vector<Candidate*> tiedCandidates);

};
#endif  // STVVOTING_H_