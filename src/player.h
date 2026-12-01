#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>

#include "types.h"

class Player {
 public:
  Player();
  Player(const std::string& name, int age, Position position,
         int skill, int stamina, double market_value);
  virtual ~Player();

  virtual double attackScore() const = 0;
  virtual double defenseScore() const = 0;
  virtual double positionFit(Position slot) const = 0;

  double overall() const;

  const std::string& name() const;
  int age() const;
  Position position() const;
  int skill() const;
  int stamina() const;
  double marketValue() const;
  int goalsScored() const;

  void setStamina(int stamina);
  void setMarketValue(double market_value);
  void adjustStamina(int delta);
  void addGoal();

  bool operator==(const Player& other) const;

  static std::string positionLabel(Position position);

 protected:
  static int clamp(int value, int min_value, int max_value);

 private:
  std::string name_;
  int age_;
  Position position_;
  int skill_;
  int stamina_;
  double market_value_;
  int goals_scored_;
};

std::ostream& operator<<(std::ostream& out, const Player& player);

#endif