#include "STVVoting.h"
#include "Candidate.h"
#include "Ballot.h"


int STVVoting::calcDroopQuota(int numSeats, int ballotNum) {
    return floor(static_cast<float>(ballotNum) / static_cast<float>((numSeats + 1))) + 1;
}

/**
 * @brief Construct a new STV Voting :: STV Voting object
 * 
 * @param seatNum, candNum 
 */
STVVoting::STVVoting(int seatNum, int candNum) : VotingAlgorithm(seatNum, 0) {
    this->seats = seatNum;
    this->candidateCount = candNum;
    this->numBallots = 0;
    this->shuffleEnabled = false;
    this->candidates = std::vector<Candidate*>();
    this->winners = std::vector<Candidate*>();
    this->eliminated = std::vector<Candidate*>();
}

void STVVoting::eliminateCandidate() {
    if (this->candidates.size() == 0) {
        return;
    }
    Candidate* minCand = this->candidates.front();
    for (Candidate* currCand : this->candidates) {
        // Skip comparing canidate with itself
        if (currCand == minCand) {
            continue;
        }
        if (currCand->getNumBallots() < minCand->getNumBallots()) {
            minCand = currCand;
        } else if (currCand->getNumBallots() == minCand->getNumBallots()) {
            // If there are no ballots for multiple candidates, just eliminate the first one in order (they'll all get eliminated so the order shouldn't matter)
            if (minCand->getNumBallots() > 0) {
                std::vector<Candidate*> tied = {minCand, currCand};
                minCand = tieBreaker(tied);
            }
        }
    }

    // Add candidate to eliminated + remove ballots
    minCand->removeBallots();
    this->eliminated.push_back(minCand);

    // remove candidate from candidates
    auto it = std::find(this->candidates.begin(), this->candidates.end(), minCand);
    if (it != this->candidates.end()) {
        this->candidates.erase(it);
    }
}

std::string STVVoting::displayResults() {
    std::string display =   "---STV Election Results---\nTotal Ballots: " + std::to_string(this->numBallots) + "\n" +
                            "Number of Seats: " + std::to_string(this->seats) + "\n" +
                            "Number of Candidates: " + std::to_string(this->candidateCount) + "\n\n";

    display += "Elected Candidates:\n";
    int i = 1;
    for (Candidate* currWinner : this->winners) {
        std::tuple<std::string, std::string> candidateTuple = currWinner->getInfo();
        display += std::to_string(i) + ". " + std::get<0>(candidateTuple) + " of the " + std::get<1>(candidateTuple) + " Party.\n";
        i++;
    }
    
    display += "\nEliminated Candidates:\n";
    i = 1;
    for (Candidate* currElim : this->eliminated) {
        std::tuple<std::string, std::string> candidateTuple = currElim->getInfo();
        display += std::to_string(i) + ". " + std::get<0>(candidateTuple) + " of the " + std::get<1>(candidateTuple) + " Party.\n";
        i++;
    }
    return display;
}

void STVVoting::generateAuditLog(std::vector<Ballot*> ballots) {
    this->audit.writeLog(this->seats, this->candidateCount, this->winners, this->eliminated, ballots);
}

std::vector<Ballot*> STVVoting::shuffleBallots(std::vector<Ballot*> ballots) {
    std::random_device rand;
    std::mt19937 g(rand());

    std::shuffle(ballots.begin(), ballots.end(), g);
                
    unsigned long int i = 1;
    for(Ballot* currBallot : ballots) {
        currBallot->setShuffleId(i);
        i++;
    }
    return ballots;
}

void STVVoting::enableShuffle() {
    this->shuffleEnabled = true;
}

void STVVoting::disableShuffle() {
    this->shuffleEnabled = false;
}

std::tuple<std::vector<Candidate*>, std::vector<Candidate*>>
STVVoting::calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidates) {

    this->numBallots = ballots.size();
    if (this->numBallots < this->seats) {
        // Return empty winners/eliminated
        return make_tuple(this->winners, this->eliminated);
    }
    this->candidates = candidates;

    int droop = calcDroopQuota(this->seats, this->numBallots);

    if (this->shuffleEnabled) {
        ballots = shuffleBallots(ballots);
    }
    std::vector<Ballot*> allballots = ballots; // save for audit log so that we can still remove ballots for winners

    while (this->winners.size() + this->eliminated.size() < this->candidateCount) {

        for (size_t i = 0; i < ballots.size(); i++) {
            Ballot* currBallot = ballots[i];
            bool not_allowed = true;

            // ensure current highest ranked candidate on ballot is not already elected or eliminated
            Candidate* cand;
            while (not_allowed) {
                cand = currBallot->getCandidate();
                // Check if the candidate is on the winners or eliminated list, if they are then remove them. 
                // If the are not there are either no candidates left on the ballot (All candidates won/similar, cand = nullptr) or there is a candidate to assign this ballot to (cand != nullptr)
                if (((std::find(this->winners.begin(), this->winners.end(), cand) != this->winners.end())) || (std::find(this->eliminated.begin(), this->eliminated.end(), cand) != this->eliminated.end())) {
                    currBallot->popCandidate();
                } else {
                    not_allowed = false;
                }
            }

            int num_ballots_received = 0;
            // ensure that there are candidates left to receive votes (cand != nullptr). Skip this ballot if cand is nullptr
            if (cand != nullptr) {
                num_ballots_received = cand->addBallot(currBallot);
            }

            if ((num_ballots_received >= droop) && (this->winners.size() < this->seats)) {
                electCandidate(cand);
                // remove all ballots assigned to that candidate from the pool
                for (Ballot* candCurrBallot : cand->getBallots()) {
                    // remove ballots assigned to new winner from pool
                    ballots.erase(std::find(ballots.begin(), ballots.end(), candCurrBallot));
                    i--;
                }   
            }
        }
    
        // record current ballot distribution
        audit.appendBallots(candidates);

        // eliminate Candidate with fewest votes
        eliminateCandidate();

        // remove ballots for candidates that were not eliminated/elected
        for (Candidate* remainCand : this->candidates) {
            remainCand->removeBallots();
        }

    }
    
    generateAuditLog(allballots);

    return make_tuple(this->winners, this->eliminated);

}

Candidate* STVVoting::tieBreaker(std::vector<Candidate*> tiedCandidates) {
    Candidate* minCand = tiedCandidates.front();
    for (Candidate* currCand : tiedCandidates) {
        // Skip first item in tiedCandidates since it will be minCand
        if (minCand == currCand) {
            continue;
        }
        // If the current candidate in the loop received their first ballot later (greater shuffle ID = later ballot) they should be eliminated instead
        // Use normal ID if shuffle is disabled
        if (this->shuffleEnabled) {
            if (currCand->getBallots().front()->getShuffleId() > minCand->getBallots().front()->getShuffleId()) {
                minCand = currCand;
            }
        } else {
            if (currCand->getBallots().front()->getId() > minCand->getBallots().front()->getId()) {
                minCand = currCand;
            }
        }
    }
    return minCand;
=======
#include "STVVoting.h"
#include "Candidate.h"
#include "Ballot.h"


int STVVoting::calcDroopQuota(int numSeats, int ballotNum) {
    return floor(static_cast<float>(ballotNum) / static_cast<float>((numSeats + 1))) + 1;
}

/**
 * @brief Construct a new STV Voting :: STV Voting object
 * 
 * @param seatNum, candNum 
 */
STVVoting::STVVoting(int seatNum, int candNum) : VotingAlgorithm(seatNum, 0) {
    this->seats = seatNum;
    this->candidateCount = candNum;
    this->numBallots = 0;
    this->shuffleEnabled = false;
    this->candidates = std::vector<Candidate*>();
    this->winners = std::vector<Candidate*>();
    this->eliminated = std::vector<Candidate*>();
}

void STVVoting::eliminateCandidate() {
    if (candidates.size() == 0) {
        return;
    }
    Candidate* minCand = this->candidates.front();
    for (Candidate* currCand : this->candidates) {
        if (currCand->getNumBallots() < minCand->getNumBallots()) {
            minCand = currCand;
        } else if (currCand->getNumBallots() == minCand->getNumBallots()) {
            std::vector<Candidate*> tied = {minCand, currCand};
            minCand = tieBreaker(tied);
        }
    }

    // Add candidate to eliminated + remove ballots
    minCand->removeBallots();
    this->eliminated.push_back(minCand);

    // remove candidate from candidates
    auto it = std::find(candidates.begin(), candidates.end(), minCand);
    if (it != candidates.end()) {
        candidates.erase(it);
    }
}

std::string STVVoting::displayResults() {
    std::string display =   "---STV Election Results---\nTotal Ballots: " + std::to_string(this->numBallots) + "\n" +
                            "Number of Seats: " + std::to_string(this->seats) + "\n" +
                            "Number of Candidates " + std::to_string(this->candidateCount) + "\n\n";

    display += "Elected Candidates:\n";
    int i = 1;
    for (Candidate* currWinner : this->winners) {
        std::tuple<std::string, std::string> candidateTuple = currWinner->getInfo();
        display += std::to_string(i) + ". " + std::get<0>(candidateTuple) + " of the " + std::get<1>(candidateTuple) + " Party.\n";
        i++;
    }
    
    display += "\nEliminated Candidates:\n";
    i = 1;
    for (Candidate* currElim : this->eliminated) {
        std::tuple<std::string, std::string> candidateTuple = currElim->getInfo();
        display += std::to_string(i) + ". " + std::get<0>(candidateTuple) + " of the " + std::get<1>(candidateTuple) + " Party.\n";
        i++;
    }
    return display;
}

void STVVoting::generateAuditLog(std::vector<Ballot*> ballots) {
    this->audit.writeLog(this->seats, this->candidateCount, this->winners, this->eliminated, ballots);
}

std::vector<Ballot*> STVVoting::shuffleBallots(std::vector<Ballot*> ballots) {
    std::random_device rand;
    std::mt19937 g(rand());

    std::shuffle(ballots.begin(), ballots.end(), g);
                
    unsigned long int i = 1;
    for(Ballot* currBallot : ballots) {
        currBallot->setShuffleId(i);
        i++;
    }
    return ballots;
}

void STVVoting::enableShuffle() {
    this->shuffleEnabled = true;
}

void STVVoting::disableShuffle() {
    this->shuffleEnabled = false;
}

std::tuple<std::vector<Candidate*>, std::vector<Candidate*>>
STVVoting::calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidates) {

    this->numBallots = ballots.size();
    if (this->numBallots < this->seats) {
        // Return empty winners/eliminated
        return make_tuple(this->winners, this->eliminated);
    }
    this->candidates = candidates;

    int droop = calcDroopQuota(this->seats, this->numBallots);

    if (this->shuffleEnabled) {
        ballots = shuffleBallots(ballots);
    }
    std::vector<Ballot*> allballots = ballots; // save for audit log so that we can still remove ballots for winners

    while (this->winners.size() + this->eliminated.size() < this->candidateCount) {

        for (Ballot* currBallot : ballots) {
            bool not_allowed = true;

            // ensure current highest ranked candidate on ballot is not already elected or eliminated
            Candidate* cand = currBallot->getCandidate();
            while (not_allowed) {
                // Check if the candidate is on the winners or eliminated list, if they are then remove them. 
                // If the are not there are either no candiadtes left on the ballot (All candidates won/similar, cand = nullptr) or there is a candidate to assign this ballot to
                if (((std::find(this->winners.begin(), this->winners.end(), cand) != this->winners.end())) || (std::find(this->eliminated.begin(), this->eliminated.end(), cand) != this->eliminated.end())) {
                    currBallot->popCandidate();
                } else {
                    not_allowed = false;
                }
                cand = currBallot->getCandidate();
            }

            int num_ballots_received = 0;
            // ensure that there are candidates left to receive votes (cand != nullptr). Skip this ballot if cand is nullptr
            if (cand != nullptr) {
                num_ballots_received = cand->addBallot(currBallot);
            }

            if ((num_ballots_received >= droop) && (this->winners.size() < this->seats)) {
                electCandidate(cand);
                // remove all ballots assigned to that candidate from the pool
                for (Ballot* candCurrBallot : cand->getBallots()) {
                    // remove ballots assigned to new winner from pool
                    ballots.erase(std::remove(ballots.begin(), ballots.end(), candCurrBallot), ballots.end());  //ballots.remove(candCurrBallot);
                }
            }
        }
    
        // record current ballot distribution
        audit.appendBallots(this->candidates);

        // eliminate Candidate with fewest votes
        eliminateCandidate();
    }
    
    generateAuditLog(allballots);

    return make_tuple(this->winners, this->eliminated);

}

Candidate* STVVoting::tieBreaker(std::vector<Candidate*> tiedCandidates) {
    Candidate* minCand = tiedCandidates.front();
    for (Candidate* currCand : tiedCandidates) {
        // If the current candidate in the loop received their first ballot later (greater shuffle ID = later ballot) they should be eliminated instead
        // Use normal ID if shuffle is disabled
        if (this->shuffleEnabled) {
            if (currCand->getBallots().front()->getShuffleId() > minCand->getBallots().front()->getShuffleId()) {
                minCand = currCand;
            }
        } else {
            if (currCand->getBallots().front()->getId() > minCand->getBallots().front()->getId()) {
                minCand = currCand;
            }
        }
    }
    return minCand;