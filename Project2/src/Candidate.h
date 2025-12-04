#ifndef CANDIDATE_H
#define CANDIDATE_H

// TODO: Doxygen 

#include <vector>
#include <tuple>
#include <string>

class Ballot;

class Candidate {
    private:
        std::string name;
        std::string party;
        std::vector<Ballot*> ballots;
        int numBallots;

    public:
        /**
         * @brief Creates a new Candidate object with no assigned ballots.
         * @param name The name of this candidate.
         * @param party The party of this candidate.
         */
        Candidate(std::string name, std::string party);

        /**
         * @brief Get the candidate's name and party as a tuple, respectively.
         * @return std::tuple<std::string, std::string> 
         */
        std::tuple<std::string, std::string> getInfo();

        /**
         * @brief Get the candidate's name.
         * @return std::string
         */
        std::string getName();

        /**
         * @brief Get the candidate's party
         * @return std::string 
         */
        std::string getParty();

        /**
         * @brief Get the number of ballots currently assigned this candidate.
         * @return int 
         */
        int getNumBallots();

        /**
         * @brief Assign a ballot to this candidate.
         * @param ballot 
         * @return int 
         */
        int addBallot(Ballot* ballot);

        /**
         * @brief Get the ballots currently assigned to this candidate.
         * @return std::vector<Ballot*> 
         */
        std::vector<Ballot*> getBallots();

        /**
         * @brief Remove all ballots currently assigned to this candidate and return them.
         * @return std::vector<Ballot*> The removed ballots.
         */
        std::vector<Ballot*> removeBallots();
};


#endif
