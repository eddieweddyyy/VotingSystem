#include "Candidate.h"

Candidate::Candidate(std::string name, std::string party) {
    this->name = name;
    this->party = party;
    this->ballots = std::vector<Ballot*> {};
    this->numBallots = 0;
}

std::tuple<std::string, std::string> Candidate::getInfo() {
    return std::tuple<std::string, std::string> {name, party};
}

std::string Candidate::getName() {
    return name;
}

std::string Candidate::getParty() {
    return party;
}

int Candidate::getNumBallots() {
    return numBallots;
}

int Candidate::addBallot(Ballot* ballot) {
    ballots.push_back(ballot);
    numBallots++;
    return numBallots;
}

std::vector<Ballot*> Candidate::getBallots() {
    return ballots;
}

std::vector<Ballot*> Candidate::removeBallots() {
    auto removed = ballots;
    ballots = std::vector<Ballot*> {};
    numBallots = 0;
    return removed;
}
