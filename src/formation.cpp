#include "formation.h"
#include <cmath>

Formation::Formation()
    : Formation(FormationType::F442, "4-4-2", 4, 4, 2, 1.00, 1.00) {}

Formation::Formation(FormationType type, const std::string& name,
                     int defenders, int midfielders, int forwards,
                     double attack_weight, double defense_weight)
    : type_(type),
      name_(name),
      defenders_(defenders),
      midfielders_(midfielders),
      forwards_(forwards),
      attack_weight_(attack_weight),
      defense_weight_(defense_weight) {
  slots_.reserve(defenders + midfielders + forwards);
  for (int i = 0; i < defenders; ++i) {
    slots_.push_back(Position::DEF);
  }
  for (int i = 0; i < midfielders; ++i) {
    slots_.push_back(Position::MID);
  }
  for (int i = 0; i < forwards; ++i) {
    slots_.push_back(Position::FWD);
  }
}

FormationType Formation::type() const { return type_; }
const std::string& Formation::name() const { return name_; }
int Formation::defenders() const { return defenders_; }
int Formation::midfielders() const { return midfielders_; }
int Formation::forwards() const { return forwards_; }
double Formation::attackWeight() const { return attack_weight_; }
double Formation::defenseWeight() const { return defense_weight_; }
const std::vector<Position>& Formation::slots() const { return slots_; }
int Formation::slotCount() const { return slots_.size(); }

double Formation::synergyWith(TacticStyle style) const {
  int target_def = 0, target_mid = 0, target_fwd = 0;

  switch (style) {
    case TacticStyle::ATTACKING:
      target_def = 3; target_mid = 3; target_fwd = 4;
      break;
    case TacticStyle::DEFENSIVE:
      target_def = 5; target_mid = 3; target_fwd = 2;
      break;
    case TacticStyle::COUNTER:
      target_def = 4; target_mid = 4; target_fwd = 2;
      break;
    case TacticStyle::PRESSING:
      target_def = 4; target_mid = 4; target_fwd = 2;
      break;
    case TacticStyle::POSSESSION:
      target_def = 3; target_mid = 5; target_fwd = 2;
      break;
  }

  int distance = std::abs(defenders_ - target_def) +
                 std::abs(midfielders_ - target_mid) +
                 std::abs(forwards_ - target_fwd);


  double synergy = 1.15 - 0.05 * distance;
  if (synergy < 0.90) synergy = 0.90;

  return synergy;
}

Formation Formation::create(FormationType type) {
  switch (type) {
    case FormationType::F442:
      return Formation(type, "4-4-2", 4, 4, 2, 1.00, 1.00);
    case FormationType::F433:
      return Formation(type, "4-3-3", 4, 3, 3, 1.15, 0.90);
    case FormationType::F352:
      return Formation(type, "3-5-2", 3, 5, 2, 1.10, 0.95);
    case FormationType::F532:
      return Formation(type, "5-3-2", 5, 3, 2, 0.85, 1.20);
    case FormationType::F451:
      return Formation(type, "4-5-1", 4, 5, 1, 0.90, 1.10);
    default:
      return Formation();  
  }
}