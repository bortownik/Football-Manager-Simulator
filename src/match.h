#ifndef MATCH_H
#define MATCH_H

#include <string>
#include <iostream>

class Team;

class Match {
public:
    Match(Team* home_team, Team* away_team);
    ~Match() = default;

    void simulate();

    Team* getHomeTeam() const;
    Team* getAwayTeam() const;
    int getHomeScore() const;
    int getAwayScore() const;
    bool isSimulated() const;

    void displayResult() const;

    friend std::ostream& operator<<(std::ostream& os, const Match& match);

private:
    int calculateTeamStrength(Team* team) const;

    Team* home_team_;
    Team* away_team_;
    int home_score_;
    int away_score_;
    bool is_simulated_;
};

#endif