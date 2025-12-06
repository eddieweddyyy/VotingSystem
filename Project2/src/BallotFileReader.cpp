#include "BallotFileReader.h"
#include "Ballot.h"
#include "Candidate.h"
#include <iostream>

BallotFileReader::BallotFileReader(std::string ballotFileName) {
    this->ballotFileName = ballotFileName;
    this->numSeats = 0;
    this->electionType = "";
}

std::vector<Ballot*> BallotFileReader::getBallots() {
    return ballots;
}

std::vector<Candidate*> BallotFileReader::getCandidates() {
    return candidates;
}

std::string BallotFileReader::getElectionType() {
    return electionType;
}

int BallotFileReader::getNumSeats() {
    return numSeats;
}

std::string cleanLine(std::string line) {
    // Remove ALL types of whitespace from end, including \r\n
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || 
           line.back() == ' ' || line.back() == '\t')) {
        line.pop_back();
    }
    return line;
}

int BallotFileReader::read(int ballotId) {
    std::ifstream ballotFile(ballotFileName);
    std::string line;

    // 1. Read election type
    getline(ballotFile, line);
    line = cleanLine(line);
    this->electionType = line;

    // 2. Read number of seats
    getline(ballotFile, line);
    line = cleanLine(line);
    try {
        this->numSeats = stoi(line);
    } catch (const std::invalid_argument& e) {
        throw std::invalid_argument("Invalid number format: '" + line + "'");
    }
    

    // 3. Read candidates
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

    // 4. Read ballots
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

        ballots.push_back(new Ballot(ballotId, actualCandidates));
        ballotId++;
    }

    return ballotId;
}
