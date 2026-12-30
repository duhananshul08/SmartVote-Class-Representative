
#include "candidate.h"
#include "utils.h"
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

vector<Candidate> load_candidates() {
    vector<Candidate> out;
    ifstream file(CANDIDATE_FILE);
    string line;

    while (static_cast<int>(out.size()) < MAX_CANDIDATES && getline(file, line)) {
        auto p1 = line.find('|');
        if (p1 == string::npos) continue;

        auto p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;

        try {
            Candidate c;
            c.id = stoi(line.substr(0, p1));
            c.name = line.substr(p1 + 1, p2 - p1 - 1);
            c.party = line.substr(p2 + 1);

            if (c.id > 0 && !c.name.empty() && !c.party.empty())
                out.push_back(c);

        } catch (...) {}
    }

    return out;
}

int add_candidate(const string& name, const string& party) {
    auto all = load_candidates();
    int next = 1;

    for (const auto& c : all) {
        if (c.name == name && c.party == party) return -1;
        if (c.id >= next) next = c.id + 1;
    }

    if (static_cast<int>(all.size()) >= MAX_CANDIDATES) return -2;

    ofstream f(CANDIDATE_FILE, ios::app);
    if (!f) return -2;

    f << next << '|' << name << '|' << party << '\n';

    return f ? next : -2;
}

void list_candidates() {
    auto all = load_candidates();

    if (all.empty()) {
        cout << "No candidates registered.\n";
        return;
    }

    cout << "\nRegistered candidates:\n";

    for (const auto& c : all)
        cout << "  " << c.id << ". " << c.name << " (" << c.party << ")\n";
}

void candidate_registration(int duration) {
    auto end = time(nullptr) + duration;

    cout << "\n=== CANDIDATE REGISTRATION ===\n";

    while (time_left(end) > 0) {
        cout << "\nTime left: " << time_left(end)
             << " seconds\nCommands: add / list / end / help / quit\ncmd> ";

        auto cmd = get_input();

        if (cmd == "add") {
            cout << "Candidate name: ";
            auto name = get_input();

            cout << "Party name: ";
            auto party = get_input();

            clean_field(name);
            clean_field(party);

            if (name.empty() || party.empty()) {
                cout << "Name and party are required.\n";
                continue;
            }

            int id = add_candidate(name, party);

            if (id == -1)
                cout << "Duplicate candidate under the same party.\n";
            else if (id == -2)
                cout << "Could not add candidate (file error or limit reached).\n";
            else
                cout << "Candidate added with ID " << id << ".\n";

        } 
        else if (cmd == "list")
            list_candidates();

        else if (cmd == "help")
            cout << "add: register candidate | list: show candidates | end: admin closes phase | quit: exit\n";

        else if (cmd == "end") {
            cout << "Admin password: ";

            if (get_input() == ADMIN_PASSWORD) {
                cout << "Registration ended.\n";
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
        cout << "Candidate registration time expired.\n";
}