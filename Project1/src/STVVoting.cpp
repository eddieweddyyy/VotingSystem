#include <iostream>
#include <list>
#include <tuple>
#include <string>
#include "Candidate.cpp"
#include "AuditLogWriter.cpp"

using namespace std;

class STVVoting {
  private:
    // Data member
    protected std::list<Candidate> winners;
    protected std::list<Candidate> eliminated;
    protected std::list<Candidate> candidates;
    protected int seats;
    protected int numBallots;
    protected int candidateCount;
    private AuditLogWriter audit;
    private bool shuffleEnabled;

    protected:
        Candidate tieBreaker(std::list<Candidate> tiedCandidates) {
            minCand = tiedCandidates.front();
            for (std::list<Candidate>::iterator candIter = ++(tiedCandidates.begin()); candIter != tiedCandidates.end(); ++candIter) {
                // If the current candidate in the loop received their first ballot later (greater shuffle ID = later ballot) they should be eliminated instead
                if (*candIter).getBallots().front().getShuffleID() > minCand.getBallots.front().getShuffleID() {
                    minCand = (*candIter);
                }
            }
            return minCand;
        }

    private:
        int calcDroopQuota(int numSeats, int ballotNum) {
            return floor(static_cast<float>(ballotNum) / static_cast<float>((numSeats + 1))) + 1
        }

    public:

        STVVoting(int seatNum, int candNum) {
            seats = seatNum;
            candidateCount = candNum;
            shuffleEnabled = false;
        }

        setSeats(int numSeats) {
            seats = numSeats
        }

        std::list<Candidate> getCandidateList() {
            return candidates
        }

        int getNumBallots() {
            return numBallots
        }

        void addCandidate(Candidate new_cand) {
            candidates.push_back(new_cand);
        }

        void electCandidate(Candidate cand) {
            winners.push_back(cand);
        }

        void eliminateCandidate() {
            Canidate minCand = candidates.front()
            for (std::list<Candidate>::iterator candIter = ++(candidates.begin()); candIter != candidates.end(); ++candIter) {
                if ((*candIter).getNumBallots() < minCand.getNumBallots()) {
                    minCand = (*candIter);
                } else if ((*candIter).getNumBallots() == minCand.getNumBallots()) {
                    list<Candidate> tied = {minCand, (*candIter)};
                    minCand = tieBreaker(tied);
                }
            }

            minCand.removeBallots();
            eliminated.push_back(minCand);
        }

        Candidate findCandidate(tuple<string, string> candidateTuple) {
            for (std::list<Candidate>::iterator candIter = candidates.begin(); candIter != candidates.end(); ++candIter) {
                if (*candIter).getInfo() == candidateTuple {
                    return (*candIter);
                }
            }
            return NULL;
        }

        void displayResults() {
            cout << "---STV Election Results---\n"
            cout << "Total Ballots: " << numBallots << "\n"
            cout << "Number of Seats: " << seats << "\n"
            cout << "Number of Candidates " << candidateCount << "\n\n"

            cout << "Elected Candidates:\n"
            int i = 1;
            for (std::list<Candidate>::iterator winIter = winners.begin(); winIter != winners.end(); ++winIter) {
                std::tuple<string, string> candidateTuple = (*winIter).getInfo();
                cout << i << ". " << std::get<0>(candidateTuple) << " of the " << std::get<1>(candidateTuple) << " Party."
                i++;
            }
            
            cout << "Eliminated Candidates:\n"
            i = 1;
            for (std::list<Candidate>::iterator elimIter = eliminated.begin(); elimIter != eliminated.end(); ++elimIter) {
                std::tuple<string, string> candidateTuple = (*elimIter).getInfo();
                cout << i << ". " << std::get<0>(candidateTuple) << " of the " << std::get<1>(candidateTuple) << " Party."
                i++;
            }
        }

        // void generateAuditLog() {
            
        // }

        std::list<Ballot> shuffleBallots(std::list<Ballot> ballots) {
            std::mt19937 rand;
            std::vector<Ballot> vecBallots(ballots.begin(), ballots.end());

            std::shuffle(vecBallots.begin(), vecBallots.end(), rand);

            std::copy(vecBallots.begin(), vecBallots.end(), ballots.begin())
            return ballots;
        }

        void enableShuffle() {
            shuffleEnabled = true;
        }

        void disableShuffle() {
            shuffleEnabled = false;
        }

        tuple<std::list<Candidate>, std::list<Candidate>>
        calculateWinners(std::list<Ballot> ballots, std::list<Candidate> candidates) {

            numBallots = ballots.size()
            int droop = calcDroopQuota(seats, numBallots)

            if (shuffleEnabled) {
                ballots = shuffleBallots(ballots);
            }

            while (winners.size() + eliminated.size() < candidateCount) {

                for (std::list<Ballot>::iterator ballotIter = ballots.begin(); ballotIter != ballots.end(); ++ballotIter) {
                    bool not_allowed = true;

                    // ensure current highest ranked candidate on ballot is not already elected or eliminated
                    while (not_allowed) {
                        std::tuple<string, string> candidateTuple = (*ballotIter).getCandidate();
                        Candidate cand = findCandidate(candidateTuple);

                        // if (std::find(winners.begin(), winner.end(), cand)) {
                        //     not_allowed = false;
                        //     winner_ballot = true; 
                        // } else 
                        if (std::find(eliminated.begin(), eliminated.end(), cand)) {
                            ballot.popCandidate();
                        } else {
                            not_allowed = false;
                        }
                    }

                    int num_ballots_received = 0;
                    num_ballots_received = cand.addBallot((*ballotIter));

                    if num_ballots_received >= droop {
                        electCandidate(cand);
                        // remove all ballots assigned to that candidate from the pool
                        for (std::list<Ballot>::iterator candBallotIter = cand.getBallots().begin(); candBallotIter != cand.getBallots().end(); ++ballotIter) {
                            ballots.remove((*candBallotIter));
                        }
                    }
                }

                // record current ballot distribution
                audit.appendBallots(candidates);

                // eliminate Candidate with fewest votes
                eliminateCandidate();

            }

            audit.writeLog(seats, candidateCount, winners, eliminated, ballots);

            return make_tuple(winners, eliminated);

        }

};