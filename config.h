#ifndef CONFIG_H
#define CONFIG_H
#include <string>
constexpr const char* CANDIDATE_FILE = "candidates.txt"; // id|name|party
constexpr const char* VOTER_FILE = "voters.txt";         // voter_id|name
constexpr const char* BALLOT_FILE = "ballots.txt";       // voter_id|candidate_id (one line per voter)
constexpr const char* ADMIN_PASSWORD = "admin123";
constexpr int VALID_VOTER_START = 798800;
constexpr int VALID_VOTER_END = 799000;
constexpr int MAX_CANDIDATES = 100;
struct Candidate { int id = 0; std::string name; std::string party; };
#endif
