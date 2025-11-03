#include "AuditLogWriter.h"
#include "Candidate.h"
#include "Ballot.h"

AuditLogWriter::AuditLogWriter() {
    date = std::time(nullptr);
}

void AuditLogWriter::appendBallots(std::vector<Candidate*> candidateList) {
    ballotsPerRound.push_back(candidateList);
}

void AuditLogWriter::writeLog(int seats, int numCandidates, std::vector<Candidate*> electedList, std::vector<Candidate*> eliminatedList, std::vector<Ballot*> ballots) {
    //make filename with date
    std::stringstream ss;
    ss << "SRSElection_" << std::put_time(std::localtime(&date), "%Y%m%d_%H%M");
    std::string fileName = ss.str();

    //Make sure that a file with the same name doesn’t already exist
    int i = 1;
    std::string newFileName = fileName + ".txt";
    std::ifstream test(newFileName);

    while (test.good()) {
        test.close();
        newFileName = fileName + "_" + std::to_string(i) + ".txt";
        test.open(newFileName);
        i++;
    }

    //create file
    std::ofstream newFile(newFileName);

    //write file
    newFile << "SRS Election" << std::endl;
    newFile << std::put_time(std::localtime(&date), "%Y-%m-%d") << std::endl;

    // Writing all candidate names
    for (Candidate* cand : electedList) {
        auto [name, party] = cand->getInfo();
        newFile << name <<", "<< party<< std::endl;
    } 

    for (Candidate* cand : eliminatedList) {
        auto [name, party] = cand->getInfo();
        newFile << name <<", "<< party<< std::endl;
    } 

    newFile << "Total number of candidates: " << numCandidates << std::endl;
    newFile << "Seats to be filled by election: " << seats << std::endl;

    //Writing the elected candidates in order they were elected
    newFile << "Elected candidates:" << std::endl;
    for (Candidate* cand : electedList) {
        auto [name, party] = cand->getInfo();
        newFile << name <<", "<< party<< std::endl;
    } 

    //Writing the eliminated candidates in order they were eliminated
    newFile << "Eliminated candidates:" << std::endl;
    for (Candidate* cand : eliminatedList) {
        auto [name, party] = cand->getInfo();
        newFile << name <<", "<< party<< std::endl;
    } 
    int numTimesSame = 0;
    int count = 0;
    //Ensure that there is at least one ballot in the first few that is out of order to write the ballot order to the file
    for (Ballot* ballot: ballots) {
        if (count >= 10) {
            break;
        }
        if (ballot->getId() == ballot->getShuffleId()) {
            numTimesSame++;
        }
        count++;
    }
    if (numTimesSame != 10) {
        if (!ballots.empty()) {
            newFile << ballots[0]->getId(); 
            for (size_t j = 1; j < ballots.size(); j++) {
                newFile << ", " << ballots[j]->getId();
            }
        }
        newFile << std::endl;
    }

    // Write ballot into the file according to each round
    for (size_t k = 0; k < ballotsPerRound.size(); k++) {
        newFile << "Round" << (k + 1) << std::endl;
        for (Candidate* cand : ballotsPerRound[k]) {
            auto [name, party] = cand->getInfo();
            std::vector<Ballot*> cand_ballot = cand->getBallots();
            newFile << name << ", " << party << ": ";
            if (!cand_ballot.empty()) {
                newFile << cand_ballot[0]->getId(); 
                for (size_t a = 1; a < cand_ballot.size(); a++) {
                    // 3. Print the comma *before* the ID
                    newFile << ", " << cand_ballot[a]->getId(); 
                }
            }
            newFile << std::endl;
        }
    }
    newFile.close();
}