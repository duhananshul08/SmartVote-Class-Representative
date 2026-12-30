#ifndef VOTING_H
#define VOTING_H
#include <string>
bool has_voted(const std::string& voter_id);
bool cast_vote(const std::string& voter_id, int candidate_id);
void voting_phase(int duration);
#endif
