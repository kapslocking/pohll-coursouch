#include "deque.cpp"
#include "file_manager.h"
#include "menu.cpp"
#include "stack.cpp"
#include "team.h"
#include "undo.cpp"
#include <iostream>
#include <string>
#include <type_traits>

static Hand askHandInteractive()
{
    int choice = Input::readInt("Hand (1 - Left, 2 - Right): ", "Hand", 1, 2);
    return (choice == 1) ? Hand::Left : Hand::Right;
}

static Status askStatusInteractive()
{
    int choice = Input::readInt("Status (1 - Ready, 2 - Injured, 3 - Suspended): ", "Status", 1, 3);
    switch (choice)
    {
        case 1:
            return Status::Ready;
        case 2:
            return Status::Injured;
        default:
            return Status::Suspended;
    }
}

static Date askDate(const std::string& prompt, const std::string& fieldName, bool disallowFuture)
{
    std::string raw;
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, raw))
        {
            throw InputException(9, fieldName, "Unexpected end of input stream");
        }
        try
        {
            Date d = Date::fromString(Input::trim(raw));
            if (disallowFuture && d > Date::today())
            {
                throw InputException(23, fieldName, "Birth date cannot be in the future");
            }
            return d;
        }
        catch (const InputException& ex)
        {
            std::cout << ex << '\n';
        }
    }
}

template <typename ConcretePlayer>
static ConcretePlayer createPlayerInteractive(const Team& team)
{
    ConcretePlayer player;
    while (true)
    {
        int num = Input::readInt("Jersey number (1-99): ", "Number", 1, 99);
        if (team.hasNumber(num))
        {
            std::cout << "[Error #28] Player with number " << num << " already exists in team.\n";
            continue;
        }
        player.setNumber(num);
        break;
    }
    player.setSurname(Input::readString("Surname: ", "Surname", 40));
    player.setName(Input::readString("Name: ", "Name", 40));
    player.setBirthDate(askDate("Birth date (dd.mm.yyyy): ", "BirthDate", true));
    player.setHeight(Input::readInt("Height, cm (100-250): ", "Height", 100, 250));
    player.setWeight(Input::readInt("Weight, kg (40-200): ", "Weight", 40, 200));
    player.setHand(askHandInteractive());
    player.setStatus(askStatusInteractive());
    player.setActive(Input::readBool("Active in roster? (yes/no): "));
    player.setContractEnd(askDate("Contract end date (dd.mm.yyyy): ", "ContractEnd", false));

    if constexpr (std::is_base_of_v<Defender, ConcretePlayer>)
    {
        player.setPlusMinus(Input::readInt("Plus/minus (+/-): ", "PlusMinus", -200, 200));
        player.setBlockedShots(Input::readInt("Blocked shots: ", "BlockedShots", 0, 10000));
    }
    else if constexpr (std::is_base_of_v<Forward, ConcretePlayer>)
    {
        player.setShotsOnGoal(Input::readInt("Shots on goal: ", "ShotsOnGoal", 0, 20000));
        player.setGameWinningGoals(Input::readInt("Game-winning goals: ", "GameWinningGoals", 0, 1000));
        if constexpr (std::is_same_v<CenterForward, ConcretePlayer>)
        {
            int total = Input::readInt("Total faceoffs: ", "FaceoffsTotal", 0, 50000);
            int won = Input::readInt("Faceoffs won: ", "FaceoffsWon", 0, total);
            player.setFaceoffs(won, total);
        }
    }
    return player;
}

template <typename ConcretePlayer>
static void runRoleMenu(Deque<ConcretePlayer>& deq,
                        Stack<UndoRecord<ConcretePlayer>>& undoStack,
                        Team& team,
                        const std::string& title,
                        const std::string& defaultTextFile,
                        const std::string& defaultBinFile)
{
    Menu<Deque<ConcretePlayer>> roleMenu("Role Menu: " + title, deq, "Back");

    roleMenu.addItem("Print role table (DequeIterator)", [](Deque<ConcretePlayer>& d)
    {
        if (d.empty())
        {
            std::cout << "Deque is empty.\n";
            return;
        }
        Team::printRole(d, std::cout);
    });

    roleMenu.addItem("Add player (with validation)", [&team, &undoStack, &title](Deque<ConcretePlayer>& d)
    {
        ConcretePlayer created = createPlayerInteractive<ConcretePlayer>(team);
        team.addToRole(d, undoStack, created);
        std::cout << "Player added to " << title << ".\n";
    });

    roleMenu.addItem("Edit player data", [&team, &undoStack](Deque<ConcretePlayer>& d)
    {
        team.editInRole(d, undoStack, DEFAULT_PLAYERS_FILE, DEFAULT_SEASONS_FILE);
    });

    roleMenu.addItem("Add season statistics to player", [&team, &undoStack](Deque<ConcretePlayer>& d)
    {
        team.addSeasonInRole(d, undoStack);
        std::cout << "Season added.\n";
    });
    roleMenu.addItem("Remove season statistics from player", [&team, &undoStack](Deque<ConcretePlayer>& d)
    {
        team.removeSeasonInRole(d, undoStack);
        std::cout << "Season removed.\n";
    });

    roleMenu.addItem("Remove player by number", [&team, &undoStack](Deque<ConcretePlayer>& d)
    {
        int num = Input::readInt("Enter player number (1-99): ", "Number", 1, 99);
        team.removeFromRole(d, undoStack, num);
        std::cout << "Player #" << num << " removed (Undo available).\n";
    });

    roleMenu.addItem("Multi-criteria search in role", [&title](Deque<ConcretePlayer>& d)
    {
        Team::findInRole(d, title);
    });

    roleMenu.addItem("Sort role by field (Algorithms::sort)", [&team, &title](Deque<ConcretePlayer>& d)
    {
        team.sortRole(d, title);
    });

    roleMenu.addItem("Find best/worst players by metrics (STL algorithm)", [&team, &title](Deque<ConcretePlayer>& d)
    {
        team.findBestWorstInRole(d, title);
    });

    roleMenu.addItem("Suggest top-3 replacement candidates", [](Deque<ConcretePlayer>& d)
    {
        int num = Input::readInt("Enter player number (1-99): ", "Number", 1, 99);
        Team::suggestReplacementInRole(d, num);
    });

    roleMenu.addItem("Show player rating dynamics", [](Deque<ConcretePlayer>& d)
    {
        int num = Input::readInt("Enter player number (1-99): ", "Number", 1, 99);
        Team::showRatingChangeInRole(d, num);
    });

    roleMenu.addItem("Undo last action in role (Stack)", [&team, &undoStack](Deque<ConcretePlayer>& d)
    {
        team.undoRole(d, undoStack);
        std::cout << "Last action undone.\n";
    });

    roleMenu.addItem("Save role deque to text file (TextFile)", [&defaultTextFile](Deque<ConcretePlayer>& d)
    {
        TextFile<ConcretePlayer> file(defaultTextFile);
        file.save(d);
        std::cout << "Deque saved to text file " << defaultTextFile << '\n';
    });

    roleMenu.addItem("Load role deque from text file (TextFile)", [&team, &defaultTextFile, &title](Deque<ConcretePlayer>& d)
    {
        TextFile<ConcretePlayer> file(defaultTextFile);
        file.load(d);
        team.logExternalAction("Loaded text deque file for " + title);
        std::cout << "Loaded " << d.size() << " records from " << defaultTextFile << '\n';
    });

    roleMenu.addItem("Save role deque to binary file (BinaryFile)", [&defaultBinFile](Deque<ConcretePlayer>& d)
    {
        BinaryFile<ConcretePlayer> file(defaultBinFile);
        file.save(d);
        std::cout << "Deque saved to binary file " << defaultBinFile << '\n';
    });

    roleMenu.addItem("Load role deque from binary file (BinaryFile)", [&team, &defaultBinFile, &title](Deque<ConcretePlayer>& d)
    {
        BinaryFile<ConcretePlayer> file(defaultBinFile);
        file.load(d);
        team.logExternalAction("Loaded binary deque file for " + title);
        std::cout << "Loaded " << d.size() << " records from " << defaultBinFile << '\n';
    });

    roleMenu.run();
}

static void loadSingleFileInteractive(Team& team)
{
    std::cout << "Enter players file path (Enter for " << DEFAULT_PLAYERS_FILE << "): ";
    std::string path;
    std::getline(std::cin, path);
    path = Input::trim(path);
    if (path.empty())
    {
        path = DEFAULT_PLAYERS_FILE;
    }
    team.loadFromFile(path, DEFAULT_SEASONS_FILE, true);
    std::cout << "Loaded players from " << path << ": " << team.size() << '\n';
}

static void runFilesSubmenu(Team& team)
{
    Menu<Team> fileMenu("Team Files (Text and Binary)", team, "Back");

    fileMenu.addItem("Load ALL role files (players_*.txt + seasons.txt)", [](Team& t)
    {
        t.loadAllRoleFiles(".", DEFAULT_SEASONS_FILE);
        std::cout << "Loaded players from all players_*.txt files: " << t.size() << '\n';
    });

    fileMenu.addItem("Load ONE players file (choose path + seasons.txt)", [](Team& t)
    {
        loadSingleFileInteractive(t);
    });

    fileMenu.addItem("Load from binary file (team.bin)", [](Team& t)
    {
        t.loadFromBinary(DEFAULT_BINARY_FILE);
        std::cout << "Loaded players from binary file: " << t.size() << '\n';
    });

    fileMenu.addItem("Save to text files (players*.txt + seasons.txt)", [](Team& t)
    {
        t.saveToFile(DEFAULT_PLAYERS_FILE, DEFAULT_SEASONS_FILE);
        std::cout << "Text files updated.\n";
    });

    fileMenu.addItem("Save to binary file (team.bin)", [](Team& t)
    {
        t.saveToBinary(DEFAULT_BINARY_FILE);
        std::cout << "Team saved to binary file " << DEFAULT_BINARY_FILE << '\n';
    });

    fileMenu.addItem("Save per-role report (team_report.txt)", [](Team& t)
    {
        File reportFile("team_report.txt");
        std::ofstream out = reportFile.openWrite();
        out << "=== Team Roster by Role | saved " << Date::today().toString() << " ===\n";
        t.print(out);
        t.logExternalAction("Generated report team_report.txt");
        std::cout << "Report saved to team_report.txt\n";
    });

    fileMenu.run();
}

static void askStartupLoad(Team& team)
{
    std::cout << "=== Hockey Team Player Management System ===\n"
              << "Select initial data source:\n"
              << " 1. All role files (players_*.txt + " << DEFAULT_SEASONS_FILE << ")\n"
              << " 2. Single text file (choose path + " << DEFAULT_SEASONS_FILE << ")\n"
              << " 3. Binary file (" << DEFAULT_BINARY_FILE << ")\n"
              << " 4. Start with empty roster (manual input)\n";
    int mode = Input::readInt("Your choice (1-4): ", "LoadMode", 1, 4);
    try
    {
        if (mode == 1)
        {
            team.loadAllRoleFiles(".", DEFAULT_SEASONS_FILE);
            std::cout << "Loaded players from all players_*.txt files: " << team.size() << '\n';
        }
        else if (mode == 2)
        {
            loadSingleFileInteractive(team);
        }
        else if (mode == 3)
        {
            team.loadFromBinary(DEFAULT_BINARY_FILE);
            std::cout << "Loaded players from binary file: " << team.size() << '\n';
        }
    }
    catch (const AppException& ex)
    {
        std::cout << ex << "\nStarting with empty roster.\n";
    }
}

static void askExitSave(Team& team)
{
    if (team.size() == 0)
    {
        return;
    }
    std::cout << "\nSave data before exit?\n"
              << " 1. To text files (data/players*.txt + data/seasons.txt)\n"
              << " 2. To binary file (data/team.bin)\n"
              << " 3. To both formats (text + binary)\n"
              << " 0. Exit without saving\n";
    try
    {
        int choice = Input::readInt("Select option (0-3): ", "ExitSave", 0, 3);
        if (choice == 1 || choice == 3)
        {
            team.saveToFile(DEFAULT_PLAYERS_FILE, DEFAULT_SEASONS_FILE);
            std::cout << "Text files saved.\n";
        }
        if (choice == 2 || choice == 3)
        {
            team.saveToBinary(DEFAULT_BINARY_FILE);
            std::cout << "Binary file saved.\n";
        }
    }
    catch (const AppException& ex)
    {
        std::cout << ex << '\n';
    }
}

int main()
{
    Team team;
    try
    {
        askStartupLoad(team);
    }
    catch (const InputException&)
    {
        return 0;
    }

    Menu<Team> mainMenu("Main Menu - Select Player Role", team, "Exit");

    mainMenu.addItem("Goalies (Deque<Goalie>)", [](Team& t)
    {
        runRoleMenu(t.getGoalies(), t.getGoalieUndo(), t, "Goalies",
                    "deque_goalies.txt", "deque_goalies.bin");
    });

    mainMenu.addItem("Left Defenders (Deque<LeftDefender>)", [](Team& t)
    {
        runRoleMenu(t.getLeftDefenders(), t.getLeftDefenderUndo(), t, "LeftDefenders",
                    "deque_left_defenders.txt", "deque_left_defenders.bin");
    });

    mainMenu.addItem("Right Defenders (Deque<RightDefender>)", [](Team& t)
    {
        runRoleMenu(t.getRightDefenders(), t.getRightDefenderUndo(), t, "RightDefenders",
                    "deque_right_defenders.txt", "deque_right_defenders.bin");
    });

    mainMenu.addItem("Center Forwards (Deque<CenterForward>)", [](Team& t)
    {
        runRoleMenu(t.getCenterForwards(), t.getCenterForwardUndo(), t, "CenterForwards",
                    "deque_center_forwards.txt", "deque_center_forwards.bin");
    });

    mainMenu.addItem("Left Forwards (Deque<LeftForward>)", [](Team& t)
    {
        runRoleMenu(t.getLeftForwards(), t.getLeftForwardUndo(), t, "LeftForwards",
                    "deque_left_forwards.txt", "deque_left_forwards.bin");
    });

    mainMenu.addItem("Right Forwards (Deque<RightForward>)", [](Team& t)
    {
        runRoleMenu(t.getRightForwards(), t.getRightForwardUndo(), t, "RightForwards",
                    "deque_right_forwards.txt", "deque_right_forwards.bin");
    });

    mainMenu.addItem("Files (text and binary modes)", [](Team& t)
    {
        runFilesSubmenu(t);
    });

    mainMenu.addItem("Show action history log (STL deque)", [](Team& t)
    {
        t.printHistory(std::cout);
    });

    mainMenu.run();
    askExitSave(team);
    return 0;
}
