#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <memory>
#include <string>
#include <vector>

//fwd declarations
class Board;
class TextDisplay;
class Dice;
class RimCupManager;
class AuctionManager;
class GameSerializer;
class Player;
class CommandInterpreter;

class GameController {
    friend class GameSerializer;
    //game components
    std::unique_ptr<Board> board;
    std::unique_ptr<TextDisplay> display;
    std::unique_ptr<Dice> dice;
    std::unique_ptr<RimCupManager> rimCupManager;
    std::unique_ptr<AuctionManager> auctionManager;
    std::unique_ptr<GameSerializer> serializer;
    std::unique_ptr<CommandInterpreter> commandInterpreter;

    //players participating
    std::vector<std::unique_ptr<Player>> players;

    //Turn management
    int currentPlayerIndex;
    bool hasRolledThisTurn;
    bool testingMode;

    //Special game states
    bool inTuitionDecision;
    bool inDebtState;

    //Debt information
    Player* playerInDebt;
    Player* creditorPlayer;
    int amountOwed;

    //Private helper methods
    void resolveDebt(Player& debtor);
    bool attemptDebtTrade(Player& debtor);
    bool checkWinCondition();

    bool validateTradeTerms(
        Player& from,
        Player& to,
        const std::string& giveStr,
        const std::string& receiveStr
    );

public:
    //Constructor and destructor
    GameController();
    ~GameController();

    //Prevent copying because this class owns unique_ptr objects
    GameController(const GameController&) = delete;
    GameController& operator=(const GameController&) = delete;

    //Game initialization, command loop, and turn management
    void initNewGame();
    void runCommandLoop();
    void executeRoll(int d1, int d2, bool isTestingRoll);
    void nextTurn();

    std::string promptChoice(
    const std::string& prompt,
    const std::vector<std::string>& choices
    );

    //Property management
    bool improveProperty(const std::string& propertyName, bool isBuy);
    bool mortgageProperty(const std::string& propertyName, bool isMortgage);

    //Trading
    bool tryTrade(
        Player& from,
        Player& to,
        const std::string& giveStr,
        const std::string& receiveStr
    );

    //Debt and bankruptcy
    void enterDebtLoop(
        Player& playerInDebt,
        Player& playerOwedTo,
        int debt
    );

    void enterBankDebtLoop(
        Player& playerInDebt,
        int amountOwed
    );

    void declareBankruptcy();

    //Display and game state
    void printAssets(bool allPlayers);
    void printMessage(const std::string& msg);

    //Saving and loading
    void saveState(const std::string& filename);
    void loadState(const std::string& filename);

    //Player access
    Player& getActivePlayer();
    bool hasPlayer(const std::string& name);
    Player& getPlayerByName(const std::string& name);
    std::vector<Player*> getActivePlayersList();

    //Component access
    Board& getBoard();
    RimCupManager& getRimCupManager();
    AuctionManager& getAuctionManager();
    const Dice& getDice() const;

    //Testing mode
    void setTestingMode(bool enabled);
    bool isTestingMode();

    //Tuition decision state
    void setInTuitionDecision(bool inTuition);
};

#endif
