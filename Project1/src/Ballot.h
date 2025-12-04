#ifndef BALLOT_H
#define BALLOT_H

#include <vector>
#include <string>

class Candidate;

class Ballot {
    private:
        int id;
        int shuffleId;
        std::vector<Candidate*> candidates;

    public:
        /**
         * @brief Create a new Ballot object
         * 
         * @param id The id of the ballot
         * @param candidates The ordered-by-rank candidates of the ballot.
         */
        Ballot(int id, std::vector<Candidate*> candidates);

        /**
         * @brief Get the id of the Ballot.
         * 
         * @return int 
         */
        int getId();

        /**
         * @brief Get the shuffle id object
         * 
         * @return int 
         */
        int getShuffleId();

        /**
         * @brief Set the shuffle id object
         * 
         * @param shuffleId 
         */
        void setShuffleId(int shuffleId);

        /**
         * @brief Get the highest ranked Candidate object on this ballot.
         * 
         * Returns a null pointer if none.
         * 
         * @return Candidate* 
         */
        Candidate* getCandidate();

        /**
         * @brief Pop the highest ranked Candidate object on this ballot and return it.
         * 
         * Returns a null pointer if none.
         * 
         * @return Candidate* 
         */
        Candidate* popCandidate();

        /**
         * @brief Get the candidates object
         * 
         * @return std::vector<Candidate*>
         */
        std::vector<Candidate*> getCandidates();
};

#endif

