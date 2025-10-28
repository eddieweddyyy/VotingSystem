#include "PluralityVoting.h"
#include "Candidate.h"
#include "Ballot.h"
#include <iostream>

/**
 * @brief Construct a new Plurality Voting:: Plurality Voting object
 * 
 * @param numSeats 
 */
PluralityVoting::PluralityVoting(int numSeats) : VotingAlgorithm(numSeats, 0) {
    //call parent constructor with numSeats from VotingAlgorithm
    this->seats = numSeats;
    this->numBallots = 0;
    this->candidateCount = 0;
    this->candidates = std::list<Candidate*>();
    this->winners = std::list<Candidate*>();
    this->eliminated = std::list<Candidate*>();
}


std::tuple<std::list<Candidate*>, std::list<Candidate*>> calculateWinners(std::list<Ballots*> ballotList, std::list<Candidate*> candidateList) {
    //candidates passed in
    this->candidates = candidateList;
    this->numBallots = ballotList.size();
    this->candidateCount = candidateList.size();

    //distribute ballots to candidates
    //each ballot for one candidate(first choice)
    for (Ballot* ballot : ballotList) {
        //get candidate from ballot
        std::tuple<std::string, std::string> candidateInfo = ballot->getCandidate();
        //find the candidate in the input file
        Candidate* candidate = findCandidate(candidateInfo);
        if (candidate != nullptr) {
            //add ballot to the candidate found
            candidate->addBallot(ballot);
        }

    }

    int i = 0;
    //decide winner
    //iterate through 
    while (i < this->seats && !this->candidates.empty()) {
        //candidate with max ballot
        Candidate* maxCand = this->candidates[0];

        for (Candidate* cand : this->candidates) {
            if (cand->getNumBallots() > maxCand->getNumBallots()) {
                maxCand = cand;
            }
            else if (cand->getNumBallots() == maxCand->getNumBallots()) {
                //tiebreaker
                std::list<Candidate*> ties = {maxCand, cand}
                maxCand = tieBreaker(ties);
            }
        }   
        electCandidate(maxCand);
        i++;
    }
    while (!this->candidates.empty()) {
        eliminateCandidate(this->candidates[0]);
    }
    return std::make_tuple(this->winners, this->eliminated);
}

Candiadate* tieBreaker(std::list<Candidate*> candidateList) {
    //random coin toss
	// choice ← random choice between 0 and 1
    srand(time(0));
    int choice = std::rand() % 2;
    return candidateList[choice];
}