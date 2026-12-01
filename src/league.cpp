#include "league.h"
#include "team.h"
#include "manager.h"
#include "types.h"
#include <iostream>
#include <stdexcept>

League::League(LeagueType type) {
    teams_.reserve(MAX_TEAMS);
    initializeTeams(type);
}

void League::initializeTeams(LeagueType type) {
    switch (type) {
        case LeagueType::SERIE_A_1999:
            name_ = "Serie A 1999/2000";
            teams_.emplace_back("Juventus", std::make_unique<Manager>("Carlo Ancelotti", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Lazio", std::make_unique<Manager>("Sven-Göran Eriksson", TacticStyle::ATTACKING));
            teams_.emplace_back("Milan", std::make_unique<Manager>("Alberto Zaccheroni", TacticStyle::ATTACKING));
            teams_.emplace_back("Inter", std::make_unique<Manager>("Marcello Lippi", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Roma", std::make_unique<Manager>("Fabio Capello", TacticStyle::COUNTER));
            teams_.emplace_back("Parma", std::make_unique<Manager>("Alberto Malesani", TacticStyle::PRESSING));
            teams_.emplace_back("Fiorentina", std::make_unique<Manager>("Giovanni Trapattoni", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Udinese", std::make_unique<Manager>("Luigi De Canio", TacticStyle::COUNTER));
            break;
            
        case LeagueType::PREMIER_LEAGUE_2003:
            name_ = "Premier League 2003/2004";
            teams_.emplace_back("Arsenal", std::make_unique<Manager>("Arsene Wenger", TacticStyle::POSSESSION));
            teams_.emplace_back("Chelsea", std::make_unique<Manager>("Claudio Ranieri", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Manchester United", std::make_unique<Manager>("Alex Ferguson", TacticStyle::ATTACKING));
            teams_.emplace_back("Liverpool", std::make_unique<Manager>("Gerard Houllier", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Newcastle", std::make_unique<Manager>("Bobby Robson", TacticStyle::ATTACKING));
            teams_.emplace_back("Leeds", std::make_unique<Manager>("Peter Reid", TacticStyle::COUNTER));
            teams_.emplace_back("Aston Villa", std::make_unique<Manager>("David O'Leary", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Tottenham", std::make_unique<Manager>("Glenn Hoddle", TacticStyle::POSSESSION));
            break;
            
        case LeagueType::LA_LIGA_2011:
            name_ = "La Liga 2011/2012";
            teams_.emplace_back("Real Madrid", std::make_unique<Manager>("Jose Mourinho", TacticStyle::COUNTER));
            teams_.emplace_back("Barcelona", std::make_unique<Manager>("Pep Guardiola", TacticStyle::POSSESSION));
            teams_.emplace_back("Valencia", std::make_unique<Manager>("Unai Emery", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Villarreal", std::make_unique<Manager>("Juan Carlos Garrido", TacticStyle::POSSESSION));
            teams_.emplace_back("Malaga", std::make_unique<Manager>("Manuel Pellegrini", TacticStyle::ATTACKING));
            teams_.emplace_back("Atletico Madrid", std::make_unique<Manager>("Diego Simeone", TacticStyle::DEFENSIVE));
            teams_.emplace_back("Athletic Bilbao", std::make_unique<Manager>("Marcelo Bielsa", TacticStyle::PRESSING));
            teams_.emplace_back("Sevilla", std::make_unique<Manager>("Michel", TacticStyle::ATTACKING));
            break;
            
        default:
            throw std::invalid_argument("Unknown league type");
    }
}

std::string League::getName() const {
    return name_;
}

const League::TeamList& League::getTeams() const {
    return teams_;
}

League::TeamList& League::getTeams() {
    return teams_;
}

void League::displayTable() const {
    std::cout << "=== " << name_ << " ===" << std::endl;
    std::cout << "Teams:" << std::endl;
    
    for (size_t i = 0; i < teams_.size(); ++i) {
        std::cout << (i + 1) << ". "
                  << teams_[i].getName() << std::endl;
    }
}

std::ostream& operator<<(std::ostream& os,
                         const League& league) {
    os << "League: " << league.name_
       << " | Teams: " << league.teams_.size();
    return os;
}

bool League::operator==(const League& other) const {
    return name_ == other.name_;
}