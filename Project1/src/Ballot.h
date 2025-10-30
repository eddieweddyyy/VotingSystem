/**
 * Ballot.h
 * Header file for the Ballot class, representing a single voter's ballot.
 * Cole Hansen
 */
#ifndef BALLOT_H
#define BALLOT_H

#include <list>
#include <tuple>
#include <string>

class Candidate;

class Ballot {
    private:
        int id;
        int shuffleId;
        std::list<std::tuple<std::string, std::string>> candidates;

    public:
        /**
         * @brief Construct a new Ballot object.
         * 
         * @param id the id of the ballot
         * @param candidates the sorted-by-priority list of this ballot's candidate choices.
         */
        Ballot(int id, std::list<std::tuple<std::string, std::string>> candidates);

        /**
         * @brief Get the id of the ballot.
         * 
         * @return int 
         */
        int getId();

        /**
         * @brief Get the shuffleId of the ballot,
         * 
         * @return int 
         */
        int getShuffleId();

        /**
         * @brief Get the highest priority candidate info from this ballot.
         * 
         * Will return a null pointer if none.
         * 
         * @return std::tuple<std::string, std::string>* the candidate's name and party.
         */
        std::tuple<std::string, std::string>* getCandidate();

        /**
         * @brief Get and remove the highest priority candidate info from this ballot.
         * 
         * Will return a null pointer if none.
         * 
         * @return std::tuple<std::string, std::string>* The candidate's name and party.
         */
        std::tuple<std::string, std::string>* popCandidate();
};

#endif

