#include "team.h"

#include <algorithm>
#include <iostream>
#include <numeric>

Team::Team(const std::string& name, std::unique_ptr<Manager> manager)
    : name_(name), manager_(std::move(manager)), formation_() {}

const std::string& Team::name() const { return name_; }
const Manager& Team::manager() const { return *manager_; }
const Formation& Team::formation() const { return formation_; }

double Team::getOverallStrength() const {
    return calculateStrength();
}

void Team::addPlayer(std::unique_ptr<Player> player) {
  players_.push_back(std::move(player));
}

void Team::setFormation(FormationType type) {
  formation_ = Formation::create(type);
  if (!validateSquad()) {
    std::cerr << "Warning: Squad does not match formation requirements!\n";
  }
}

std::vector<Player*> Team::selectStartingXI() const {
  std::vector<Player*> starting_xi;
  starting_xi.reserve(11);

  for (const auto& player : players_) {
    if (player->position() == Position::GK) {
      starting_xi.push_back(player.get());
      break;
    }
  }


  std::vector<Player*> available;
  for (const auto& player : players_) {
    if (player->position() != Position::GK) {
      available.push_back(player.get());
    }
  }


  std::sort(available.begin(), available.end(),
            [](Player* a, Player* b) { return a->skill() > b->skill(); });


  std::vector<bool> used(available.size(), false);
  const auto& slots = formation_.slots();

  for (Position slot : slots) {
    for (size_t i = 0; i < available.size(); ++i) {
      if (!used[i] && available[i]->position() == slot) {
        starting_xi.push_back(available[i]);
        used[i] = true;
        break;
      }
    }
  }

  return starting_xi;
}

double Team::calculateStrength() const {
  const double average_rating = averageStartingXIRating();
  if (average_rating == 0.0) return 0.0;

  double synergy = formation_.synergyWith(manager_->preferredStyle());


  double manager_bonus = manager_->styleBonus(manager_->preferredStyle());

  return average_rating * synergy * manager_bonus;
}

double Team::averageStartingXIRating() const {
  const auto starting_xi = selectStartingXI();
  if (starting_xi.size() < 11) return 0.0;

  double total_skill = 0.0;
  for (const Player* player : starting_xi) {
    total_skill += player->skill();
  }
  return total_skill / starting_xi.size();
}

int Team::playerCount() const { return players_.size(); }

int Team::playerCountByPosition(Position pos) const {
  return std::count_if(players_.begin(), players_.end(),
                       [pos](const std::unique_ptr<Player>& p) {
                         return p->position() == pos;
                       });
}

std::string Team::getName() const {
  return name_;
}

bool Team::validateSquad() const {
  int gk_count = playerCountByPosition(Position::GK);
  int def_count = playerCountByPosition(Position::DEF);
  int mid_count = playerCountByPosition(Position::MID);
  int fwd_count = playerCountByPosition(Position::FWD);

  return gk_count >= 1 && def_count >= formation_.defenders() &&
         mid_count >= formation_.midfielders() &&
         fwd_count >= formation_.forwards();
}
