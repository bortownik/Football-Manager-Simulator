#include "season.h"
#include "match.h"
#include "team.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <utility>

Season::Season(std::vector<Team>& teams) : current_round_(0) {
  teams_.reserve(teams.size());
  for (Team& team : teams) {
    teams_.push_back(&team);
    Standing s;
    s.team_name = team.name();
    s.played = 0;
    s.wins = 0;
    s.draws = 0;
    s.losses = 0;
    s.goals_for = 0;
    s.goals_against = 0;
    s.points = 0;
    standings_.push_back(s);
  }
}

void Season::generate_schedule() {
  if (!fixtures_.empty()) {
    throw std::logic_error("The schedule has already been generated");
  }
  if (teams_.size() < 2 || teams_.size() % 2 != 0) {
    throw std::invalid_argument("A season requires an even number of at least two teams");
  }

  std::vector<Team*> circle = teams_;
  int n = static_cast<int>(circle.size());
  int half = n / 2;

  std::vector<std::vector<std::pair<Team*, Team*>>> first_leg;

  for (int round = 0; round < n - 1; ++round) {
    std::vector<std::pair<Team*, Team*>> round_pairs;
    for (int i = 0; i < half; ++i) {
      round_pairs.emplace_back(circle[i], circle[n - 1 - i]);
    }
    first_leg.push_back(round_pairs);
    std::rotate(circle.begin() + 1, circle.begin() + 2, circle.end());
  }

  for (const auto& round_pairs : first_leg) {
    std::vector<Match> round_matches;
    for (const auto& pair : round_pairs) {
      round_matches.emplace_back(pair.first, pair.second);
    }
    fixtures_.push_back(std::move(round_matches));
  }

  for (const auto& round_pairs : first_leg) {
    std::vector<Match> round_matches;
    for (const auto& pair : round_pairs) {
      round_matches.emplace_back(pair.second, pair.first);
    }
    fixtures_.push_back(std::move(round_matches));
  }
}

void Season::play_round() {
  if (fixtures_.empty()) {
    throw std::logic_error("Generate the schedule before playing a round");
  }
  if (is_finished()) {
    throw std::out_of_range("All rounds in this season have already been played");
  }

  std::vector<Match>& round_matches = fixtures_[current_round_];
  for (Match& match : round_matches) {
    if (!match.isSimulated()) {
      match.simulate();
    }
    update_standings(match);
  }

  ++current_round_;
  sort_standings();
}

void Season::update_standings(const Match& match) {
  auto find_standing = [this](const std::string& name) -> Standing* {
    for (Standing& s : standings_) {
      if (s.team_name == name) {
        return &s;
      }
    }
    return nullptr;
  };

  Standing* home = find_standing(match.getHomeTeam()->name());
  Standing* away = find_standing(match.getAwayTeam()->name());

  home->played++;
  away->played++;
  home->goals_for += match.getHomeScore();
  home->goals_against += match.getAwayScore();
  away->goals_for += match.getAwayScore();
  away->goals_against += match.getHomeScore();

  if (match.getHomeScore() > match.getAwayScore()) {
    home->wins++;
    home->points += 3;
    away->losses++;
  } else if (match.getHomeScore() < match.getAwayScore()) {
    away->wins++;
    away->points += 3;
    home->losses++;
  } else {
    home->draws++;
    home->points++;
    away->draws++;
    away->points++;
  }
}

void Season::sort_standings() {
  std::sort(standings_.begin(), standings_.end(),
            [](const Standing& a, const Standing& b) {
              if (a.points != b.points) {
                return a.points > b.points;
              }
              int gd_a = a.goals_for - a.goals_against;
              int gd_b = b.goals_for - b.goals_against;
              if (gd_a != gd_b) {
                return gd_a > gd_b;
              }
              if (a.goals_for != b.goals_for) {
                return a.goals_for > b.goals_for;
              }
              return a.team_name < b.team_name;
            });
}

bool Season::is_finished() const {
  return !fixtures_.empty() &&
         static_cast<size_t>(current_round_) >= fixtures_.size();
}

int Season::current_round() const {
  return current_round_;
}

const std::vector<Standing>& Season::standings() const {
  return standings_;
}

const std::vector<Match>& Season::upcoming_fixtures() const {
  if (fixtures_.empty()) {
    throw std::logic_error("Generate the schedule before requesting fixtures");
  }
  if (is_finished()) {
    throw std::out_of_range("There are no upcoming fixtures");
  }
  return fixtures_.at(static_cast<size_t>(current_round_));
}

const std::vector<Match>& Season::current_fixtures() const {
  if (current_round_ == 0) {
    throw std::logic_error("No round has been played yet");
  }
  return fixtures_.at(static_cast<size_t>(current_round_ - 1));
}

void Season::display_table() const {
  std::cout << "=== League Table ===" << std::endl;
  std::cout << std::setw(4) << "Pos" << std::setw(22) << std::left << "Team"
            << std::setw(4) << std::right << "P" << std::setw(4) << "W"
            << std::setw(4) << "D" << std::setw(4) << "L" << std::setw(5) << "GF"
            << std::setw(5) << "GA" << std::setw(6) << "PTS" << std::endl;
  std::cout << std::string(54, '-') << std::endl;

  for (size_t i = 0; i < standings_.size(); ++i) {
    const Standing& s = standings_[i];
    std::cout << std::setw(4) << (i + 1) << std::setw(22) << std::left
              << s.team_name << std::setw(4) << std::right << s.played
              << std::setw(4) << s.wins << std::setw(4) << s.draws
              << std::setw(4) << s.losses << std::setw(5) << s.goals_for
              << std::setw(5) << s.goals_against << std::setw(6) << s.points
              << std::endl;
  }
}

void Season::display_round_results() const {
  if (current_round_ == 0) {
    std::cout << "No rounds played yet." << std::endl;
    return;
  }

  int last_round = current_round_ - 1;
  std::cout << "=== Round " << (last_round + 1) << " Results ===" << std::endl;
  for (const Match& match : fixtures_[last_round]) {
    match.displayResult();
  }
}

std::ostream& operator<<(std::ostream& os, const Season& season) {
  os << "Season: Round " << season.current_round_ << "/" << Season::TOTAL_ROUNDS;
  return os;
}