#ifndef AUDITLOGWRITER_H_
#define AUDITLOGWRITER_H_

#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <map>

class Ballot;
class Candidate;

class AuditLogWriter {
    private:
        /**
        * @brief Stores ballot distribution
        * 
        */
        std::vector<std::map<std::string, std::vector<int>>> ballotsPerRound;
        /**
         * @brief 
         * 
         */
        std::time_t date;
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
        void appendBallots(std::vector<Candidate*> candidateList);
        /**
         * @brief 
         * 
         * @param seats 
         * @param numCandidates 
         * @param electedList 
         * @param eliminatedList 
         * @param ballots 
         */
        void writeLog(int seats, int numCandidates, std::vector<Candidate*> electedList, std::vector<Candidate*> eliminatedList, std::vector<Ballot*> ballots);

};

#endif  // AUDITLOGWRITER_H_