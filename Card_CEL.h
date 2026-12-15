#pragma once
#include "NormalCard.h"
#include "Card.h"
class Card_CEL :
    public NormalCard
{
    CellPosition destination;
public:
    Card_CEL(const CellPosition& pos);
    void setdestination(CellPosition dest);
    virtual void ReadCardInputs(Grid* pGrid);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Save(ofstream& OutFile);
    virtual void Load(ifstream& Infile);
    virtual Card* Clone() const;
    virtual ~Card_CEL();
};

