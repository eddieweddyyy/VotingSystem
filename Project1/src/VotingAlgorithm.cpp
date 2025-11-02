#include "VotingAlgorithm.h"
#include <iostream>
#include <algorithm>
#include <iomanip>


VotingAlgorithm::VotingAlgorithm(int numSeats, int ballotCount) 
    : seats(numSeats), numBallots(ballotCount), candidateCount(0) {
    winners = std::vector<Candidate*>();
    eliminated = std::vector<Candidate*>();
    candidates = std::vector<Candidate*>();
}

Candidate* VotingAlgorithm::findCandidate(const std::string& name, 
                                          const std::string& party) {
    for (Candidate* cand : candidates) {
        auto [candName, candParty] = cand->getInfo();
        if (candName == name && candParty == party) {
            return cand;
        }
    }
    return nullptr;
}

void VotingAlgorithm::electCandidate(Candidate* candidate) {
    if (candidate == nullptr) {
        return;
    }
    
    // Add to winners
    winners.push_back(candidate);
    
    // Remove from candidates list
    auto it = std::find(candidates.begin(), candidates.end(), candidate);
    if (it != candidates.end()) {
        candidates.erase(it);
    }
}

void VotingAlgorithm::eliminateCandidate(Candidate* candidate) {
    if (candidate == nullptr) {
        return;
    }
    
    // Add to eliminated
    eliminated.push_back(candidate);
    
    // Remove from candidates list
    auto it = std::find(candidates.begin(), candidates.end(), candidate);
    if (it != candidates.end()) {
        candidates.erase(it);
    }
}

int VotingAlgorithm::getSeats() const {
    return seats;
}

std::vector<Candidate*> VotingAlgorithm::getCandidateList() const {
    return candidates;
}

int VotingAlgorithm::getNumBallots() const {
    return numBallots;
}

std::vector<Candidate*> VotingAlgorithm::getWinners() const {
    return winners;
}

std::vector<Candidate*> VotingAlgorithm::getEliminated() const {
    return eliminated;
}

void VotingAlgorithm::setSeats(int numSeats) {
    seats = numSeats;
}

std::string VotingAlgorithm::displayResults() const {}