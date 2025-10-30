/**
 * Ballot.h
 * Implementation file for the Ballot class, representing a single voter's ballot.
 * Cole Hansen
 */
#include "Ballot.h"

Ballot::Ballot(int id, std::list<std::tuple<std::string, std::string>> candidates) {
    this->id = id;
    this->shuffleId = 0;
    this->candidates = candidates;
}

int Ballot::getId() { return id; }

int Ballot::getShuffleId() { return shuffleId; }

std::tuple<std::string, std::string>* Ballot::getCandidate() {
    if (candidates.size() == 0) {
        return nullptr;
    }
    return &candidates.front();
}

std::tuple<std::string, std::string>* Ballot::popCandidate() {
    if (candidates.size() == 0) {
        return nullptr;
    }
    auto cand = &candidates.front();
    candidates.pop_front();
    return cand;
}

