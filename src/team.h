#ifndef TEAM_H
#define TEAM_H

#include <memory>
#include <string>
#include <vector>

#include "formation.h"
#include "manager.h"
#include "player.h"

class Team {
 public:
  Team(const std::string& name, std::unique_ptr<Manager> manager);

  const std::string& name() const;
  const Manager& manager() const;
  const Formation& formation() const;

  void addPlayer(std::unique_ptr<Player> player);
  void setFormation(FormationType type);

  std::vector<Player*> selectStartingXI() const;
  double calculateStrength() const;
  double averageStartingXIRating() const;

  int playerCount() const;
  int playerCountByPosition(Position pos) const;
  std::string getName() const;
  double getOverallStrength() const;

 private:
  std::string name_;
  std::unique_ptr<Manager> manager_;
  Formation formation_;
  std::vector<std::unique_ptr<Player>> players_;

  bool validateSquad() const;
};

#endif