#pragma once
#include "NormalCard.h"
class Card_BNS :
    public NormalCard
{
    bool Action; // true = lives, false = health
    int Amount; //lives: 0 to 3, health: 0 to 100.
public:
    Card_BNS(const CellPosition& pos);
    void SetAction(bool act);
    void SetAmount(int amount);
    virtual void ReadCardInputs(Grid* pGrid);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Save(ofstream& OutFile);
    virtual void load(ifstream& Infile);
    virtual ~Card_BNS();
};

