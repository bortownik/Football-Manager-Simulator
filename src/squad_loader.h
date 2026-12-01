#ifndef SQUAD_LOADER_H
#define SQUAD_LOADER_H

#include <string>
#include <vector>

#include "league.h"
#include "types.h"

class Team;

class SquadLoader {
 public:
  static void load(Team& team, LeagueType league);

 private:
  struct RawPlayer {
    std::string name;
    int age;
    Position pos;
    int skill;
    int stamina;
    double value;
    int stat1;
    int stat2;
  };

  static void addSquad(Team& team, const std::vector<RawPlayer>& data);
};

#endif