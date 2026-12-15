#pragma once
#include "NormalCard.h"
#include "Card.h"
class Card_DIC :
    public NormalCard
{
    bool Action; // true for extra roll, false for skip next roll.
public:
    Card_DIC(const CellPosition& pos);
    void setAction(bool Act);
    virtual void ReadCardInputs(Grid* pGrid);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Save(ofstream& OutFile);
    virtual void Load(ifstream& Infile);
    virtual Card* Clone() const;
    virtual ~Card_DIC();

};

