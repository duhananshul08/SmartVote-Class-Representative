
#include "config.h"
#include "utils.h"
#include "storage.h"
#include "candidate.h"
#include "voter.h"
#include "voting.h"
#include "results.h"
#include <iostream>

using namespace std;

int main() {
    init_storage();

    cout << "=============================================\n"
         << "       ADMIN CONTROLLED VOTING SYSTEM\n"
         << "       Persistent file-based storage\n"
         << "=============================================\n";

    cout << "Admin password: ";

    if (get_input() != ADMIN_PASSWORD) {
        cout << "Incorrect password. Program exiting.\n";
        return 1;
    }

    cout << "Admin login successful.\n";

    int candidate_time = 0, voter_time = 0;

    while (candidate_time <= 0 || voter_time <= 0) {
        cout << "Set candidate registration duration (seconds): ";
        candidate_time = positive_int(get_input());

        cout << "Set voter registration duration (seconds): ";
        voter_time = positive_int(get_input());

        if (candidate_time <= 0 || voter_time <= 0)
            cout << "Please enter positive whole numbers.\n";
    }

    candidate_registration(candidate_time);
    voter_registration(voter_time);

    cout << "\n=== VOTING TIME SETUP ===\nAdmin password: ";

    if (get_input() != ADMIN_PASSWORD) {
        cout << "Incorrect password. Voting phase will not start.\n";
    } 
    else {
        int voting_time = 0;

        while (voting_time <= 0) {
            cout << "Set voting duration (seconds): ";
            voting_time = positive_int(get_input());

            if (voting_time <= 0)
                cout << "Enter a valid positive integer.\n";
        }

        voting_phase(voting_time);
    }

    show_results();

    cout << "\nProcess complete. Thank you.\n";

    return 0;
}
