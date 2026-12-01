#include "match.h"
#include "team.h"
#include <random>
#include <stdexcept>

Match::Match(Team* home_team, Team* away_team)
    : home_team_(home_team),
      away_team_(away_team),
      home_score_(0),
      away_score_(0),
      is_simulated_(false)
{
    if (!home_team || !away_team) {
        throw std::invalid_argument("Team pointers cannot be null");
    }
    if (home_team == away_team) {
        throw std::invalid_argument("A team cannot play against itself");
    }
}

void Match::simulate() {
    if (is_simulated_) {
        throw std::logic_error("This match has already been simulated");
    }

    int home_strength = calculateTeamStrength(home_team_);
    int away_strength = calculateTeamStrength(away_team_);

    home_strength = static_cast<int>(home_strength * 1.10);

    std::random_device rd;
    std::mt19937 gen(rd());

    double home_avg_goals = std::max(0.5, (home_strength / 20.0));
    double away_avg_goals = std::max(0.5, (away_strength / 20.0));

    std::poisson_distribution<int> home_goals_dist(home_avg_goals);
    std::poisson_distribution<int> away_goals_dist(away_avg_goals);

    home_score_ = home_goals_dist(gen);
    away_score_ = away_goals_dist(gen);

    if (home_score_ > 7) home_score_ = 7;
    if (away_score_ > 7) away_score_ = 7;

    is_simulated_ = true;
}

int Match::calculateTeamStrength(Team* team) const {
    return team->getOverallStrength();
}

Team* Match::getHomeTeam() const {
    return home_team_;
}

Team* Match::getAwayTeam() const {
    return away_team_;
}

int Match::getHomeScore() const {
    return home_score_;
}

int Match::getAwayScore() const {
    return away_score_;
}

bool Match::isSimulated() const {
    return is_simulated_;
}

void Match::displayResult() const {
    if (!is_simulated_) {
        std::cout << "Match not simulated yet." << std::endl;
        return;
    }

    std::cout << home_team_->getName() << " "
              << home_score_ << " - " << away_score_ << " "
              << away_team_->getName() << std::endl;
}

std::ostream& operator<<(std::ostream& os, const Match& match) {
    os << match.home_team_->getName() << " vs " << match.away_team_->getName();
    if (match.is_simulated_) {
        os << " [" << match.home_score_ << ":" << match.away_score_ << "]";
    }
    return os;
}