#include "squad_loader.h"
#include "team.h"
#include "field_player.h"
#include "goalkeeper.h"
#include <memory>
#include "league.h"

#include <memory>
#include <string>
#include <vector>

void SquadLoader::load(Team& team, LeagueType league) {
  if (league == LeagueType::SERIE_A_1999) {
    if (team.name() == "Juventus") {
      addSquad(team, {
        {"Edwin van der Sar", 29, Position::GK, 82, 85, 4.0, 85, 80},
        {"Michelangelo Rampulla", 37, Position::GK, 74, 70, 0.5, 76, 74},
        {"Ciro Ferrara", 32, Position::DEF, 80, 75, 3.0, 40, 88},
        {"Paolo Montero", 28, Position::DEF, 78, 78, 2.5, 35, 85},
        {"Gianluca Pessotto", 29, Position::DEF, 76, 80, 2.0, 45, 82},
        {"Alessandro Birindelli", 25, Position::DEF, 74, 82, 1.5, 40, 80},
        {"Mark Iuliano", 26, Position::DEF, 75, 79, 1.8, 38, 81},
        {"Gianluca Zambrotta", 22, Position::DEF, 80, 84, 4.0, 50, 84},
        {"Didier Deschamps", 30, Position::MID, 81, 84, 4.5, 60, 85},
        {"Antonio Conte", 30, Position::MID, 83, 82, 5.0, 65, 80},
        {"Edgar Davids", 26, Position::MID, 84, 88, 6.0, 60, 82},
        {"Zinedine Zidane", 27, Position::MID, 92, 80, 15.0, 85, 60},
        {"Attilio Lombardo", 33, Position::MID, 77, 75, 1.5, 65, 55},
        {"Angelo Di Livio", 33, Position::MID, 78, 80, 2.0, 60, 78},
        {"Alessio Tacchinardi", 24, Position::MID, 79, 82, 2.5, 55, 80},
        {"Filippo Inzaghi", 26, Position::FWD, 86, 82, 8.0, 90, 40},
        {"Alessandro Del Piero", 25, Position::FWD, 90, 84, 12.0, 88, 45},
        {"Nicola Amoruso", 25, Position::FWD, 76, 78, 2.0, 80, 35},
        {"David Trezeguet", 22, Position::FWD, 82, 80, 5.0, 85, 40}
      });
    } else if (team.name() == "Lazio") {
      addSquad(team, {
        {"Luca Marchegiani", 33, Position::GK, 78, 75, 2.0, 80, 78},
        {"Angelo Peruzzi", 29, Position::GK, 82, 82, 3.5, 84, 82},
        {"Sinisa Mihajlovic", 30, Position::DEF, 80, 76, 3.5, 65, 84},
        {"Alessandro Nesta", 23, Position::DEF, 86, 82, 8.0, 45, 90},
        {"Fernando Couto", 30, Position::DEF, 79, 78, 3.0, 40, 85},
        {"Giuseppe Favalli", 27, Position::DEF, 77, 80, 2.5, 45, 82},
        {"Paolo Negro", 27, Position::DEF, 76, 77, 2.0, 35, 83},
        {"Guillermo Stabile", 24, Position::DEF, 75, 78, 1.5, 35, 80},
        {"Juan Sebastian Veron", 24, Position::MID, 87, 80, 9.0, 75, 70},
        {"Pavel Nedved", 27, Position::MID, 86, 88, 8.5, 80, 65},
        {"Matias Almeyda", 26, Position::MID, 81, 85, 4.0, 60, 82},
        {"Dejan Stankovic", 21, Position::MID, 80, 82, 4.5, 75, 60},
        {"Roberto Baronio", 22, Position::MID, 74, 78, 1.5, 55, 75},
        {"Diego Simeone", 29, Position::MID, 82, 84, 4.5, 60, 85},
        {"Roberto Mancini", 34, Position::FWD, 84, 72, 3.0, 85, 40},
        {"Marcelo Salas", 24, Position::FWD, 85, 80, 7.0, 88, 45},
        {"Alen Boksic", 29, Position::FWD, 82, 78, 5.0, 84, 42},
        {"Sergio Conceicao", 25, Position::FWD, 81, 84, 4.5, 78, 50}
      });
    } else if (team.name() == "Milan") {
      addSquad(team, {
        {"Sebastiano Rossi", 35, Position::GK, 79, 72, 1.5, 82, 80},
        {"Christian Abbiati", 22, Position::GK, 78, 80, 2.5, 80, 78},
        {"Paolo Maldini", 31, Position::DEF, 88, 84, 10.0, 50, 92},
        {"Alessandro Costacurta", 33, Position::DEF, 82, 78, 4.0, 40, 88},
        {"Jaap Stam", 27, Position::DEF, 85, 82, 7.0, 35, 90},
        {"Thomas Helveg", 28, Position::DEF, 78, 84, 3.0, 45, 80},
        {"Roberto Ayala", 26, Position::DEF, 80, 82, 3.5, 35, 86},
        {"Demetrio Albertini", 28, Position::MID, 83, 80, 5.0, 70, 75},
        {"Zvonimir Boban", 31, Position::MID, 82, 76, 4.0, 75, 60},
        {"Gennaro Gattuso", 21, Position::MID, 78, 90, 3.0, 55, 85},
        {"Massimo Ambrosini", 22, Position::MID, 76, 82, 2.5, 60, 80},
        {"Leonardo", 30, Position::MID, 81, 78, 4.0, 70, 60},
        {"Andriy Shevchenko", 23, Position::FWD, 88, 85, 10.0, 92, 45},
        {"George Weah", 33, Position::FWD, 84, 80, 4.0, 88, 40},
        {"Oliver Bierhoff", 31, Position::FWD, 83, 78, 4.5, 90, 35},
        {"Jose Mari", 21, Position::FWD, 75, 80, 2.0, 78, 38},
        {"Marco Simone", 30, Position::FWD, 80, 78, 3.0, 82, 40}
      });
    } else if (team.name() == "Inter") {
      addSquad(team, {
        {"Angelo Pagliuca", 32, Position::GK, 81, 78, 3.0, 84, 82},
        {"Luca Castellazzi", 24, Position::GK, 74, 78, 1.0, 76, 74},
        {"Javier Zanetti", 26, Position::DEF, 84, 90, 6.0, 55, 86},
        {"Ivan Cordoba", 23, Position::DEF, 80, 82, 4.0, 35, 88},
        {"Laurent Blanc", 33, Position::DEF, 82, 75, 3.5, 30, 87},
        {"Taribo West", 25, Position::DEF, 77, 84, 2.5, 35, 82},
        {"Francesco Colonnese", 27, Position::DEF, 76, 80, 2.0, 35, 82},
        {"Clarence Seedorf", 23, Position::MID, 83, 82, 6.0, 70, 75},
        {"Youri Djorkaeff", 31, Position::MID, 81, 78, 4.0, 75, 60},
        {"Diego Simeone", 29, Position::MID, 82, 84, 4.5, 60, 85},
        {"Robbie Keane", 19, Position::MID, 76, 80, 2.5, 70, 55},
        {"Luigi Di Biagio", 28, Position::MID, 79, 82, 3.0, 55, 80},
        {"Javier Moriero", 30, Position::MID, 78, 80, 2.5, 60, 78},
        {"Ronaldo", 23, Position::FWD, 94, 82, 18.0, 95, 40},
        {"Christian Vieri", 26, Position::FWD, 87, 84, 9.0, 90, 45},
        {"Alvaro Recoba", 23, Position::FWD, 83, 76, 5.0, 85, 40},
        {"Nicola Ventola", 21, Position::FWD, 78, 80, 3.0, 80, 38}
      });
    } else if (team.name() == "Roma") {
      addSquad(team, {
        {"Francesco Antonioli", 30, Position::GK, 78, 76, 2.0, 80, 78},
        {"Giovanni Cervone", 37, Position::GK, 74, 72, 0.5, 76, 74},
        {"Cafu", 29, Position::DEF, 84, 88, 6.0, 55, 85},
        {"Aldair", 34, Position::DEF, 82, 76, 3.0, 35, 88},
        {"Walter Samuel", 21, Position::DEF, 80, 82, 4.0, 30, 86},
        {"Vincent Candela", 26, Position::DEF, 79, 84, 3.5, 60, 80},
        {"Zago", 30, Position::DEF, 77, 78, 2.0, 35, 82},
        {"Damiano Tommasi", 25, Position::MID, 79, 86, 3.0, 55, 82},
        {"Cristiano Zanetti", 22, Position::MID, 77, 84, 2.5, 50, 84},
        {"Francesco Totti", 23, Position::MID, 88, 82, 10.0, 85, 60},
        {"Hidetoshi Nakata", 22, Position::MID, 80, 80, 4.0, 70, 65},
        {"Eusebio Di Francesco", 30, Position::MID, 78, 80, 2.5, 60, 78},
        {"Marcos Assuncao", 23, Position::MID, 80, 78, 3.5, 75, 65},
        {"Gabriel Batistuta", 30, Position::FWD, 89, 82, 9.0, 92, 45},
        {"Marco Delvecchio", 26, Position::FWD, 80, 78, 3.5, 82, 40},
        {"Vincenzo Montella", 25, Position::FWD, 82, 76, 4.5, 86, 38},
        {"Abel Balbo", 33, Position::FWD, 80, 74, 2.5, 84, 38}
      });
    } else if (team.name() == "Parma") {
      addSquad(team, {
        {"Gianluigi Buffon", 21, Position::GK, 84, 88, 6.0, 86, 84},
        {"Luca Bucci", 30, Position::GK, 76, 78, 1.5, 78, 76},
        {"Lilian Thuram", 27, Position::DEF, 84, 86, 6.0, 45, 88},
        {"Fabio Cannavaro", 26, Position::DEF, 83, 84, 5.0, 35, 89},
        {"Roberto Sensini", 33, Position::DEF, 80, 76, 2.5, 30, 86},
        {"Antonio Benarrivo", 31, Position::DEF, 77, 78, 2.0, 40, 82},
        {"Fabio Pecchia", 26, Position::DEF, 76, 80, 2.0, 35, 82},
        {"Alain Boghossian", 29, Position::MID, 79, 80, 3.0, 55, 80},
        {"Dino Baggio", 28, Position::MID, 80, 82, 3.5, 60, 82},
        {"Juan Sebastian Veron", 24, Position::MID, 85, 80, 7.0, 70, 75},
        {"Mario Stanic", 27, Position::MID, 81, 82, 4.0, 70, 75},
        {"Diego Fuser", 30, Position::MID, 78, 80, 2.5, 60, 78},
        {"Hernan Crespo", 24, Position::FWD, 86, 82, 8.0, 88, 45},
        {"Enrico Chiesa", 29, Position::FWD, 83, 84, 5.0, 86, 42},
        {"Marco Di Vaio", 23, Position::FWD, 79, 82, 3.0, 82, 40}
      });
    } else if (team.name() == "Fiorentina") {
      addSquad(team, {
        {"Francesco Toldo", 28, Position::GK, 82, 84, 4.0, 84, 82},
        {"Cristiano Lupatelli", 21, Position::GK, 74, 78, 1.0, 76, 74},
        {"Moreno Torricelli", 29, Position::DEF, 78, 80, 2.5, 40, 84},
        {"Daniele Adani", 25, Position::DEF, 77, 82, 2.0, 35, 83},
        {"Tomas Repka", 25, Position::DEF, 79, 80, 2.5, 38, 85},
        {"Daniele Carnasciali", 26, Position::DEF, 75, 78, 1.5, 35, 80},
        {"Michele Serena", 30, Position::DEF, 76, 80, 2.0, 40, 82},
        {"Stefano Fiore", 24, Position::MID, 80, 82, 3.5, 75, 60},
        {"Rui Costa", 27, Position::MID, 88, 80, 9.0, 80, 55},
        {"Edmundo", 31, Position::MID, 82, 84, 4.0, 75, 60},
        {"Luis Oliveira", 30, Position::MID, 79, 82, 3.0, 70, 60},
        {"Emiliano Bigica", 26, Position::MID, 76, 80, 2.0, 55, 78},
        {"Gabriel Batistuta", 30, Position::FWD, 89, 82, 9.0, 92, 45},
        {"Enrico Chiesa", 29, Position::FWD, 83, 84, 5.0, 86, 42},
        {"Nuno Gomes", 23, Position::FWD, 80, 82, 4.0, 82, 40}
      });
    } else if (team.name() == "Udinese") {
      addSquad(team, {
        {"Luigi Turci", 29, Position::GK, 76, 78, 1.5, 78, 76},
        {"Raimondo D'Inzeo", 26, Position::GK, 72, 76, 0.8, 74, 72},
        {"Valerio Bertotto", 26, Position::DEF, 75, 80, 1.5, 35, 82},
        {"Lorenzo Minotti", 32, Position::DEF, 77, 74, 1.5, 30, 84},
        {"Cesare Natali", 20, Position::DEF, 74, 80, 1.5, 35, 80},
        {"Stefano Rossini", 28, Position::DEF, 75, 78, 1.5, 35, 82},
        {"Alessandro Calori", 33, Position::DEF, 76, 76, 1.5, 35, 82},
        {"Giovanni Stroppa", 31, Position::MID, 76, 78, 1.5, 55, 80},
        {"David Pizarro", 20, Position::MID, 78, 82, 3.0, 65, 75},
        {"Roberto Muzzi", 28, Position::MID, 79, 80, 2.5, 70, 70},
        {"Giampiero Pinzi", 18, Position::MID, 74, 80, 1.5, 60, 75},
        {"Martin Jorgensen", 24, Position::MID, 80, 84, 3.5, 72, 72},
        {"Oliver Bierhoff", 31, Position::FWD, 83, 78, 4.5, 90, 35},
        {"Marcio Amoroso", 25, Position::FWD, 82, 80, 4.0, 86, 40},
        {"Abel Balbo", 33, Position::FWD, 80, 74, 2.5, 84, 38},
        {"Vincenzo Iaquinta", 20, Position::FWD, 76, 80, 2.5, 80, 38},
        {"Jorgen Pettersson", 24, Position::FWD, 77, 78, 2.0, 78, 35}
      });
    }
  } else if (league == LeagueType::PREMIER_LEAGUE_2003) {
    if (team.name() == "Arsenal") {
      addSquad(team, {
        {"Jens Lehmann", 33, Position::GK, 84, 82, 5.0, 86, 84},
        {"Stuart Taylor", 22, Position::GK, 74, 78, 1.0, 76, 74},
        {"Lauren", 26, Position::DEF, 82, 86, 4.5, 45, 86},
        {"Sol Campbell", 29, Position::DEF, 85, 84, 6.0, 35, 90},
        {"Kolo Toure", 22, Position::DEF, 80, 86, 4.0, 35, 85},
        {"Ashley Cole", 22, Position::DEF, 83, 88, 5.0, 45, 86},
        {"Martin Keown", 37, Position::DEF, 78, 76, 2.0, 30, 84},
        {"Pascal Cygan", 29, Position::DEF, 77, 80, 2.5, 35, 82},
        {"Patrick Vieira", 27, Position::MID, 88, 88, 9.0, 65, 88},
        {"Gilberto Silva", 27, Position::MID, 82, 86, 4.5, 55, 86},
        {"Freddie Ljungberg", 26, Position::MID, 84, 84, 6.0, 80, 60},
        {"Robert Pires", 30, Position::MID, 86, 82, 7.0, 82, 55},
        {"Edu", 25, Position::MID, 80, 82, 4.0, 70, 65},
        {"Ray Parlour", 30, Position::MID, 78, 82, 3.0, 60, 80},
        {"Thierry Henry", 26, Position::FWD, 92, 88, 15.0, 94, 45},
        {"Dennis Bergkamp", 34, Position::FWD, 88, 78, 6.0, 88, 50},
        {"Jose Antonio Reyes", 20, Position::FWD, 82, 84, 5.0, 84, 40},
        {"Nwankwo Kanu", 27, Position::FWD, 80, 76, 3.5, 82, 38},
        {"Sylvain Wiltord", 29, Position::FWD, 82, 82, 4.5, 84, 42}
      });
    } else if (team.name() == "Manchester United") {
      addSquad(team, {
        {"Tim Howard", 24, Position::GK, 80, 84, 3.5, 82, 80},
        {"Roy Carroll", 26, Position::GK, 76, 78, 1.5, 78, 76},
        {"Gary Neville", 28, Position::DEF, 82, 84, 4.5, 40, 86},
        {"Rio Ferdinand", 25, Position::DEF, 86, 84, 7.0, 35, 90},
        {"Mikaël Silvestre", 26, Position::DEF, 80, 82, 4.0, 35, 84},
        {"Phil Neville", 26, Position::DEF, 78, 84, 3.0, 40, 82},
        {"John O'Shea", 22, Position::DEF, 77, 82, 2.5, 35, 80},
        {"Wes Brown", 24, Position::DEF, 78, 82, 3.0, 35, 82},
        {"Roy Keane", 32, Position::MID, 86, 84, 6.0, 60, 88},
        {"Paul Scholes", 29, Position::MID, 88, 82, 8.0, 80, 70},
        {"Ryan Giggs", 30, Position::MID, 86, 84, 7.0, 75, 65},
        {"David Beckham", 28, Position::MID, 88, 80, 9.0, 85, 60},
        {"Cristiano Ronaldo", 18, Position::MID, 80, 86, 5.0, 75, 55},
        {"Nicky Butt", 28, Position::MID, 80, 82, 4.0, 55, 82},
        {"Quinton Fortune", 26, Position::MID, 78, 80, 3.0, 65, 75},
        {"Ruud van Nistelrooy", 27, Position::FWD, 90, 82, 12.0, 94, 40},
        {"Ole Gunnar Solskjaer", 30, Position::FWD, 84, 80, 5.0, 88, 38},
        {"Louis Saha", 25, Position::FWD, 82, 82, 4.5, 86, 40}
      });
    } else if (team.name() == "Chelsea") {
      addSquad(team, {
        {"Carlo Cudicini", 30, Position::GK, 82, 80, 4.0, 84, 82},
        {"Neil Sullivan", 33, Position::GK, 76, 76, 1.5, 78, 76},
        {"William Gallas", 26, Position::DEF, 82, 84, 4.5, 35, 86},
        {"John Terry", 23, Position::DEF, 82, 84, 4.5, 35, 88},
        {"Wayne Bridge", 23, Position::DEF, 80, 84, 4.0, 40, 84},
        {"Mario Melchiot", 27, Position::DEF, 78, 82, 3.0, 35, 82},
        {"Celestine Babayaro", 25, Position::DEF, 79, 84, 3.0, 40, 82},
        {"Graeme Le Saux", 34, Position::DEF, 77, 76, 2.0, 35, 82},
        {"Claude Makelele", 30, Position::MID, 84, 86, 6.0, 50, 88},
        {"Frank Lampard", 25, Position::MID, 86, 88, 8.0, 82, 70},
        {"Joe Cole", 22, Position::MID, 82, 84, 5.0, 75, 60},
        {"Damien Duff", 24, Position::MID, 84, 86, 6.0, 78, 60},
        {"Geremi", 25, Position::MID, 80, 84, 4.5, 65, 75},
        {"Scott Parker", 23, Position::MID, 78, 82, 3.0, 60, 80},
        {"Adrian Mutu", 24, Position::FWD, 82, 80, 5.0, 84, 45},
        {"Hernan Crespo", 28, Position::FWD, 86, 82, 7.0, 88, 45},
        {"Jimmy Floyd Hasselbaink", 31, Position::FWD, 84, 80, 5.0, 86, 42},
        {"Eidur Gudjohnsen", 25, Position::FWD, 82, 80, 4.5, 84, 42}
      });
    } else if (team.name() == "Liverpool") {
      addSquad(team, {
        {"Jerzy Dudek", 30, Position::GK, 82, 80, 4.0, 84, 82},
        {"Chris Kirkland", 22, Position::GK, 76, 80, 2.0, 78, 76},
        {"Jamie Carragher", 25, Position::DEF, 82, 86, 4.5, 35, 88},
        {"Sami Hyypiä", 30, Position::DEF, 83, 80, 4.5, 35, 89},
        {"John Arne Riise", 23, Position::DEF, 82, 86, 4.5, 65, 82},
        {"Steve Finnan", 27, Position::DEF, 79, 84, 3.0, 40, 84},
        {"Djimi Traore", 23, Position::DEF, 76, 82, 2.0, 35, 82},
        {"Dietmar Hamann", 30, Position::MID, 82, 80, 4.0, 55, 84},
        {"Steven Gerrard", 23, Position::MID, 88, 88, 9.0, 80, 75},
        {"Danny Murphy", 26, Position::MID, 80, 82, 4.0, 70, 75},
        {"Harry Kewell", 25, Position::MID, 82, 80, 4.5, 75, 60},
        {"Vladimir Smicer", 30, Position::MID, 78, 78, 2.5, 70, 65},
        {"Bruno Cheyrou", 25, Position::MID, 76, 80, 2.0, 65, 70},
        {"Michael Owen", 24, Position::FWD, 88, 84, 10.0, 90, 40},
        {"Emile Heskey", 25, Position::FWD, 80, 84, 4.0, 78, 45},
        {"Milan Baros", 22, Position::FWD, 80, 82, 4.0, 82, 40},
        {"Salif Diao", 26, Position::FWD, 76, 82, 2.5, 70, 40}
      });
    } else if (team.name() == "Newcastle") {
      addSquad(team, {
        {"Shay Given", 27, Position::GK, 84, 84, 5.0, 86, 84},
        {"Steve Harper", 28, Position::GK, 76, 78, 1.5, 78, 76},
        {"Nikos Dabizas", 30, Position::DEF, 78, 80, 2.5, 35, 84},
        {"Jonathan Woodgate", 23, Position::DEF, 82, 82, 4.5, 35, 88},
        {"Sol Campbell", 29, Position::DEF, 85, 84, 6.0, 35, 90},
        {"Bernard Lambourde", 31, Position::DEF, 76, 78, 2.0, 30, 82},
        {"Aaron Hughes", 24, Position::DEF, 78, 82, 2.5, 35, 84},
        {"Jermaine Jenas", 20, Position::MID, 78, 84, 3.0, 65, 75},
        {"Kieron Dyer", 24, Position::MID, 82, 84, 4.5, 70, 70},
        {"Gary Speed", 34, Position::MID, 80, 82, 3.5, 60, 80},
        {"Laurent Robert", 28, Position::MID, 80, 80, 3.5, 75, 55},
        {"Nolberto Solano", 29, Position::MID, 79, 82, 3.0, 70, 65},
        {"Alan Shearer", 33, Position::FWD, 86, 78, 5.0, 92, 40},
        {"Craig Bellamy", 24, Position::FWD, 82, 86, 4.5, 84, 45},
        {"Shola Ameobi", 22, Position::FWD, 78, 80, 3.0, 80, 40},
        {"Lomana LuaLua", 22, Position::FWD, 78, 84, 3.0, 82, 42}
      });
    } else if (team.name() == "Leeds") {
      addSquad(team, {
        {"Paul Robinson", 24, Position::GK, 78, 82, 2.5, 80, 78},
        {"Nick Colgan", 31, Position::GK, 74, 76, 1.0, 76, 74},
        {"Stephen Kelly", 20, Position::DEF, 74, 80, 1.5, 35, 78},
        {"Jonathan Woodgate", 23, Position::DEF, 82, 82, 4.5, 35, 88},
        {"Danny Mills", 26, Position::DEF, 78, 82, 2.5, 40, 82},
        {"Eric Bakari", 21, Position::DEF, 74, 82, 1.5, 35, 78},
        {"Gary Kelly", 29, Position::DEF, 77, 80, 2.0, 35, 80},
        {"Matthew Kilgallon", 19, Position::DEF, 72, 80, 1.0, 35, 78},
        {"David Batty", 34, Position::MID, 78, 80, 2.5, 45, 84},
        {"Alan Smith", 23, Position::MID, 80, 84, 3.5, 65, 75},
        {"Harry Kewell", 25, Position::MID, 82, 80, 4.5, 75, 60},
        {"Eirik Bakke", 26, Position::MID, 76, 82, 2.5, 55, 80},
        {"Shaun Derry", 25, Position::MID, 76, 80, 2.0, 60, 78},
        {"Mark Viduka", 28, Position::FWD, 84, 78, 5.0, 86, 42},
        {"James Milner", 17, Position::FWD, 74, 82, 1.5, 70, 40},
        {"Robbie Blake", 27, Position::FWD, 78, 80, 2.5, 80, 38}
      });
    } else if (team.name() == "Aston Villa") {
      addSquad(team, {
        {"Peter Enckelman", 26, Position::GK, 76, 80, 2.0, 78, 76},
        {"Thomas Sorensen", 27, Position::GK, 80, 82, 3.5, 82, 80},
        {"Olof Mellberg", 26, Position::DEF, 80, 82, 3.5, 35, 86},
        {"Jlloyd Samuel", 22, Position::DEF, 77, 82, 2.5, 40, 82},
        {"Bo Svensson", 24, Position::DEF, 76, 80, 2.0, 35, 82},
        {"Mark Delaney", 28, Position::DEF, 75, 78, 1.8, 40, 80},
        {"Ronny Johnsen", 34, Position::DEF, 77, 76, 2.0, 35, 84},
        {"Gareth Barry", 22, Position::MID, 80, 84, 4.0, 60, 80},
        {"Steven Davis", 18, Position::MID, 72, 80, 1.0, 55, 70},
        {"Thomas Hitzlsperger", 21, Position::MID, 78, 82, 3.0, 65, 75},
        {"Lee Hendrie", 26, Position::MID, 78, 80, 2.5, 65, 75},
        {"Gavin McCann", 25, Position::MID, 76, 82, 2.5, 55, 80},
        {"Juan Pablo Angel", 28, Position::FWD, 82, 78, 4.0, 84, 42},
        {"Darius Vassell", 23, Position::FWD, 82, 84, 4.5, 84, 45},
        {"Milan Baros", 22, Position::FWD, 80, 82, 4.0, 82, 40},
        {"John Carew", 24, Position::FWD, 80, 82, 4.0, 82, 42},
        {"Peter Crouch", 22, Position::FWD, 76, 82, 2.5, 78, 40}
      });
    } else if (team.name() == "Tottenham") {
      addSquad(team, {
        {"Kasey Keller", 34, Position::GK, 78, 76, 2.0, 80, 78},
        {"Ian Walker", 32, Position::GK, 76, 76, 1.5, 78, 76},
        {"Stephen Carr", 27, Position::DEF, 79, 82, 3.0, 35, 84},
        {"Ledley King", 23, Position::DEF, 82, 84, 4.5, 35, 88},
        {"Anthony Gardner", 23, Position::DEF, 78, 82, 2.5, 35, 82},
        {"Noureddine Naybet", 33, Position::DEF, 80, 78, 3.0, 35, 86},
        {"Paul Stalteri", 26, Position::DEF, 78, 82, 2.5, 40, 82},
        {"Dean Richards", 29, Position::DEF, 77, 78, 2.0, 35, 82},
        {"Jamie Redknapp", 30, Position::MID, 80, 78, 3.5, 65, 70},
        {"Jermaine Jenas", 20, Position::MID, 78, 84, 3.0, 65, 75},
        {"Darren Anderton", 31, Position::MID, 79, 78, 3.0, 70, 65},
        {"Edgar Davids", 30, Position::MID, 82, 84, 4.5, 60, 82},
        {"Michael Brown", 26, Position::MID, 77, 82, 2.5, 62, 78},
        {"Robbie Keane", 23, Position::FWD, 84, 82, 5.0, 86, 45},
        {"Frederic Kanoute", 26, Position::FWD, 80, 80, 3.5, 82, 42},
        {"Defoe", 21, Position::FWD, 78, 82, 3.0, 84, 40},
        {"Mido", 20, Position::FWD, 78, 80, 3.0, 82, 40}
      });
    }
  } else if (league == LeagueType::LA_LIGA_2011) {
    if (team.name() == "Barcelona") {
      addSquad(team, {
        {"Victor Valdes", 29, Position::GK, 86, 84, 6.0, 88, 86},
        {"Jose Manuel Pinto", 36, Position::GK, 78, 76, 1.5, 80, 78},
        {"Dani Alves", 28, Position::DEF, 86, 88, 8.0, 55, 88},
        {"Gerard Pique", 24, Position::DEF, 86, 84, 7.0, 40, 90},
        {"Carles Puyol", 33, Position::DEF, 86, 84, 6.0, 35, 92},
        {"Adriano", 27, Position::DEF, 80, 86, 4.0, 45, 84},
        {"Eric Abidal", 32, Position::DEF, 82, 82, 4.5, 35, 86},
        {"Javier Mascherano", 27, Position::DEF, 84, 84, 6.0, 40, 88},
        {"Xavi", 31, Position::MID, 92, 82, 12.0, 75, 70},
        {"Andres Iniesta", 27, Position::MID, 92, 84, 12.0, 80, 65},
        {"Sergio Busquets", 23, Position::MID, 86, 86, 8.0, 55, 88},
        {"Cesc Fabregas", 24, Position::MID, 88, 82, 9.0, 82, 65},
        {"Thiago", 20, Position::MID, 82, 84, 4.0, 75, 60},
        {"Seydou Keita", 31, Position::MID, 82, 84, 4.5, 60, 82},
        {"Lionel Messi", 24, Position::FWD, 96, 84, 20.0, 96, 45},
        {"Alexis Sanchez", 22, Position::FWD, 86, 88, 9.0, 86, 50},
        {"David Villa", 29, Position::FWD, 88, 82, 10.0, 90, 45},
        {"Pedro", 24, Position::FWD, 84, 86, 6.0, 82, 55}
      });
    } else if (team.name() == "Real Madrid") {
      addSquad(team, {
        {"Iker Casillas", 30, Position::GK, 90, 86, 10.0, 92, 90},
        {"Antonio Adan", 24, Position::GK, 76, 80, 1.5, 78, 76},
        {"Sergio Ramos", 25, Position::DEF, 86, 88, 8.0, 55, 90},
        {"Pepe", 28, Position::DEF, 84, 86, 6.0, 35, 90},
        {"Ricardo Carvalho", 33, Position::DEF, 84, 80, 5.0, 30, 88},
        {"Marcelo", 23, Position::DEF, 84, 88, 6.0, 50, 86},
        {"Fábio Coentrão", 23, Position::DEF, 80, 86, 4.5, 45, 84},
        {"Raul Albiol", 26, Position::DEF, 82, 82, 4.5, 35, 88},
        {"Xabi Alonso", 30, Position::MID, 88, 82, 9.0, 75, 80},
        {"Mesut Ozil", 23, Position::MID, 88, 82, 9.0, 80, 60},
        {"Angel Di Maria", 23, Position::MID, 86, 88, 8.0, 82, 60},
        {"Lassana Diarra", 26, Position::MID, 82, 86, 5.0, 55, 86},
        {"Sami Khedira", 24, Position::MID, 82, 86, 5.0, 60, 84},
        {"Hamit Altintop", 29, Position::MID, 80, 80, 3.5, 70, 75},
        {"Cristiano Ronaldo", 26, Position::FWD, 94, 88, 18.0, 96, 45},
        {"Karim Benzema", 23, Position::FWD, 88, 82, 10.0, 90, 45},
        {"Gonzalo Higuain", 23, Position::FWD, 86, 82, 8.0, 88, 42},
        {"Kaka", 29, Position::FWD, 86, 80, 7.0, 86, 50},
        {"Jose Callejon", 24, Position::FWD, 78, 82, 3.0, 80, 40}
      });
    } else if (team.name() == "Valencia") {
      addSquad(team, {
        {"Diego Alves", 26, Position::GK, 80, 84, 3.5, 82, 80},
        {"Cesar Sanchez", 40, Position::GK, 76, 74, 1.0, 78, 76},
        {"Miguel", 31, Position::DEF, 80, 82, 3.5, 40, 84},
        {"Adil Rami", 25, Position::DEF, 82, 84, 4.5, 35, 88},
        {"Jeremy Mathieu", 28, Position::DEF, 80, 82, 3.5, 35, 86},
        {"Jordi Alba", 22, Position::DEF, 82, 88, 4.5, 45, 86},
        {"Ricardo Costa", 30, Position::DEF, 80, 80, 3.5, 35, 86},
        {"Aymen Abdennour", 22, Position::DEF, 78, 82, 3.0, 35, 84},
        {"Tino Costa", 26, Position::MID, 82, 84, 4.5, 70, 80},
        {"Ever Banega", 23, Position::MID, 82, 80, 4.5, 75, 70},
        {"Sofiane Feghouli", 21, Position::MID, 80, 84, 4.0, 75, 65},
        {"Pablo Hernandez", 26, Position::MID, 80, 82, 4.0, 78, 60},
        {"Mehmet Topal", 25, Position::MID, 78, 82, 3.0, 60, 80},
        {"Pablo Piatti", 22, Position::MID, 78, 82, 3.0, 75, 60},
        {"Roberto Soldado", 26, Position::FWD, 84, 82, 5.0, 88, 42},
        {"Jonas", 27, Position::FWD, 82, 80, 4.5, 86, 40},
        {"Aritz Aduriz", 30, Position::FWD, 80, 78, 3.5, 84, 38}
      });
    } else if (team.name() == "Villarreal") {
      addSquad(team, {
        {"Diego Lopez", 30, Position::GK, 82, 82, 4.0, 84, 82},
        {"Juan Carlos", 24, Position::GK, 74, 78, 1.0, 76, 74},
        {"Mario Gaspar", 21, Position::DEF, 78, 84, 2.5, 35, 82},
        {"Mateo Musacchio", 21, Position::DEF, 80, 82, 3.5, 35, 86},
        {"Joan Capdevila", 33, Position::DEF, 80, 78, 3.0, 30, 84},
        {"Carlos Marchena", 32, Position::DEF, 80, 78, 3.0, 35, 86},
        {"Javier Mateos", 24, Position::DEF, 76, 80, 2.0, 35, 82},
        {"Cani", 30, Position::MID, 82, 82, 4.0, 75, 70},
        {"Bruno Soriano", 27, Position::MID, 82, 84, 4.0, 60, 84},
        {"Santi Cazorla", 27, Position::MID, 86, 82, 6.0, 80, 65},
        {"Jonathan de Guzman", 24, Position::MID, 80, 82, 3.5, 70, 70},
        {"Marcos Senna", 25, Position::MID, 80, 84, 3.5, 65, 84},
        {"Giuseppe Rossi", 24, Position::FWD, 84, 80, 5.0, 88, 42},
        {"Nilmar", 27, Position::FWD, 82, 82, 4.5, 84, 40},
        {"Marco Ruben", 25, Position::FWD, 78, 80, 3.0, 82, 40}
      });
    } else if (team.name() == "Malaga") {
      addSquad(team, {
        {"Willy Caballero", 30, Position::GK, 82, 84, 4.0, 84, 82},
        {"Rui", 32, Position::GK, 74, 76, 1.0, 76, 74},
        {"Jesus Gamez", 26, Position::DEF, 79, 84, 3.0, 35, 84},
        {"Martin Demichelis", 30, Position::DEF, 82, 80, 4.0, 35, 88},
        {"Weligton", 32, Position::DEF, 80, 78, 3.0, 30, 86},
        {"Eliseu", 28, Position::DEF, 79, 82, 3.0, 40, 82},
        {"Patrick Mtiliga", 30, Position::DEF, 76, 80, 2.0, 35, 82},
        {"Jeremy Toulalan", 28, Position::MID, 82, 84, 4.5, 55, 86},
        {"Ignacio Camacho", 21, Position::MID, 80, 82, 3.5, 60, 82},
        {"Isco", 19, Position::MID, 82, 82, 4.5, 78, 60},
        {"Joaquin", 30, Position::MID, 84, 82, 5.0, 80, 65},
        {"Duda", 31, Position::MID, 78, 80, 2.5, 70, 70},
        {"Francisco Portillo", 21, Position::MID, 76, 80, 2.0, 65, 70},
        {"Ruud van Nistelrooy", 35, Position::FWD, 84, 76, 3.0, 88, 40},
        {"Salomon Rondon", 22, Position::FWD, 78, 82, 3.0, 82, 42},
        {"Manu del Moral", 27, Position::FWD, 78, 80, 2.5, 80, 38}
      });
    } else if (team.name() == "Atletico Madrid") {
      addSquad(team, {
        {"Thibaut Courtois", 19, Position::GK, 82, 86, 4.5, 84, 82},
        {"Sergio Asenjo", 22, Position::GK, 76, 80, 2.0, 78, 76},
        {"Juanfran", 26, Position::DEF, 82, 86, 4.5, 40, 86},
        {"Diego Godin", 25, Position::DEF, 84, 84, 5.0, 35, 90},
        {"Miranda", 27, Position::DEF, 82, 84, 4.5, 35, 88},
        {"Filipe Luis", 26, Position::DEF, 82, 84, 4.5, 45, 86},
        {"Silvio", 26, Position::DEF, 78, 82, 2.5, 35, 84},
        {"Gabi", 28, Position::MID, 82, 84, 4.5, 60, 84},
        {"Tiago", 30, Position::MID, 82, 82, 4.0, 60, 82},
        {"Koke", 19, Position::MID, 80, 84, 3.5, 70, 75},
        {"Arda Turan", 24, Position::MID, 84, 84, 5.0, 75, 70},
        {"Mario Suarez", 24, Position::MID, 78, 82, 3.0, 60, 80},
        {"Jose Antonio Reyes", 28, Position::MID, 80, 80, 3.5, 75, 60},
        {"Radamel Falcao", 25, Position::FWD, 90, 84, 12.0, 92, 45},
        {"Diego", 26, Position::FWD, 84, 82, 5.0, 86, 45},
        {"Adrian Lopez", 23, Position::FWD, 82, 82, 4.5, 84, 42},
        {"Pizzi", 22, Position::FWD, 78, 80, 3.0, 82, 40}
      });
    } else if (team.name() == "Athletic Bilbao") {
      addSquad(team, {
        {"Gorka Iraizoz", 30, Position::GK, 80, 82, 3.5, 82, 80},
        {"Iago Herrerin", 23, Position::GK, 74, 78, 1.0, 76, 74},
        {"Andoni Iraola", 29, Position::DEF, 80, 84, 3.5, 40, 84},
        {"Mikel San Jose", 22, Position::DEF, 80, 82, 3.5, 35, 86},
        {"Carlos Gurpegi", 31, Position::DEF, 79, 80, 3.0, 35, 84},
        {"Oscar De Marcos", 22, Position::DEF, 78, 84, 2.5, 40, 82},
        {"Aitor Ocio", 34, Position::DEF, 78, 78, 2.0, 35, 84},
        {"Iker Muniain", 18, Position::MID, 80, 84, 4.0, 75, 60},
        {"Markel Susaeta", 24, Position::MID, 82, 84, 4.5, 78, 65},
        {"Ander Herrera", 22, Position::MID, 80, 82, 4.0, 70, 75},
        {"Ibai Gomez", 22, Position::MID, 78, 82, 3.0, 75, 60},
        {"Javier Martinez", 23, Position::MID, 82, 84, 4.5, 60, 82},
        {"Fernando Llorente", 26, Position::FWD, 84, 82, 5.0, 86, 45},
        {"Aritz Aduriz", 30, Position::FWD, 82, 80, 4.0, 86, 42},
        {"Iker Muniain", 18, Position::FWD, 80, 84, 4.0, 82, 40}
      });
    } else if (team.name() == "Sevilla") {
      addSquad(team, {
        {"Andres Palop", 38, Position::GK, 80, 76, 2.5, 82, 80},
        {"Javi Varas", 29, Position::GK, 74, 78, 1.0, 76, 74},
        {"Coke", 24, Position::DEF, 79, 84, 3.0, 40, 82},
        {"Emir Spahic", 31, Position::DEF, 82, 80, 4.0, 35, 88},
        {"Fernando Navarro", 29, Position::DEF, 80, 82, 3.5, 35, 86},
        {"Federico Fazio", 24, Position::DEF, 80, 82, 3.5, 35, 86},
        {"Julien Escude", 32, Position::DEF, 78, 78, 2.5, 35, 84},
        {"Ivan Rakitic", 23, Position::MID, 84, 84, 5.0, 75, 75},
        {"Jesus Navas", 26, Position::MID, 84, 86, 5.0, 78, 60},
        {"Diego Perotti", 23, Position::MID, 80, 82, 4.0, 75, 60},
        {"Jose Campaña", 18, Position::MID, 76, 80, 2.0, 65, 70},
        {"Rodri", 25, Position::MID, 78, 82, 3.0, 60, 80},
        {"Alvaro Negredo", 26, Position::FWD, 84, 82, 5.0, 88, 42},
        {"Frederic Kanoute", 34, Position::FWD, 82, 76, 3.0, 86, 40},
        {"Manu del Moral", 27, Position::FWD, 78, 80, 2.5, 80, 38}
      });
    }
  }
}

void SquadLoader::addSquad(Team& team, const std::vector<RawPlayer>& data) {
  for (const auto& p : data) {
    if (p.pos == Position::GK) {
      team.addPlayer(std::make_unique<Goalkeeper>(
          p.name, p.age, p.skill, p.stamina, p.value, p.stat1, p.stat2));
    } else {
      team.addPlayer(std::make_unique<FieldPlayer>(
          p.name, p.age, p.pos, p.skill, p.stamina, p.value, p.stat1, p.stat2));
    }
  }
}