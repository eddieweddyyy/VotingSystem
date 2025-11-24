#include "BallotFileReader.h"
#include "Ballot.h"
#include "Candidate.h"

BallotFileReader::BallotFileReader(std::string ballotFileName) {
    this->ballotFileName = ballotFileName;
}

std::vector<Ballot*> BallotFileReader::getBallots() {
    return ballots;
}

std::vector<Ballot*> BallotFileReader::getInvalidBallots() {
    return invalidBallots;
}

std::vector<Candidate*> BallotFileReader::getCandidates() {
    return candidates;
}

int BallotFileReader::read(int ballotId) {
    std::ifstream ballotFile(ballotFileName);

    std::string line;
    getline(ballotFile, line);

    for (size_t i = 0; i < line.length(); i++) {
        std::string name = "";
        std::string party = "";
        // at left bracket, skip 1
        i++; 
        // read name until comma
        while (line[i] != ',') { 
            name += line[i];
            i++;
        }
        // at comma + space, skip 2
        i += 2;
        // read party until right bracket
        while (line[i] != ']') {
            party += line[i];
            i++;
        }
        // add our new candidate
        candidates.push_back(new Candidate(name, party));
        // at a comma, skip 1 for next iteration
        i += 1; 
    }

    while (getline(ballotFile, line)) {
        std::vector<Candidate*> ballotCandidates {};
        ballotCandidates.assign(candidates.size(), nullptr);

        // read in candidates to their ranked positions
        int candidateIndex = 0;
        for (int i = 0; i < line.size(); i++) {
            // read until next comma
            std::string read = "";
            while (line[i] != ',' && i < line.size()) {
                read += line[i];
                i++;
            }
            if (!read.empty()) {
                int rank = 0;
                try{
                    // add candidate at ranked position if we read one
                    rank = stoi(read);
                }catch (const std::invalid_argument&) {
                    // If invalid (like text), default to position order
                    rank = candidateIndex + 1;
                } catch (const std::out_of_range&) {
                    // If number is too large, clamp it to last rank
                    rank = candidates.size();
                }
                ballotCandidates[rank-1] = candidates.at(candidateIndex);

            }
            candidateIndex++;
        }

        // get rid of nulls
        std::vector<Candidate*> actualCandidates {};
        for (int i = 0; i < ballotCandidates.size(); i++) {
            if (ballotCandidates[i] != nullptr) {
                actualCandidates.push_back(ballotCandidates[i]);
            }
        }

        if ((getElectionType() == "STV") && ((static_cast<float>(actualCandidates.size()) / static_cast<float>(candidates.size())) < 0.6)) {
            // STV Ballot with less than 60% of candidates ranked
            invalidBallots.push_back(new Ballot(1, actualCandidates));
        } else {
            // Only add ballot if not invalid (or not STV, in which case we assume valid)
            ballots.push_back(new Ballot(ballotId, actualCandidates));
            ballotId++;
        }
    }

    return ballotId;
}
