#ifndef SEASON_H
#define SEASON_H

#include <iostream>
#include <string>
#include <vector>

#include "match.h"

class Team;

struct Standing {
  std::string team_name;
  int played;
  int wins;
  int draws;
  int losses;
  int goals_for;
  int goals_against;
  int points;
};

class Season {
 public:
  static const int TOTAL_ROUNDS = 14;

  explicit Season(std::vector<Team>& teams);
  ~Season() = default;

  void generate_schedule();
  void play_round();
  bool is_finished() const;
  int current_round() const;
  const std::vector<Standing>& standings() const;
  const std::vector<Match>& upcoming_fixtures() const;
  const std::vector<Match>& current_fixtures() const;

  void display_table() const;
  void display_round_results() const;

  friend std::ostream& operator<<(std::ostream& os, const Season& season);

 private:
  void update_standings(const Match& match);
  void sort_standings();

  std::vector<Team*> teams_;
  std::vector<std::vector<Match>> fixtures_;
  std::vector<Standing> standings_;
  int current_round_;
};

#endif