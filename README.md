# SmartVote: College Class Representative Election

## Website

SmartVote is a website for electing a college Class Representative (CR). It lives in the `website/` folder.
Unzip the project, keep `index.html`, `style.css` and `app.js` together, and open `index.html` (no server needed).

### Features
- Separate **Admin login** and **Student login** tabs.
- Candidates are registered with a name and a one-line manifesto.
- Students are registered with a class roll number (1–100), name and college roll number.
- Students log in with their class roll number; the college roll number is the password.
- One vote per student, with timed phases and results showing the winner or a tie.

### How to run an election
1. Log in as admin (default password `admin123`).
2. Set the registration times and start the election.
3. Add candidates, then register students.
4. Start voting. Students use the Student login tab, one at a time on the same computer.
5. When voting ends, log in as admin to see the results.

Change `PW`, `MIN` and `MAX` at the top of `website/app.js` to set the admin password and class roll number range.

### Limitations
Data is stored unencrypted in one browser. College roll numbers can be known to classmates, so this is a class demo and not a secure election system.
The C++ program in this folder is the earlier version and does not share data with the website.

## Earlier C++ version

### Features
- Admin login and configurable time limits for candidate registration, voter registration, and voting.
- Candidate registration with automatically assigned IDs and duplicate prevention.
- Voter registration with six-digit IDs restricted to **798800–799000**.
- Persistent one-vote-per-voter checking across program restarts.
- Results with total votes, winner/tie detection, and an ASCII vote chart.
- Plain-text storage files are created automatically in the program's working directory.

### Default admin password
`admin123`

Change `ADMIN_PASSWORD` in `config.h` before using the project.

### Build on Windows (MinGW-w64)
Open Command Prompt or PowerShell in this folder and run:

```bat
g++ -std=c++17 -Wall -Wextra main.cpp utils.cpp storage.cpp candidate.cpp voter.cpp voting.cpp results.cpp -o voting.exe
```

Then run:

```bat
.\voting.exe
```

### Build on Linux / macOS
```sh
make
./voting
```

### Data files
- `candidates.txt`: `candidate_id|name|party`
- `voters.txt`: `voter_id|name`
- `ballots.txt`: `voter_id|candidate_id`

**Important:** Back up these files to preserve election records. Do not edit `ballots.txt` manually. This is an educational project, not a secure production election platform.
