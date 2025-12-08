#include "STVBallotErrorWriter.h"
#include "Ballot.h"
#include "Candidate.h"

STVBallotErrorWriter::STVBallotErrorWriter() {
    this->date = std::time(nullptr);
}

void STVBallotErrorWriter::writeLog(std::vector<Ballot*> invalidBallots, int numCandidates) {
    if (numCandidates <= 0) {
        // If numCandidates is 0 there cannot be ballots with less than 60% of candidates ranked, so something must have gone wrong; just do nothing & return.
        return;
    }
    //make filename with date
    std::stringstream ss;
    ss << "STVBallotErrors" << std::put_time(std::localtime(&date), "%Y%m%d_%H%M");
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
    newFile << "INVALID STV BALLOTS" << std::endl;
    newFile << std::put_time(std::localtime(&date), "%Y-%m-%d") << "\n" << std::endl;

    // Write ballot into the file according to each round
    for (size_t i = 0; i < invalidBallots.size(); i++) {
        // 1. Cand (Party), Cand (Party), Cand (Party). x% of total candidates (numCandidates) ranked
        newFile << (i + 1) << ". ";
        
        for (Candidate* cand : invalidBallots[i]->getCandidates()) {
            newFile << cand->getName() << " (" << cand->getParty() << ")";
            if (cand != invalidBallots[i]->getCandidates().back()) {
                newFile << ", ";
            }
        }
        newFile << ". ";
        
        float percent = (static_cast<float>(invalidBallots[i]->getCandidates().size()) / static_cast<float>(numCandidates)) * 100;
        newFile << std::setprecision(4) << percent << "% of total candidates (" << std::to_string(numCandidates) << ") ranked." << std::endl;
    }
    newFile.close();
}