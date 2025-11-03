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
     * @return Candidate* 
     */
    virtual Candidate* tieBreaker(std::vector<Candidate*> tiedCandidates) = 0;
    
    /**
     * @brief Find a candidate by name and party
     * 
     * @param name 
     * @param party 
     * @return Candidate* 
     */
    Candidate* findCandidate(const std::string& name, const std::string& party);
    
    /**
     * @brief Move a candidate to the winners list
     * 
     * @param candidate 
     */
    void electCandidate(Candidate* candidate);
    
    // Move a candidate to the eliminated list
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
     * @brief Returns tuple of (winners, eliminated)
     * 
     * @param ballots 
     * @param candidates 
     * @return std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> 
     */
    virtual std::tuple<std::vector<Candidate*>, std::vector<Candidate*>> calculateWinners(std::vector<Ballot*> ballots, std::vector<Candidate*> candidates) = 0;
    
    /**
     * @brief Get the Seats object
     * 
     * @return int 
     */
    int getSeats() const;

    /**
     * @brief Get the Candidate List object
     * 
     * @return std::vector<Candidate*> 
     */
    std::vector<Candidate*> getCandidateList() const;

    /**
     * @brief Get the Num Ballots object
     * 
     * @return int 
     */
    int getNumBallots() const;

    /**
     * @brief Get the Winners object
     * 
     * @return std::vector<Candidate*> 
     */
    std::vector<Candidate*> getWinners() const;

    /**
     * @brief Get the Eliminated object
     * 
     * @return std::vector<Candidate*> 
     */
    std::vector<Candidate*> getEliminated() const;
    
    /**
     * @brief Set the Seats object
     * 
     * @param numSeats 
     */
    void setSeats(int numSeats);
    
    /**
     * @brief Displays the result and returns the string of what should be displayed
     * 
     * @return std::string
     */
    virtual std::string displayResults() = 0;
};


#endif  // VOTINGALGORITHM_H_