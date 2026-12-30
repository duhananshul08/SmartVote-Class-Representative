
#include "storage.h"
#include "config.h"
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

static void ensure_file(const char* path) {
    ofstream file(path, ios::app);

    if (!file) {
        cerr << "File error: cannot open " << path << "\n";
        exit(1);
    }
}

void init_storage() {
    ensure_file(CANDIDATE_FILE);
    ensure_file(VOTER_FILE);
    ensure_file(BALLOT_FILE);
}
