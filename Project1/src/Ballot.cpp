/**
 * Ballot.h
 * Implementation file for the Ballot class, representing a single voter's ballot.
 * Cole Hansen
 */
#include "Ballot.h"

Ballot::Ballot(int id, std::vector<Candidate*> candidates) {
    this->id = id;
    this->shuffleId = 0;
    this->candidates = candidates;
}

int Ballot::getId() { return id; }

int Ballot::getShuffleId() { return shuffleId; }


void Ballot::setShuffleId(int shuffleId) { this->shuffleId = shuffleId; }

Candidate* Ballot::getCandidate() {
    if (candidates.size() == 0) {
        return nullptr;
    }
    return candidates.front();
}

Candidate* Ballot::popCandidate() {
    if (candidates.size() == 0) {
        return nullptr;
    }
    auto popped = candidates.front();
    candidates.erase(candidates.begin());
    return popped;
}

std::vector<Candidate*> Ballot::getCandidates() {
    return candidates;
}
