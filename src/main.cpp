#include <iostream>
#include <iomanip>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

#include "league.h"
#include "season.h"
#include "team.h"
#include "manager.h"
#include "formation.h"
#include "field_player.h"
#include "goalkeeper.h"
#include "squad_loader.h"
#include "types.h"

int read_integer(const std::string& prompt) {
  while (true) {
    std::cout << prompt;
    int value;
    if (std::cin >> value) {
      return value;
    }
    if (std::cin.eof()) {
      throw std::runtime_error("Koniec danych wejsciowych.");
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Wprowadz liczbe.\n";
  }
}

void print_header(const std::string& title) {
  std::cout << "\n========================================\n";
  std::cout << "  " << title << "\n";
  std::cout << "========================================\n\n";
}

std::string format_rating(double rating) {
  std::ostringstream output;
  output << std::fixed << std::setprecision(1) << rating;
  return output.str();
}

void display_match_preview(const Match& match, const Team& player_team) {
  const Team& home = *match.getHomeTeam();
  const Team& away = *match.getAwayTeam();
  const bool player_is_home = &home == &player_team;
  const Team& opponent = player_is_home ? away : home;

  std::cout << "\n--- ZAPOWIEDZ MECZU ---\n";
  std::cout << "Mecz: " << home.name() << " - " << away.name() << "\n";
  std::cout << "Twoja druzyna (" << (player_is_home ? "gospodarz" : "gosc")
            << "): " << player_team.name() << "\n";
  std::cout << "  Sredni rating pierwszej jedenastki: "
            << format_rating(player_team.averageStartingXIRating()) << "\n";
  std::cout << "  Formacja: " << player_team.formation().name() << "\n";
  std::cout << "  Styl gry: "
            << Manager::styleLabel(player_team.manager().preferredStyle())
            << "\n";
  std::cout << "Przeciwnik: " << opponent.name() << "\n";
  std::cout << "  Sredni rating pierwszej jedenastki: "
            << format_rating(opponent.averageStartingXIRating()) << "\n";
  std::cout << "  Formacja: " << opponent.formation().name() << "\n";
  std::cout << "  Styl gry: "
            << Manager::styleLabel(opponent.manager().preferredStyle()) << "\n";
}

LeagueType select_league() {
  print_header("WYBOR LIGI");
  std::cout << "1. Serie A 1999/2000 \n";
  std::cout << "2. Premier League 2003/2004 \n";
  std::cout << "3. La Liga 2011/2012 \n";
  const int choice = read_integer("Wybierz lige (1-3): ");

  if (choice == 1) return LeagueType::SERIE_A_1999;
  if (choice == 2) return LeagueType::PREMIER_LEAGUE_2003;
  if (choice == 3) return LeagueType::LA_LIGA_2011;

  throw std::invalid_argument("Nieprawidlowy wybor ligi");
}

Team* select_team(League& league) {
  print_header("WYBOR DRUZYNY");
  auto& teams = league.getTeams();
  for (size_t i = 0; i < teams.size(); ++i) {
    std::cout << (i + 1) << ". " << teams[i].name() 
              << " (Menedzer: " << teams[i].manager().name() << ")\n";
  }
  const int choice =
      read_integer("Wybierz druzyne (1-" + std::to_string(teams.size()) + "): ");

  if (choice < 1 || choice > static_cast<int>(teams.size())) {
    throw std::invalid_argument("Nieprawidlowy wybor druzyny");
  }

  return &teams[choice - 1];
}

void manage_team(Team& team) {
  print_header("ZARZADZANIE DRUZYNA: " + team.name());
  std::cout << "Aktualna formacja: " << team.formation().name() << "\n";
  std::cout << "Menedzer: " << team.manager().name() 
            << " (Styl: "
            << Manager::styleLabel(team.manager().preferredStyle()) << ")\n\n";
  
  std::cout << "1. Zmien formacje\n";
  std::cout << "2. Wyswietl sklad\n";
  std::cout << "0. Wroc\n";

  const int choice = read_integer("Wybierz opcje: ");
  if (choice < 0 || choice > 2) {
    throw std::invalid_argument("Nieprawidlowy wybor opcji");
  }

  if (choice == 1) {
    std::cout << "Dostepne formacje:\n";
    std::cout << "1. 4-4-2\n2. 4-3-3\n3. 3-5-2\n4. 5-3-2\n5. 4-5-1\n";
    const int form_choice = read_integer("Wybierz formacje (1-5): ");
    if (form_choice < 1 || form_choice > 5) {
      throw std::invalid_argument("Nieprawidlowy wybor formacji");
    }
    
    FormationType new_form = FormationType::F442;
    if (form_choice == 2) new_form = FormationType::F433;
    else if (form_choice == 3) new_form = FormationType::F352;
    else if (form_choice == 4) new_form = FormationType::F532;
    else if (form_choice == 5) new_form = FormationType::F451;
    
    team.setFormation(new_form);
    std::cout << "Zmieniono formacje na " << team.formation().name() << "\n";
  } else if (choice == 2) {
    std::cout << "Sklad wyjsciowy:\n";
    auto xi = team.selectStartingXI();
    for (Player* p : xi) {
      std::cout << " - " << *p << "\n";
    }
  }
}

int main() {
  try {
    print_header("FOOTBALL MANAGER SIMULATOR");

    LeagueType league_type = select_league();
    League league(league_type);

    Team* player_team = select_team(league);
    for (Team& team : league.getTeams()) {
      SquadLoader::load(team, league_type);
    }
    std::cout << "\nGratulacje! Zostales menedzerem " << player_team->name() << "!\n";

    Season season(league.getTeams());
    season.generate_schedule();

    bool season_running = true;
    int previewed_round = -1;
    while (season_running && !season.is_finished()) {
      print_header("KOLEJKA " + std::to_string(season.current_round() + 1) + " / " + std::to_string(Season::TOTAL_ROUNDS));
      if (previewed_round != season.current_round()) {
        const auto& upcoming_fixtures = season.upcoming_fixtures();
        for (const Match& match : upcoming_fixtures) {
          if (match.getHomeTeam() == player_team ||
              match.getAwayTeam() == player_team) {
            display_match_preview(match, *player_team);
            break;
          }
        }
        previewed_round = season.current_round();
      }
      
      std::cout << "1. Zarzadzaj druzyna\n";
      std::cout << "2. Symuluj kolejke\n";
      std::cout << "3. Wyswietl tabele ligowa\n";
      std::cout << "0. Zakoncz sezon\n";

      const int choice = read_integer("Wybierz opcje: ");
      if (choice < 0 || choice > 3) {
        throw std::invalid_argument("Nieprawidlowy wybor opcji");
      }

      if (choice == 1) {
        manage_team(*player_team);
      } else if (choice == 2) {
        std::cout << "\n--- Symulacja kolejki ---\n";
        season.play_round();
        season.display_round_results();
        std::cout << "\nTwoj wynik: ";
        const auto& played_fixtures = season.current_fixtures();
        for (const auto& m : played_fixtures) {
          if (m.getHomeTeam()->name() == player_team->name() || 
              m.getAwayTeam()->name() == player_team->name()) {
            m.displayResult();
          }
        }
      } else if (choice == 3) {
        season.display_table();
      } else if (choice == 0) {
        season_running = false;
      }
    }

    print_header("KONIEC SEZONU");
    season.display_table();
    std::cout << "\nDziekujemy za gre!\n";

  } catch (const std::exception& e) {
    std::cerr << "\nBlad: " << e.what() << "\n";
    return 1;
  }

  return 0;
}