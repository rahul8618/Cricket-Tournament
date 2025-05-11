const express = require('express');
const fs = require('fs').promises;
const path = require('path');
const app = express();
const port = 3000;

app.use(express.json());
app.use(express.static('.'));

// Serve index.html for the root route
app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'index.html'));
});

// Helper function to read teams from teams.txt
async function readTeams() {
    try {
        const data = await fs.readFile('teams.txt', 'utf8');
        if (!data.trim()) return [];
        const teams = [];
        const lines = data.trim().split('\n');
        for (const line of lines) {
            const parts = line.split('|');
            const teamId = parseInt(parts[0]);
            const name = parts[1];
            const points = parseInt(parts[2]);
            teams.push({ id: teamId, name, points });
        }
        return teams;
    } catch (error) {
        console.error('Error reading teams.txt:', error);
        return [];
    }
}

// Helper function to write teams to teams.txt
async function writeTeams(teams) {
    const lines = teams.map(team => `${team.id}|${team.name}|${team.points}`).join('\n');
    await fs.writeFile('teams.txt', lines);
}

// Helper function to read players from players.txt
async function readPlayers() {
    try {
        const data = await fs.readFile('players.txt', 'utf8');
        if (!data.trim()) return [];
        const players = [];
        const lines = data.trim().split('\n');
        for (const line of lines) {
            const [id, name, teamId, runs, wickets] = line.split('|');
            players.push({
                id: parseInt(id),
                name,
                teamId: parseInt(teamId),
                runs: parseInt(runs) || 0,
                wickets: parseInt(wickets) || 0
            });
        }
        return players;
    } catch (error) {
        console.error('Error reading players.txt:', error);
        return [];
    }
}

// Helper function to write players to players.txt
async function writePlayers(players) {
    const lines = players.map(player => `${player.id}|${player.name}|${player.teamId}|${player.runs}|${player.wickets}`).join('\n');
    await fs.writeFile('players.txt', lines);
}

// Helper function to read matches from matches.txt
async function readMatches() {
    try {
        const data = await fs.readFile('matches.txt', 'utf8');
        if (!data.trim()) return [];
        const matches = [];
        const lines = data.trim().split('\n');
        for (const line of lines) {
            const [id, team1Id, team2Id, winnerId] = line.split('|');
            matches.push({
                id: parseInt(id),
                team1Id: parseInt(team1Id),
                team2Id: parseInt(team2Id),
                winnerId: winnerId ? parseInt(winnerId) : null
            });
        }
        return matches;
    } catch (error) {
        console.error('Error reading matches.txt:', error);
        return [];
    }
}

// Helper function to write matches to matches.txt
async function writeMatches(matches) {
    const lines = matches.map(match => `${match.id}|${match.team1Id}|${match.team2Id}|${match.winnerId || ''}`).join('\n');
    await fs.writeFile('matches.txt', lines);
}

// GET endpoint to fetch teams and their players
app.get('/teams', async (req, res) => {
    try {
        const teams = await readTeams();
        const players = await readPlayers();

        // Map players to their respective teams
        const teamsWithPlayers = teams.map(team => {
            const teamPlayers = players.filter(player => player.teamId === team.id);
            return {
                ...team,
                players: teamPlayers
            };
        });

        res.json({ teams: teamsWithPlayers });
    } catch (error) {
        res.status(500).json({ error: 'Failed to load teams' });
    }
});

// POST endpoint to add a new team
app.post('/teams', async (req, res) => {
    try {
        const { name } = req.body;
        if (!name) {
            return res.status(400).json({ error: 'Team name is required' });
        }

        const teams = await readTeams();
        const newTeamId = teams.length > 0 ? Math.max(...teams.map(t => t.id)) + 1 : 1;
        const newTeam = { id: newTeamId, name, points: 0 };
        teams.push(newTeam);
        await writeTeams(teams);

        res.json({ message: 'Team added successfully', team: newTeam });
    } catch (error) {
        res.status(500).json({ error: 'Failed to add team' });
    }
});

// POST endpoint to add a new player
app.post('/players', async (req, res) => {
    try {
        const { name, teamId } = req.body;
        if (!name || !teamId) {
            return res.status(400).json({ error: 'Player name and team ID are required' });
        }

        const teams = await readTeams();
        const teamExists = teams.some(team => team.id === teamId);
        if (!teamExists) {
            return res.status(400).json({ error: 'Invalid team ID' });
        }

        const players = await readPlayers();
        const newPlayerId = players.length > 0 ? Math.max(...players.map(p => p.id)) + 1 : 1;
        const newPlayer = { id: newPlayerId, name, teamId, runs: 0, wickets: 0 };
        players.push(newPlayer);
        await writePlayers(players);

        res.json({ message: 'Player added successfully', player: newPlayer });
    } catch (error) {
        res.status(500).json({ error: 'Failed to add player' });
    }
});

// PUT endpoint to update player stats
app.put('/players/:id', async (req, res) => {
    try {
        const playerId = parseInt(req.params.id);
        const { runs, wickets } = req.body;
        if (runs === undefined || wickets === undefined || runs < 0 || wickets < 0) {
            return res.status(400).json({ error: 'Valid runs and wickets are required' });
        }

        const players = await readPlayers();
        const player = players.find(p => p.id === playerId);
        if (!player) {
            return res.status(404).json({ error: 'Player not found' });
        }

        player.runs = parseInt(runs);
        player.wickets = parseInt(wickets);
        await writePlayers(players);

        res.json({ message: 'Player stats updated successfully', player });
    } catch (error) {
        res.status(500).json({ error: 'Failed to update player stats' });
    }
});

// GET endpoint to fetch matches
app.get('/matches', async (req, res) => {
    try {
        const matches = await readMatches();
        const teams = await readTeams();
        const matchesWithTeams = matches.map(match => {
            const team1 = teams.find(t => t.id === match.team1Id);
            const team2 = teams.find(t => t.id === match.team2Id);
            const winner = match.winnerId ? teams.find(t => t.id === match.winnerId) : null;
            return {
                ...match,
                team1: team1 ? team1.name : 'Unknown',
                team2: team2 ? team2.name : 'Unknown',
                winner: winner ? winner.name : 'TBD'
            };
        });
        res.json({ matches: matchesWithTeams });
    } catch (error) {
        res.status(500).json({ error: 'Failed to load matches' });
    }
});

// POST endpoint to add a new match
app.post('/matches', async (req, res) => {
    try {
        const { team1Id, team2Id } = req.body;
        if (!team1Id || !team2Id || team1Id === team2Id) {
            return res.status(400).json({ error: 'Valid and different team IDs are required' });
        }

        const teams = await readTeams();
        const team1Exists = teams.some(team => team.id === team1Id);
        const team2Exists = teams.some(team => team.id === team2Id);
        if (!team1Exists || !team2Exists) {
            return res.status(400).json({ error: 'Invalid team ID' });
        }

        const matches = await readMatches();
        const newMatchId = matches.length > 0 ? Math.max(...matches.map(m => m.id)) + 1 : 1;
        const newMatch = { id: newMatchId, team1Id, team2Id, winnerId: null };
        matches.push(newMatch);
        await writeMatches(matches);

        res.json({ message: 'Match added successfully', match: newMatch });
    } catch (error) {
        res.status(500).json({ error: 'Failed to add match' });
    }
});

// PUT endpoint to update match winner and points
app.put('/matches/:id', async (req, res) => {
    try {
        const matchId = parseInt(req.params.id);
        const { winnerId } = req.body;
        if (!winnerId) {
            return res.status(400).json({ error: 'Winner ID is required' });
        }

        const matches = await readMatches();
        const match = matches.find(m => m.id === matchId);
        if (!match) {
            return res.status(404).json({ error: 'Match not found' });
        }

        if (winnerId !== match.team1Id && winnerId !== match.team2Id) {
            return res.status(400).json({ error: 'Winner must be one of the participating teams' });
        }

        match.winnerId = winnerId;
        await writeMatches(matches);

        // Update team points
        const teams = await readTeams();
        const winnerTeam = teams.find(t => t.id === winnerId);
        if (winnerTeam) {
            winnerTeam.points += 2; // Award 2 points to the winner
            await writeTeams(teams);
        }

        res.json({ message: 'Match updated successfully', match });
    } catch (error) {
        res.status(500).json({ error: 'Failed to update match' });
    }
});

app.listen(port, () => {
    console.log(`Server running at http://localhost:${port}`);
});