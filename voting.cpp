
#include "voting.h"
#include "candidate.h"
#include "config.h"
#include "utils.h"
#include "voter.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

bool has_voted(const string& voter_id) {
    ifstream f(BALLOT_FILE);
    string line;

    while (getline(f, line)) {
        auto p = line.find('|');

        if (p != string::npos && line.substr(0, p) == voter_id)
            return true;
    }

    return false;
}

bool cast_vote(const string& voter_id, int candidate_id) {
    // One ballot record stores voter and candidate together, preventing a vote
    // from being counted without also recording that the voter has voted.

    if (has_voted(voter_id)) return false;

    ofstream f(BALLOT_FILE, ios::app);

    if (!f) return false;

    f << voter_id << '|' << candidate_id << '\n';
    f.flush();

    return static_cast<bool>(f);
}

void voting_phase(int duration) {
    auto candidates = load_candidates();

    if (candidates.empty()) {
        cout << "No candidates available; voting skipped.\n";
        return;
    }

    auto end = time(nullptr) + duration;

    cout << "\n=== VOTING PHASE ===\n";

    while (time_left(end) > 0) {
        cout << "\nTime left: " << time_left(end)
             << " seconds\nCommands: vote / list / voters / end / help / quit\ncmd> ";

        auto cmd = get_input();

        if (cmd == "list") {
            list_candidates();
            continue;
        }

        if (cmd == "voters") {
            list_voters();
            continue;
        }

        if (cmd == "help") {
            cout << "vote: cast your vote | list: candidates | voters: registered voters | end: admin closes phase\n";
            continue;
        }

        if (cmd == "quit")
            exit(0);

        if (cmd == "end") {
            cout << "Admin password: ";

            if (get_input() == ADMIN_PASSWORD) {
                cout << "Voting ended by admin.\n";
                break;
            }

            cout << "Incorrect password.\n";
            continue;
        }

        if (cmd != "vote") {
            cout << "Unknown command.\n";
            continue;
        }

        cout << "Voter ID: ";
        auto voter_id = get_input();

        if (!is_six_digit_id(voter_id)) {
            cout << "Voter ID must be six digits.\n";
            continue;
        }

        int n = stoi(voter_id);

        if (n < VALID_VOTER_START || n > VALID_VOTER_END) {
            cout << "Voter ID is outside the valid range.\n";
            continue;
        }

        if (!voter_exists(voter_id)) {
            cout << "Voter is not registered.\n";
            continue;
        }

        if (has_voted(voter_id)) {
            cout << "This voter has already voted.\n";
            continue;
        }

        list_candidates();

        cout << "Enter candidate ID: ";
        int id = positive_int(get_input());

        auto it = find_if(candidates.begin(), candidates.end(),
            [id](const Candidate& c) {
                return c.id == id;
            });

        if (it == candidates.end()) {
            cout << "Invalid candidate ID.\n";
            continue;
        }

        if (cast_vote(voter_id, id))
            cout << "Vote recorded successfully for " << it->name << ".\n";
        else
            cout << "Could not record vote. No vote was confirmed.\n";
    }

    if (time_left(end) == 0)
        cout << "Voting time expired.\n";
}
