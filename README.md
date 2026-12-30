# Console-Based Voting System (C++17)

## Features
- Admin login and configurable time limits for candidate registration, voter registration, and voting.
- Candidate registration with automatically assigned IDs and duplicate prevention.
- Voter registration with six-digit IDs restricted to **798800–799000**.
- Persistent one-vote-per-voter checking across program restarts.
- Results with total votes, winner/tie detection, and an ASCII vote chart.
- Plain-text storage files are created automatically in the program's working directory.

## Default admin password
`admin123`

Change `ADMIN_PASSWORD` in `config.h` before using the project.

## Build on Windows (MinGW-w64)
Open Command Prompt or PowerShell in this folder and run:

```bat
g++ -std=c++17 -Wall -Wextra main.cpp utils.cpp storage.cpp candidate.cpp voter.cpp voting.cpp results.cpp -o voting.exe
```

Then run:

```bat
.\voting.exe
```

## Build on Linux / macOS
```sh
make
./voting
```

## Data files
- `candidates.txt`: `candidate_id|name|party`
- `voters.txt`: `voter_id|name`
- `ballots.txt`: `voter_id|candidate_id`

**Important:** Back up these files to preserve election records. Do not edit `ballots.txt` manually. This is an educational console project, not a secure production election platform.


## Website version

A browser version of this voting system lives in the `website/` folder.
Open `website/index.html` in any browser (no server needed).
It keeps the same flow: admin setup, candidate registration, voter registration,
timed voting, and results. Admin password and ID range are constants at the top of `website/app.js`.
