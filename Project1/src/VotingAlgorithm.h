#ifndef VOTINGALGORITHM_H_
#define VOTINGALGORITHM_H_

#include <vector>
#include <string>
#include <utility>
#include "Candidate.h"
#include "Ballot.h"

/**
 * @brief Abstract base class (interface) for voting algorithms
 * 
 */
class VotingAlgorithm {
protected:
    /**
     * @brief Protected member variables accessible to derived classes
     * 
     */
    std::vector<Candidate*> winners;
    std::vector<Candidate*> eliminated;
    std::vector<Candidate*> candidates;
    int seats;
    int numBallots;
    int candidateCount;
    
    /**
     * @brief Different algorithms have different tiebreaking rules
     * 
     * @param tiedCandidates 
     * @return Candidate* winner among tied candidates
     */
    virtual Candidate* tieBreaker(std::vector<Candidate*> tiedCandidates) = 0;
    
    /**
     * @brief Find a candidate by name and party
     * 
     * @param name 
     * @param party 
     * @return Candidate* candidate to be found
     */
    Candidate* findCandidate(const std::string& name, const std::string& party);
    
    /**
     * @brief Move a candidate to the winners list
     * 
     * @param candidate 
     */
    void electCandidate(Candidate* candidate);
    
    /**
     * @brief Move a candidate to the eliminated list
     * 
     * @param candidate 
     */
    void eliminateCandidate(Candidate* candidate);

public:
    /**
     * @brief Construct a new Voting Algorithm object
     * 
     * @param numSeats 
     * @param ballotCount 
     */
    VotingAlgorithm(int numSeats, int ballotCount);
    
    /**
     * @brief Calculate winner based on the what voting algorithm is used
     * 
     * @param ballots 
     * @param candidates 
     * @return std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> tuple of (winners, eliminated)
     */
    virtual std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidates) = 0;
    
    /**
     * @brief Get the Seats object
     * 
     * @return int seats 
     */
    int getSeats() const;

    /**
     * @brief Get the Candidate List object
     * 
     * @return std::vector<Candidate*> list of candidates
     */
    std::vector<Candidate*> getCandidateList() const;

    /**
     * @brief Get the Num Ballots object
     * 
     * @return int number of ballots
     */
    int getNumBallots() const;

    /**
     * @brief Get the Winners object
     * 
     * @return std::vector<Candidate*> list of elected candidates
     */
    std::vector<Candidate*> getWinners() const;

    /**
     * @brief Get the Eliminated object
     * 
     * @return std::vector<Candidate*> list of eliminated candidates
     */
    std::vector<Candidate*> getEliminated() const;
    
    /**
     * @brief Set the Seats object
     * 
     * @param numSeats 
     */
    void setSeats(int numSeats);
    
    /**
     * @brief Displays the result of the election
     * 
     * @return std::string the string of what should be displayed
     */
    virtual std::string displayResults() = 0;
};


#endif  // VOTINGALGORITHM_H_