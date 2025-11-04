#include "Input.h"

Input::Input(){
    ballots = {};
    candidates = {};
}

void Input::chooseElectionType(std::string type){
    if (type.compare("STV") == 0){
        election = new STVVoting(0, 0);
    }
    else{
        election = new PluralityVoting(0);
    }
}

void Input::loadBallots(std::vector<std::string> ballotFiles){
    int i = -1;
    for(std::string ballotFile : ballotFiles){
        BallotFileReader fileReader = BallotFileReader(ballotFile);
        i = fileReader.read(i);
        std::vector<Ballot*> newBallots = fileReader.getBallots();
        ballots.insert(ballots.end(), newBallots.begin(), newBallots.end());
        if (candidates.empty()){
            candidates = fileReader.getCandidates();
        }
    }
}

void Input::inputSeats(int seatNum){
    election->setSeats(seatNum);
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