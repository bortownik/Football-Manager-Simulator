#include "field_player.h"

#include "constants.h"

FieldPlayer::FieldPlayer() 
    : Player(), shooting_(50), tackling_(50) {}

FieldPlayer::FieldPlayer(const std::string& name, int age,
                         Position position, int skill, int stamina,
                         double market_value, int shooting, int tackling)
    : Player(name, age, position, skill, stamina, market_value),
      shooting_(clamp(shooting, MIN_ATTRIBUTE, MAX_ATTRIBUTE)),
      tackling_(clamp(tackling, MIN_ATTRIBUTE, MAX_ATTRIBUTE)) {}

double FieldPlayer::attackScore() const {

  double base = 0.60 * static_cast<double>(shooting_) +
                0.40 * static_cast<double>(skill());
  

  if (position() == Position::FWD) return base;
  if (position() == Position::MID) return base * 0.75;
  if (position() == Position::DEF) return base * 0.30;
  
  return base * 0.10;
}

double FieldPlayer::defenseScore() const {

  double base = 0.60 * static_cast<double>(tackling_) +
                0.40 * static_cast<double>(skill());

  if (position() == Position::DEF) return base;
  if (position() == Position::MID) return base * 0.65;
  if (position() == Position::FWD) return base * 0.20;
  
  return base * 0.10;
}

double FieldPlayer::positionFit(Position slot) const {

  if (slot == Position::GK) return 0.0;
  
  if (slot == position()) return 1.0;

  if (position() == Position::MID || slot == Position::MID) return 0.85;

  return 0.40;
}

int FieldPlayer::shooting() const { return shooting_; }
int FieldPlayer::tackling() const { return tackling_; }