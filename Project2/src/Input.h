#include <vector>
#include "Ballot.h"
#include "Candidate.h"
#include "VotingAlgorithm.h"
#include "BallotFileReader.h"
#include "STVVoting.h"
#include "PluralityVoting.h"
#include "MunicipalVoting.h"
#include "STVBallotErrorWriter.h"

#ifndef INPUT_H
#define INPUT_H

/**
 * @brief Connects UI to background logic to perform voting 
 */
class Input
{
    
public:
/**
 * @brief Create new Input object
 */
    Input();
    /**
     * @brief Deletes input object
     */
    ~Input();
    /**
     * @brief Determine if chosen election is STVVoting, Plurality, or MunicipalVoting election
     */
    void chooseElectionType(std::string type);
    /**
     * @brief Read the ballot information from the given ballot files and save them as Ballot
     * @param ballotFiles list of ballot file names
     */
    void loadBallots(std::vector<std::string> ballotFiles);
    /**
     * @brief Set up the number of seats in the election
     * @param seatNum number of seats given by the ballot file
     */
    void inputSeats(int seatNum);
    /**
     * @brief Run the election based on set information
     */
    void runElection();
    /**
     * @brief Get the election
     */
    VotingAlgorithm* getElection();
    /**
     * @brief return the string that shows the results of the election
     */
    std::string displayResults();
    /**
     * @brief return the ballot list
     */
    std::vector<Ballot*> getBallots();
    /**
     * @brief return the candidate list
     */
    std::vector<Candidate*> getCandidates();

    /**
     * @brief return the number of seats
     */
    int getSeats();

private:
/**
 * @brief list of the ballots read in from loadBallots
 */
    std::vector<Ballot*> ballots;
/**
 * @brief Election that will be run by runElection
 */
    VotingAlgorithm* election;
    /**
     * @brief candidates in the given election, found through loadBallots
     */
    std::vector<Candidate*> candidates;
    /**
     * @brief number of seats in election
     */
    int numSeats;
};

#endif