#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <algorithm> // For std::remove_if

using namespace std;

struct Player {
    string name;
    int id;
};

struct Team {
    int id;
    string name;
    int points;
    vector<Player> players;
};

struct Match {
    int id;
    int team1_id;
    int team2_id;
    string date;
    int winner;
};

void debug(const string& msg) {
    cerr << "DEBUG: " << msg << endl;
}

// Utility function to clear input buffer
void clear_input_buffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Utility function to trim whitespace and control characters
string trim(const string& str) {
    string result = str;
    // Remove leading and trailing whitespace, including \r, \n
    result.erase(result.begin(), find_if(result.begin(), result.end(), [](unsigned char ch) {
        return !isspace(ch) && ch != '\r' && ch != '\n';
    }));
    result.erase(find_if(result.rbegin(), result.rend(), [](unsigned char ch) {
        return !isspace(ch) && ch != '\r' && ch != '\n';
    }).base(), result.end());
    return result;
}

void save_teams(const vector<Team>& teams) {
    debug("Opening teams.txt for writing");
    ofstream out("teams.txt");
    if (!out.is_open()) {
        debug("Failed to open teams.txt for writing");
        return;
    }
    for (const auto& team : teams) {
        out << team.id << "|" << trim(team.name) << "|" << team.points << "|" << team.players.size();
        for (const auto& player : team.players) {
            out << "|" << player.id << "|" << trim(player.name);
        }
        out << "\n";
    }
    debug("Closing teams.txt after writing");
    out.close();
}

void load_teams(vector<Team>& teams) {
    debug("Opening teams.txt for reading");
    ifstream in("teams.txt");
    if (!in.is_open()) {
        debug("Failed to open teams.txt for reading");
        return;
    }
    string line;
    teams.clear();
    while (getline(in, line)) {
        line = trim(line);
        debug("Reading line from teams.txt: " + line);
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        Team team;

        try {
            getline(ss, token, '|');
            team.id = token.empty() ? 0 : stoi(token);
            debug("Parsed team id: " + to_string(team.id));
            getline(ss, token, '|');
            team.name = trim(token);
            debug("Parsed team name: " + team.name);
            getline(ss, token, '|');
            team.points = token.empty() ? 0 : stoi(token);
            debug("Parsed team points: " + to_string(team.points));
            getline(ss, token, '|');
            int num_players = token.empty() ? 0 : stoi(token);
            debug("Parsed number of players: " + to_string(num_players));

            for (int i = 0; i < num_players; i++) {
                Player player;
                getline(ss, token, '|');
                player.id = token.empty() ? 0 : stoi(token);
                debug("Parsed player id: " + to_string(player.id));
                getline(ss, token, '|');
                player.name = trim(token);
                debug("Parsed player name: " + player.name);
                team.players.push_back(player);
            }

            teams.push_back(team);
        } catch (const exception& e) {
            debug("Error parsing teams.txt line: " + line + " - " + e.what());
            continue;
        }
    }
    debug("Closing teams.txt after reading");
    in.close();
}

void save_matches(const vector<Match>& matches) {
    debug("Opening matches.txt for writing");
    ofstream out("matches.txt");
    if (!out.is_open()) {
        debug("Failed to open matches.txt for writing");
        return;
    }
    for (const auto& match : matches) {
        out << match.id << "|" << match.team1_id << "|" << match.team2_id << "|" << trim(match.date) << "|" << match.winner << "\n";
    }
    debug("Closing matches.txt after writing");
    out.close();
}

void load_matches(vector<Match>& matches) {
    debug("Opening matches.txt for reading");
    ifstream in("matches.txt");
    if (!in.is_open()) {
        debug("Failed to open matches.txt for reading");
        return;
    }
    string line;
    matches.clear();
    while (getline(in, line)) {
        line = trim(line);
        debug("Reading line from matches.txt: " + line);
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        Match match;

        try {
            getline(ss, token, '|');
            match.id = token.empty() ? 0 : stoi(token);
            debug("Parsed match id: " + to_string(match.id));
            getline(ss, token, '|');
            match.team1_id = token.empty() ? 0 : stoi(token);
            debug("Parsed team1_id: " + to_string(match.team1_id));
            getline(ss, token, '|');
            match.team2_id = token.empty() ? 0 : stoi(token);
            debug("Parsed team2_id: " + to_string(match.team2_id));
            getline(ss, token, '|');
            match.date = trim(token);
            debug("Parsed date: " + match.date);
            getline(ss, token, '|');
            match.winner = token.empty() ? 0 : stoi(token);
            debug("Parsed winner: " + to_string(match.winner));

            matches.push_back(match);
        } catch (const exception& e) {
            debug("Error parsing matches.txt line: " + line + " - " + e.what());
            continue;
        }
    }
    debug("Closing matches.txt after reading");
    in.close();
}

void add_team(vector<Team>& teams) {
    debug("Adding new team");
    Team team;
    team.id = teams.size() + 1;
    team.points = 0;
    debug("Waiting for team name input");
    string input;
    getline(cin, input);
    team.name = trim(input);
    debug("Received team name: " + team.name);
    teams.push_back(team);
    save_teams(teams);
}

void add_player(vector<Team>& teams) {
    debug("Entering add_player");
    int team_id;
    debug("Reading team_id");
    string input;
    getline(cin, input);
    team_id = stoi(trim(input));
    debug("Team_id received: " + to_string(team_id));

    bool found = false;
    for (auto& team : teams) {
        if (team.id == team_id) {
            found = true;
            debug("Current num_players: " + to_string(team.players.size()));
            Player player;
            player.id = team.players.size() + 1;
            debug("Reading player name");
            getline(cin, input);
            player.name = trim(input);
            debug("Raw input: \"" + player.name + "\"");
            team.players.push_back(player);
            debug("Updated num_players: " + to_string(team.players.size()));
            break;
        }
    }

    if (!found) {
        cout << "Error: Team not found" << endl;
        debug("Team not found for id: " + to_string(team_id));
        return;
    }

    save_teams(teams);
    cout << "Player added successfully" << endl;
    debug("Exiting add_player");
}

void add_match(vector<Match>& matches) {
    debug("Entering add_match");
    Match match;
    match.id = matches.size() + 1;
    string input;

    debug("Reading team1_id");
    getline(cin, input);
    match.team1_id = stoi(trim(input));
    debug("Received team1_id: " + to_string(match.team1_id));

    debug("Reading team2_id");
    getline(cin, input);
    match.team2_id = stoi(trim(input));
    debug("Received team2_id: " + to_string(match.team2_id));

    debug("Reading date");
    getline(cin, input);
    match.date = trim(input);
    debug("Received date: " + match.date);

    match.winner = 0; // Undecided
    matches.push_back(match);
    save_matches(matches);
    cout << "Match added successfully" << endl;
    debug("Exiting add_match");
}

void display_teams(const vector<Team>& teams) {
    debug("Entering display_teams");
    for (size_t i = 0; i < teams.size(); i++) {
        debug("Team " + to_string(i + 1) + " num_players: " + to_string(teams[i].players.size()));
        cout << "Team ID: " << teams[i].id << ", Name: " << teams[i].name << ", Points: " << teams[i].points;
        cout << ", Players: ";
        if (teams[i].players.empty()) {
            cout << "None";
        } else {
            for (size_t j = 0; j < teams[i].players.size(); j++) {
                cout << teams[i].players[j].name << " (ID: " << teams[i].players[j].id << ")";
                if (j < teams[i].players.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
    debug("Exiting display_teams");
}

void display_matches(const vector<Match>& matches) {
    debug("Entering display_matches");
    if (matches.empty()) {
        cout << "No matches found." << endl;
        debug("No matches to display");
        return;
    }
    for (size_t i = 0; i < matches.size(); i++) {
        cout << "Match ID: " << matches[i].id << ", Team: " << matches[i].team1_id << " vs " << matches[i].team2_id
             << ", Date: " << matches[i].date << ", Winner: " << matches[i].winner << endl;
    }
    debug("Exiting display_matches");
}

int main() {
    debug("Starting main");
    vector<Team> teams;
    vector<Match> matches;

    debug("Loading teams");
    load_teams(teams);
    debug("Loading matches");
    load_matches(matches);
    debug("Finished loading data");

    int choice;
    debug("Waiting for choice input");
    string input;
    getline(cin, input);
    choice = stoi(trim(input));
    debug("Choice received: " + to_string(choice));

    switch (choice) {
        case 1: add_team(teams); break;
        case 2: add_player(teams); break;
        case 3: add_match(matches); break;
        case 4: display_teams(teams); break;
        case 5: display_matches(matches); break;
        default: cout << "Invalid choice" << endl;
    }

    debug("Exiting main");
    return 0;
}