#ifndef AUDITLOGWRITER_H_
#define AUDITLOGWRITER_H_

#include <list>
#include <string>
#include <ctime>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

class AuditLogWriter {
    private:
        /**
        * @brief 
        * 
        */
        std::list<std::list<Candidate*>> ballotsPerRound;
        /**
         * @brief 
         * 
         */
        std::time_t data;
    public:
        /**
         * @brief Construct a new Audit Log Writer object
         * 
         */
        AuditLogWriter();
        /**
         * @brief 
         * 
         * @param candidateList 
         */
        void appendBallots(std::list<Candidate*> candidateList);
        /**
         * @brief 
         * 
         * @param seats 
         * @param numCandidates 
         * @param electedList 
         * @param eliminatedList 
         * @param ballots 
         */
        void writeLog(int seats, int numCandidates, std::list<Candidate*> electedList, std::list<Candidate*> eliminatedList, std::list<Ballot*> ballots);

};

#endif  // AUDITLOGWRITER_H_