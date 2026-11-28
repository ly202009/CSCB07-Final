#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include <vector>

class OwnableProperty;
class GameController;

class Player{
        std::string name;
        char token;
        int money;
        int position;
        bool inTimsLine = false;
        int turnsInTimsLine = 0;
        int rimCups = 0;
        bool bankrupt = false;
        // the Board owns  every property but these just point to the ones the curent player owns
        std::vector<OwnableProperty*> ownedProperties;
    public: 
        //ctor
        Player(const std::string &name, char token, int money = 1500, int position = 0, bool bankrupt = false);

        // ----- MONEY SECTION -----
        bool canAfford(int amount) const ;

        //pays another player but returns false (pay nothing) if the amount is
        // negative or the player cant afford it GameController can start the debt loop
        bool pay(int amount, Player &playerPaidTo);

        //Same as pay() but the money goes to bank instead
        bool payBank(int amount);
        void receive(int amount);

        //Savings + printed price of every property + cost of every improvement
        int calculateTotalWorth() const;

        // --- PROPERTIES SECTION  ---
        void addProperty(OwnableProperty &property);
        void removeProperty(OwnableProperty &property);

        // --- BANKRUPTCY SECTION ---
        // if ur bankrupt to another player, they get ur money, properties, and rim cups
        void transferAssetsTo(Player &playerTransferredTo, GameController &game);

        // if ur bankrupt to the bank ur properties are reset (no owner, unmortgaged)
        // and handed back so GameController can auction them
        std::vector<OwnableProperty*> surrenderToBank();

        // -- OUTPUT (FOR THE "assets" and "all commands") ---
        void displayAssets(std::ostream &out) const;

        // -- GETTERS --
        const std::string &getName() const;
        char getToken() const;
        int getMoney() const;
        int getPosition() const;
        bool isInTimsLine() const;
        int getTurnsInTimsLine() const;
        int getRimCups() const;
        bool isBankrupt() const;
        const std::vector<OwnableProperty*> &getOwnedProperties() const;


        // -- SETTERS --
        void setMoney(int amount);
        void setPosition(int pos);
        void setInTimsLine(bool inLine); 
        void setTurnsInTimsLine(int turns);
        void setRimCups(int cups);

};

#endif