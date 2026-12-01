#include "player.h"

#include <iomanip>

#include "constants.h"

Player::Player()
    : name_("Nieznany"),
      age_(18),
      position_(Position::MID),
      skill_(50),
      stamina_(DEFAULT_STAMINA),
      market_value_(1.0),
      goals_scored_(0) {}

Player::Player(const std::string& name, int age, Position position,
               int skill, int stamina, double market_value)
    : name_(name),
      age_(age),
      position_(position),
      skill_(clamp(skill, MIN_ATTRIBUTE, MAX_ATTRIBUTE)),
      stamina_(clamp(stamina, MIN_STAMINA, MAX_STAMINA)),
      market_value_(market_value),
      goals_scored_(0) {}

Player::~Player() {}

double Player::overall() const {
  return skill_;
}

const std::string& Player::name() const { return name_; }
int Player::age() const { return age_; }
Position Player::position() const { return position_; }
int Player::skill() const { return skill_; }
int Player::stamina() const { return stamina_; }
double Player::marketValue() const { return market_value_; }
int Player::goalsScored() const { return goals_scored_; }

void Player::setStamina(int stamina) {
  stamina_ = clamp(stamina, MIN_STAMINA, MAX_STAMINA);
}

void Player::setMarketValue(double market_value) {
  market_value_ = market_value < 0.0 ? 0.0 : market_value;
}

void Player::adjustStamina(int delta) { setStamina(stamina_ + delta); }

void Player::addGoal() { ++goals_scored_; }

bool Player::operator==(const Player& other) const {
  return name_ == other.name_ && position_ == other.position_;
}

std::string Player::positionLabel(Position position) {
  if (position == Position::GK) {
    return "GK";
  }
  if (position == Position::DEF) {
    return "DEF";
  }
  if (position == Position::MID) {
    return "MID";
  }
  return "FWD";
}

int Player::clamp(int value, int min_value, int max_value) {
  if (value < min_value) {
    return min_value;
  }
  if (value > max_value) {
    return max_value;
  }
  return value;
}

std::ostream& operator<<(std::ostream& out, const Player& player) {
  out << std::fixed << std::setprecision(1);
  out << player.name() << " ("
      << Player::positionLabel(player.position()) << "), wiek "
      << player.age() << ", skill " << player.skill()
      << ", stamina " << player.stamina() << "%, wartosc "
      << player.marketValue() << " mln";
  return out;
}