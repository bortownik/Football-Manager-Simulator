#ifndef LEAGUE_H
#define LEAGUE_H

#include <iosfwd>
#include <string>
#include <vector>

class Team;

enum class LeagueType {
    SERIE_A_1999,
    PREMIER_LEAGUE_2003,
    LA_LIGA_2011
};

class League {
public:
    using TeamList = std::vector<Team>;
    
    static const int MAX_TEAMS = 8;
    
    explicit League(LeagueType type);
    ~League() = default;
    
    std::string getName() const;
    TeamList& getTeams();
    const TeamList& getTeams() const;
    
    void displayTable() const;
    
    friend std::ostream& operator<<(std::ostream& os,
                                    const League& league);
    bool operator==(const League& other) const;

private:
    void initializeTeams(LeagueType type);
    
    std::string name_;
    TeamList teams_;
};

#endif