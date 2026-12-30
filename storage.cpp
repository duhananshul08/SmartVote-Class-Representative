
#include "results.h"
#include "candidate.h"
#include "config.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

void show_results() {
    auto candidates = load_candidates();
    vector<int> counts(candidates.size(), 0);

    ifstream f(BALLOT_FILE);
    string line;

    while (getline(f, line)) {
        auto p = line.find('|');
        if (p == string::npos) continue;

        try {
            int id = stoi(line.substr(p + 1));

            for (size_t i = 0; i < candidates.size(); ++i) {
                if (candidates[i].id == id) {
                    ++counts[i];
                    break;
                }
            }
        } catch (...) {}
    }

    cout << "\n=== ELECTION RESULTS ===\n";

    if (candidates.empty()) {
        cout << "No candidates registered.\n";
        return;
    }

    int max_votes = 0, total_votes = 0;

    for (size_t i = 0; i < candidates.size(); ++i) {
        max_votes = max(max_votes, counts[i]);
        total_votes += counts[i];
    }

    for (size_t i = 0; i < candidates.size(); ++i) {
        cout << left << setw(24) << candidates[i].name
             << " (" << candidates[i].party << ") : "
             << counts[i] << " votes\n";
    }

    cout << "Total votes cast: " << total_votes << "\n";

    if (max_votes == 0) {
        cout << "No votes were cast.\n";
        return;
    }

    int winners = 0;

    for (int n : counts)
        if (n == max_votes) ++winners;

    if (winners > 1) {
        cout << "Result: TIE between ";

        bool first = true;

        for (size_t i = 0; i < candidates.size(); ++i) {
            if (counts[i] == max_votes) {
                if (!first) cout << ", ";

                cout << candidates[i].name;
                first = false;
            }
        }

        cout << " (" << max_votes << " votes each).\n";
    }
    else {
        for (size_t i = 0; i < candidates.size(); ++i) {
            if (counts[i] == max_votes)
                cout << "Winner: " << candidates[i].name
                     << " with " << max_votes << " votes!\n";
        }
    }

    cout << "\nVote distribution:\n";

    for (size_t i = 0; i < candidates.size(); ++i) {
        int bars = counts[i];

        if (max_votes > 40)
            bars = (counts[i] * 40) / max_votes;

        cout << left << setw(20) << candidates[i].name << " | ";

        for (int j = 0; j < bars; ++j)
            cout << '#';

        cout << " (" << counts[i] << ")\n";
    }
}
