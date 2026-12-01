# Football Manager Simulator

Konsolowy symulator menedżera piłkarskiego napisany w C++17. Gracz wybiera jedną z trzech lig, obejmuje drużynę, zmienia jej formację, sprawdza skład i rozgrywa sezon składający się z 14 kolejek.

## Funkcjonalności

- Trzy ligi, po osiem drużyn w każdej:
  - Serie A 1999/2000
  - Premier League 2003/2004
  - La Liga 2011/2012
- Gotowi menedżerowie i składy zawodników dla wszystkich drużyn.
- Pięć formacji: 4-4-2, 4-3-3, 3-5-2, 5-3-2 i 4-5-1.
- Wyświetlanie jedenastki wybieranej na podstawie formacji i umiejętności zawodników.
- Zapowiedź meczu na początku każdej kolejki. Zawiera przeciwnika, formację, styl gry oraz średni rating pierwszej jedenastki obu zespołów. Pojawia się raz na kolejkę, także gdy gracz wraca do menu.
- Symulacja całej kolejki i prezentacja wyników, w tym wyniku drużyny gracza.
- Tabela ligowa aktualizowana po każdym meczu. Przy równej liczbie punktów decydują kolejno różnica bramek i liczba zdobytych bramek.
- Obsługa nieprawidłowych wyborów oraz błędnych danych wprowadzonych w menu.

## Wymagania

- Windows
- kompilator `g++` z obsługą C++17, np. z pakietu MSYS2 UCRT64

Skrypt `build.bat` korzysta z domyślnej lokalizacji MSYS2: `C:\msys64\ucrt64\bin`.

## Kompilacja i uruchomienie

W PowerShellu, w katalogu głównym repozytorium, uruchom:

```powershell
.\build.bat
```

Skrypt kompiluje wszystkie pliki `src\*.cpp` do `manager.exe`, a następnie uruchamia grę. Aby skompilować ręcznie:

## Jak grać

1. Wybierz ligę, wpisując `1`, `2` lub `3`.
2. Wybierz jedną z ośmiu drużyn.
3. Na początku kolejki zobaczysz zapowiedź swojego meczu. Dopiero potem pojawi się menu, więc nadal możesz zmienić formację przed symulacją.
4. Wybierz jedną z opcji:
   - `1` — zarządzanie drużyną:
     - `1` — zmiana formacji;
     - `2` — wyświetlenie jedenastki;
     - `0` — powrót do menu kolejki.
   - `2` — rozegranie kolejki;
   - `3` — wyświetlenie tabeli;
   - `0` — zakończenie sezonu przed czasem.
5. Po rozegraniu kolejki program wyświetli wyniki i przejdzie do kolejnej.

Sezon kończy się automatycznie po 14 kolejkach. Wyniki meczów są losowane, dlatego kolejne uruchomienia mogą dać różne rezultaty.

## Przykład

Przykładowy początek rozgrywki po wybraniu Serie A i Juventusu:

```text
Wybierz lige (1-3): 1
Wybierz druzyne (1-8): 1
Gratulacje! Zostales menedzerem Juventus!

--- ZAPOWIEDZ MECZU ---
Mecz: Juventus - Udinese
Twoja druzyna (gospodarz): Juventus
  Sredni rating pierwszej jedenastki: ...
  Formacja: 4-4-2
  Styl gry: Defensywna
Przeciwnik: Udinese
  Sredni rating pierwszej jedenastki: ...
  Formacja: 4-4-2
  Styl gry: Kontra

1. Zarzadzaj druzyna
2. Symuluj kolejke
3. Wyswietl tabele ligowa
0. Zakoncz sezon
Wybierz opcje: 1
```

Gracz może teraz wybrać zmianę formacji, a następnie wrócić do menu i wpisać `2`, aby rozegrać kolejkę.

Przykład zmiany ustawienia na 4-3-3:

```text
Wybierz opcje: 1
1. 4-4-2
2. 4-3-3
3. 3-5-2
4. 5-3-2
5. 4-5-1
Wybierz formacje (1-5): 2
Zmieniono formacje na 4-3-3
```

Po rozegraniu meczu program pokazuje wynik, na przykład:

```text
Juventus 2 - 1 Udinese
```

## Jak obliczana jest siła drużyny

- Rating przed meczem to średnia umiejętności zawodników wybranych do aktualnej pierwszej jedenastki. Przy niepełnej jedenastce rating wynosi `0`.
- Siła wykorzystywana w meczu uwzględnia średni rating jedenastki, synergię formacji ze stylem menedżera oraz bonus menedżera.
- Synergia formacji zależy od odległości jej układu od preferowanego układu dla danego stylu; jej wartość nie spada poniżej `0.90`.
- Wynik meczu jest symulowany rozkładem Poissona. Gospodarze otrzymują dodatkowy mnożnik siły `1.10`, a liczba goli każdej drużyny jest ograniczona do 7.
- Zwycięstwo daje 3 punkty, remis 1 punkt, a porażka 0 punktów.

Style menedżerów to: ofensywny, defensywny, kontra, pressing i posiadanie piłki.

## Architektura

Projekt dzieli deklaracje klas na pliki nagłówkowe `.h`, a ich implementacje na pliki `.cpp`.
Enkapsulacja jest realizowana przez pola prywatne i metody publiczne, a polimorfizm przez wirtualne metody klasy bazowej `Player` oraz ich implementacje w klasach pochodnych.

| Klasa / typ | Odpowiedzialność |
| --- | --- |
| `Player` | Abstrakcyjna klasa bazowa zawodnika. Przechowuje m.in. wiek, pozycję, umiejętności, kondycję i wartość rynkową. |
| `FieldPlayer` | Zawodnik z pola; implementuje wirtualne metody klasy `Player` i przechowuje m.in. strzał oraz odbiór. |
| `Goalkeeper` | Bramkarz; implementuje wirtualne metody klasy `Player` i przechowuje refleks oraz ustawianie się. |
| `Manager` | Nazwa menedżera, preferowany styl gry i bonus stylu. |
| `Formation` | Definiuje liczbę obrońców, pomocników i napastników oraz oblicza synergię ze stylem. |
| `Team` | Łączy menedżera, formację i kolekcję polimorficznych zawodników; wybiera jedenastkę i oblicza jej rating. |
| `League` | Przechowuje nazwę ligi i osiem drużyn. |
| `SquadLoader` | Tworzy zawodników dla drużyn na podstawie wybranej ligi. |
| `Match` | Przechowuje uczestników i wynik meczu oraz przeprowadza symulację. |
| `Season` | Generuje terminarz, rozgrywa kolejki i aktualizuje tabelę `Standing`. |
| `Standing` | Dane jednej pozycji w tabeli: rozegrane mecze, zwycięstwa, remisy, porażki, gole i punkty. |

`FieldPlayer` i `Goalkeeper` dziedziczą po abstrakcyjnym `Player`; wywołania metod wirtualnych pozwalają korzystać z obu rodzajów zawodników przez wspólny interfejs. `Team` posiada menedżera i zawodników, a `League` przechowuje drużyny. `Season` agreguje referencje do drużyn ligi, a mecze odnoszą się do swoich gospodarzy i gości.

```mermaid
classDiagram
    class Player {
        <<abstract>>
        -name : string
        -age : int
        -position : Position
        -skill : int
        -stamina : int
        -market_value : double
        -goals_scored : int
        +Player()
        +Player(name, age, position, skill, stamina, value)
        +~Player()
        +attackScore() double
        +defenseScore() double
        +positionFit(slot) double
        +overall() double
        +name() string
        +age() int
        +position() Position
        +skill() int
        +stamina() int
        +marketValue() double
        +goalsScored() int
        +setStamina(value) void
        +setMarketValue(value) void
        +adjustStamina(delta) void
        +addGoal() void
        +operator==(other) bool
        +positionLabel(position)$ string
        #clamp(value, min, max)$ int
    }
    class FieldPlayer {
        -shooting : int
        -tackling : int
        +FieldPlayer()
        +FieldPlayer(name, age, position, skill, stamina, value, shooting, tackling)
        +attackScore() double
        +defenseScore() double
        +positionFit(slot) double
        +shooting() int
        +tackling() int
    }
    class Goalkeeper {
        -reflexes : int
        -positioning : int
        +Goalkeeper()
        +Goalkeeper(name, age, skill, stamina, value, reflexes, positioning)
        +attackScore() double
        +defenseScore() double
        +positionFit(slot) double
        +reflexes() int
        +positioning() int
    }
    class Manager {
        -name : string
        -preferred_style : TacticStyle
        +Manager()
        +Manager(name, preferred_style)
        +name() string
        +preferredStyle() TacticStyle
        +matchesStyle(tactic) bool
        +styleBonus(tactic) double
        +styleLabel(style)$ string
        +styleDescription(style)$ string
    }
    class Formation {
        -type : FormationType
        -name : string
        -defenders : int
        -midfielders : int
        -forwards : int
        -attack_weight : double
        -defense_weight : double
        -slots : Position[]
        +Formation()
        +Formation(type, name, defenders, midfielders, forwards, attack, defense)
        +type() FormationType
        +name() string
        +defenders() int
        +midfielders() int
        +forwards() int
        +attackWeight() double
        +defenseWeight() double
        +slots() Position[]
        +slotCount() int
        +synergyWith(style) double
        +create(type)$ Formation
    }
    class Team {
        -name : string
        -manager : Manager
        -formation : Formation
        -players : Player[]
        +Team(name, manager)
        +name() string
        +manager() Manager
        +formation() Formation
        +addPlayer(player) void
        +setFormation(type) void
        +selectStartingXI() Player[]
        +calculateStrength() double
        +averageStartingXIRating() double
        +playerCount() int
        +playerCountByPosition(position) int
        +getName() string
        +getOverallStrength() double
        -validateSquad() bool
    }
    class League {
        +MAX_TEAMS$
        -name : string
        -teams : Team[]
        +League(type)
        +getName() string
        +getTeams() Team[]
        +displayTable() void
        +operator==(other) bool
        -initializeTeams(type) void
    }
    class SquadLoader {
        +load(team, league)$ void
        -addSquad(team, data)$ void
    }
    class RawPlayer {
        +name : string
        +age : int
        +pos : Position
        +skill : int
        +stamina : int
        +value : double
        +stat1 : int
        +stat2 : int
    }
    class Match {
        -home_team : Team
        -away_team : Team
        -home_score : int
        -away_score : int
        -is_simulated : bool
        +Match(home_team, away_team)
        +simulate() void
        +getHomeTeam() Team
        +getAwayTeam() Team
        +getHomeScore() int
        +getAwayScore() int
        +isSimulated() bool
        +displayResult() void
        -calculateTeamStrength(team) int
    }
    class Season {
        +TOTAL_ROUNDS$
        -teams : Team[]
        -fixtures : Match[][]
        -standings : Standing[]
        -current_round : int
        +Season(teams)
        +generate_schedule() void
        +play_round() void
        +is_finished() bool
        +current_round() int
        +upcoming_fixtures() Match[]
        +current_fixtures() Match[]
        +standings() Standing[]
        +display_table() void
        +display_round_results() void
        -update_standings(match) void
        -sort_standings() void
    }
    class Standing {
        +team_name : string
        +played : int
        +wins : int
        +draws : int
        +losses : int
        +goals_for : int
        +goals_against : int
        +points : int
    }
    class Position {
        <<enumeration>>
        GK
        DEF
        MID
        FWD
    }
    class TacticStyle {
        <<enumeration>>
        ATTACKING
        DEFENSIVE
        COUNTER
        PRESSING
        POSSESSION
    }
    class FormationType {
        <<enumeration>>
        F442
        F433
        F352
        F532
        F451
    }
    class LeagueType {
        <<enumeration>>
        SERIE_A_1999
        PREMIER_LEAGUE_2003
        LA_LIGA_2011
    }

    FieldPlayer --|> Player
    Goalkeeper --|> Player
    Team *-- Manager
    Team *-- Formation
    Team *-- Player
    League "1" *-- "8" Team
    Season "1" o-- "2..*" Team
    Season *-- Match
    Season *-- Standing
    Match --> Team : gospodarze i goscie
    SquadLoader ..> Team
    SquadLoader ..> Position
    SquadLoader ..> LeagueType
    SquadLoader ..> RawPlayer
    League ..> LeagueType
    Manager ..> TacticStyle
    Formation ..> FormationType
    Formation ..> Position
    Player ..> Position
```

## Przeciążenia i obsługa błędów

- `Player::operator==` porównuje zawodników według nazwy i pozycji, a `League::operator==` porównuje ligi według nazwy.
- Operatory strumieniowe `<<` są zdefiniowane dla `Player`, `League`, `Match` i `Season`. Operator `Player <<` jest wykorzystywany przy wyświetlaniu składu.
- Błędne wybory menu oraz nieprawidłowe stany sezonu są sygnalizowane wyjątkami; `main()` przechwytuje je i wyświetla komunikat błędu.

## Struktura katalogów

```text
.
├── build.bat
├── Makefile
├── README.md
└── src/
    ├── player.h / player.cpp
    ├── field_player.h / field_player.cpp
    ├── goalkeeper.h / goalkeeper.cpp
    ├── manager.h / manager.cpp
    ├── formation.h / formation.cpp
    ├── team.h / team.cpp
    ├── league.h / league.cpp
    ├── squad_loader.h / squad_loader.cpp
    ├── match.h / match.cpp
    ├── season.h / season.cpp
    └── types.h
```
