#include "STVVoting.h"
#include "Ballot.h"
#include "Candidate.h"
#include "AuditLogWriter.h"

class STVVoting {
    protected int seats;
    protected int numBallots;
    protected int candidateCount;
    private AuditLogWriter audit;
    private bool shuffleEnabled;

    public:

        STVVoting(int seatNum, int candNum) {
            this->seats = seatNum;
            this->candidateCount = candNum;
            this->shuffleEnabled = false;
            this->candidates = std::vector<Candidate*>();
            this->winners = std::vector<Candidate*>();
            this->eliminated = std::vector<Candidate*>();
        }

        void eliminateCandidate() {
            Canidate* minCand = this->candidates.front()
            for (Candidate* currCand : this->candidates) {
                if (currCand->getNumBallots() < minCand->getNumBallots()) {
                    minCand = currCand;
                } else if (currCand->getNumBallots() == minCand->getNumBallots()) {
                    std::vector<Candidate*> tied = {minCand, currCand};
                    minCand = tieBreaker(tied);
                }
            }

            minCand->removeBallots();
            this->eliminated.push_back(minCand);
        }

        std::string displayResults() {
            std::string display =   "---STV Election Results---\n" + 
                                    "Total Ballots: " + std::to_string(this->numBallots) + "\n"
                                    "Number of Seats: " + std::to_string(this->seats) + "\n"
                                    "Number of Candidates " + std::to_string(this->candidateCount) + "\n\n"

            display += "Elected Candidates:\n"
            int i = 1;
            for (Candidate* currWinner : this->winners) {
                std::tuple<std::string, std::string> candidateTuple = currWinner->getInfo();
                display += std::to_string(i) + ". " + std::get<0>(candidateTuple) + " of the " + std::get<1>(candidateTuple) + " Party.\n"
                i++;
            }
            
            display += "\nEliminated Candidates:\n"
            i = 1;
            for (Candidate* currElim : this->eliminated) {
                candidateTuple = elimIter->getInfo();
                display += std::to_string(i) + ". " + std::get<0>(candidateTuple) + " of the " + std::get<1>(candidateTuple) + " Party.\n"
                i++;
            }
            return display
        }

        void generateAuditLog(std::vector<Ballot*> ballots) {
            audit.writeLog(seats, candidateCount, winners, eliminated, ballots);
        }

        std::vector<Ballot*> shuffleBallots(std::vector<Ballot*> ballots) {
            std::mt19937 rand;

            std::shuffle(ballots.begin(), ballots.end(), rand);
                        
            unsigned long int i = 1;
            for(Ballot* currBallot : ballots) {
                currBallot->setShuffleID(i);
                i++;
            }
            return ballots;
        }

        void enableShuffle() {
            this->shuffleEnabled = true;
        }

        void disableShuffle() {
            this->shuffleEnabled = false;
        }

        std::tuple<std::vector<Candidate*>, std::vector<Candidate*>>
        calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidates) {

            numBallots = ballots.size()
            int droop = calcDroopQuota(this->seats, this->numBallots)

            if (this->shuffleEnabled) {
                ballots = shuffleBallots(ballots);
            }

            while (this->winners.size() + this->eliminated.size() < this->candidateCount) {

                for (Ballot* currBallot : ballots) {
                    bool not_allowed = true;

                    // ensure current highest ranked candidate on ballot is not already elected or eliminated
                    while (not_allowed) {
                        std::tuple<std::string, std::string> candidateTuple = currBallot->getCandidate();
                        Candidate* cand = findCandidate(candidateTuple);

                        // if (std::find(winners.begin(), winner.end(), cand)) {
                        //     not_allowed = false;
                        //     winner_ballot = true; 
                        // } else 
                        if (std::find(this->eliminated.begin(), this->eliminated.end(), cand) != this->eliminated.end()) {
                            ballot.popCandidate();
                        } else {
                            not_allowed = false;
                        }
                    }

                    int num_ballots_received = 0;
                    num_ballots_received = cand->addBallot(currBallot);

                    if num_ballots_received >= droop {
                        electCandidate(cand);
                        // remove all ballots assigned to that candidate from the pool
                        for (Ballot* candCurrBallot : cand->getBallots()) {
                            ballots.remove(candCurrBallot);
                        }
                    }
                }

                // record current ballot distribution
                audit.appendBallots(candidates);

                // eliminate Candidate with fewest votes
                eliminateCandidate();

            }
            
            generateAuditLog(ballots)

            return make_tuple(this->winners, this->eliminated);

        }

            protected:
        Candidate* tieBreaker(std::vector<Candidate*> tiedCandidates) {
            minCand = tiedCandidates.front();
            for (Candidate* currCand : tiedCandidates) {
                // If the current candidate in the loop received their first ballot later (greater shuffle ID = later ballot) they should be eliminated instead
                if (currCand->getBallots().front()->getShuffleID() > minCand->getBallots.front()->getShuffleID()) {
                    minCand = currCand;
                }
            }
            return minCand;
        }

    private:
        int calcDroopQuota(int numSeats, int ballotNum) {
            return floor(static_cast<float>(ballotNum) / static_cast<float>((numSeats + 1))) + 1
        }
};