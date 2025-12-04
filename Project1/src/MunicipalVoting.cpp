#include "MunicipalVoting.h"
#include "Candidate.h"
#include "Ballot.h"

MunicipalVoting::MunicipalVoting(int numSeats) : VotingAlgorithm(numSeats, 0) {
    //call parent constructor with numSeats from VotingAlgorithm
    this->seats = numSeats;
    this->numBallots = 0;
    this->candidateCount = 0;
    this->candidates = std::vector<Candidate*>();
    this->winners = std::vector<Candidate*>();
    this->eliminated = std::vector<Candidate*>();
}


std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> MunicipalVoting::calculateWinners(std::vector<Ballot*> ballotvector, std::vector<Candidate*> candidatevector) {
    //candidates passed in
    this->candidates = candidatevector;
    this->numBallots = ballotvector.size();
    this->candidateCount = candidatevector.size();

    //distribute ballots to candidates
    //each ballot for one candidate(first choice)
    for (Ballot* ballot : ballotvector) {
        //find the candidate in the input file
        std::vector<Candidate*> newCandidates = ballot->getCandidates();
        for (Candidate* candidate : newCandidates) {
            if (candidate != nullptr) {
                //add ballot to the candidate found
                candidate->addBallot(ballot);
            }
        }
    }

    //decide winner
    //iterate through 
    int i = 0;
    while (i < this->seats && !this->candidates.empty()) {
        //candidate with maximum ballots
        Candidate* maxCand = this->candidates[0];
        
        for (Candidate* cand : this->candidates) {
            if (cand->getNumBallots() > maxCand->getNumBallots()) {
                maxCand = cand;
            }
        }
        //allow multiple tied winners
        std::vector<Candidate*> tiedCandidates;
        for (Candidate* cand : this->candidates) {
            if (cand->getNumBallots() == maxCand->getNumBallots()) {
                tiedCandidates.push_back(cand);
            }
        }

        // if there are tie(s), tiebreaker
        if (tiedCandidates.size() > 1) {
            maxCand = tieBreaker(tiedCandidates);
        }

        electCandidate(maxCand);
        i++;
    }
    
    // Remaining candidates are eliminated
    while (!this->candidates.empty()) {
        eliminateCandidate(this->candidates[0]);
    }
    
    return std::make_tuple(this->winners, this->eliminated);
}

Candidate* MunicipalVoting::tieBreaker(std::vector<Candidate*> candidatevector) {
    //random coin toss
	// choice ← random choice between 0 and 1
    srand(time(0));
    int choice = std::rand() % candidatevector.size();
    return candidatevector[choice];
}

std::string MunicipalVoting::displayResults() {
    std::stringstream display;
    
    display << "---Municipal Voting Election Results---" << std::endl;
    display << "Number of Ballots: " << this->numBallots << std::endl;
    display << "Number of Seats: " << this->seats << std::endl;
    display << "Number of Candidates: " << this->candidateCount << std::endl;
    
    // Display elected candidates with percentage
    display << "Elected Candidates:" << std::endl;
    int i = 1;
    for (Candidate* currWinner : this->winners) {
        auto [name, party] = currWinner->getInfo();
        int votes = currWinner->getNumBallots();
        double percentage = (this->numBallots > 0) ? 
            (static_cast<double>(votes) / this->numBallots * 100.0) : 0.0;
        
        display << i << ". " << name << " of the " << party << " Party. ";
        display << std::fixed << std::setprecision(2) << percentage << "% of votes." << std::endl;
        i++;
    }
    
    // Display non-elected candidates with percentage
    display << "Non-Elected Candidates:" << std::endl;
    i = 1;
    for (Candidate* currElim : this->eliminated) {
        auto [name, party] = currElim->getInfo();
        int votes = currElim->getNumBallots();

        double percentage = (this->numBallots > 0) ? 
            (static_cast<double>(votes) / this->numBallots * 100.0) : 0.0;
        
        display << i << ". " << name << " of the " << party << " Party. ";
        display << std::fixed << std::setprecision(2) << percentage << "% of votes." << std::endl;
        i++;
    }
    
    return display.str();
}