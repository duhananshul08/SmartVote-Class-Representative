
#include "voter.h"
#include "config.h"
#include "utils.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

using namespace std;

bool voter_exists(const string& id) {
    ifstream f(VOTER_FILE);
    string line;

    while (getline(f, line)) {
        auto p = line.find('|');

        if (p != string::npos && line.substr(0, p) == id)
            return true;
    }

    return false;
}

bool add_voter(const string& id, const string& name) {
    ofstream f(VOTER_FILE, ios::app);

    if (!f) return false;

    f << id << '|' << name << '\n';

    return static_cast<bool>(f);
}

void list_voters() {
    ifstream f(VOTER_FILE);
    string line;
    bool any = false;

    cout << "\nRegistered voters:\n";

    while (getline(f, line)) {
        auto p = line.find('|');

        if (p == string::npos) continue;

        cout << "  " << line.substr(0, p)
             << " : " << line.substr(p + 1) << "\n";

        any = true;
    }

    if (!any)
        cout << "No voters registered.\n";
}

void voter_registration(int duration) {
    auto end = time(nullptr) + duration;

    cout << "\n=== VOTER REGISTRATION ===\n";

    while (time_left(end) > 0) {
        cout << "\nTime left: " << time_left(end)
             << " seconds\nCommands: reg / list / end / help / quit\ncmd> ";

        auto cmd = get_input();

        if (cmd == "reg") {
            cout << "Voter ID (6 digits): ";
            auto id = get_input();

            cout << "Voter name: ";
            auto name = get_input();

            clean_field(name);

            if (!is_six_digit_id(id) || name.empty()) {
                cout << "Enter a valid 6-digit ID and non-empty name.\n";
                continue;
            }

            int n = stoi(id);

            if (n < VALID_VOTER_START || n > VALID_VOTER_END) {
                cout << "Voter ID must be between "
                     << VALID_VOTER_START << " and "
                     << VALID_VOTER_END << ".\n";
                continue;
            }

            if (voter_exists(id)) {
                cout << "Voter ID already registered.\n";
                continue;
            }

            cout << (add_voter(id, name)
                ? "Voter registered successfully.\n"
                : "Could not save voter.\n");
        }
        else if (cmd == "list")
            list_voters();

        else if (cmd == "help")
            cout << "reg: register voter | list: show voters | end: admin closes phase | quit: exit\n";

        else if (cmd == "end") {
            cout << "Admin password: ";

            if (get_input() == ADMIN_PASSWORD) {
                cout << "Voter registration ended.\n";
                break;
            }

            cout << "Incorrect password.\n";
        }
        else if (cmd == "quit")
            exit(0);

        else
            cout << "Unknown command.\n";
    }

    if (time_left(end) == 0)
        cout << "Voter registration time expired.\n";
}
