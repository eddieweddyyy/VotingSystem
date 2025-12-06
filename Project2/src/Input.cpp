#include "Input.h"

Input::Input(){
    ballots = {};
    candidates = {};
}

Input::~Input(){
    if (election != nullptr) {
        delete election;
        election = nullptr;
    }
}

void Input::chooseElectionType(std::string type){

    if (election != nullptr) {
        delete election;
        election = nullptr;
    }

    if (type.rfind("STV", 0) == 0){
        int numCandidates = candidates.size();
        election = new STVVoting(numSeats, numCandidates);
    }
    else if(type.rfind("PV", 0) == 0){
        election = new PluralityVoting(numSeats);
    }
    else{
        election = new MunicipalVoting(numSeats);
    }
}

void Input::loadBallots(std::vector<std::string> ballotFiles){
    int i = -1;
    BallotFileReader fileReader = BallotFileReader(ballotFiles[0]);
    for(std::string ballotFile : ballotFiles){
        fileReader.setBallotFileName(ballotFile);
        i = fileReader.read(i);
        std::vector<Ballot*> newBallots = fileReader.getBallots();
        ballots.insert(ballots.end(), newBallots.begin(), newBallots.end());
        if (candidates.empty()){
            candidates = fileReader.getCandidates();
        }
    }
    inputSeats(fileReader.getNumSeats());
    chooseElectionType(fileReader.getElectionType());
    std::vector<Ballot*> invalidBallots = fileReader.getInvalidBallots();

    STVBallotErrorWriter errorWriter = STVBallotErrorWriter();
    errorWriter.writeLog(invalidBallots, candidates.size());
}

void Input::inputSeats(int seatNum){
    numSeats = seatNum;
}

void Input::runElection(){
    election->calculateWinners(ballots, candidates);
}

std::string Input::displayResults(){
    return election->displayResults();
}

VotingAlgorithm* Input::getElection(){
    return election;
}

std::vector<Ballot*> Input::getBallots(){
    return ballots;
}
std::vector<Candidate*> Input::getCandidates(){
    return candidates;
}

int Input::getSeats(){
    return numSeats;
}