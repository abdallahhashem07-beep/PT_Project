#pragma once
#include "NormalCard.h"
#include "Card.h"
class Card_CRD :
    public NormalCard
{
    bool Direction; //next =true,previous=false
public:
    Card_CRD(const CellPosition& pos);
    void setDirection(bool direc);
    virtual void ReadCardInputs(Grid* pGrid);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Save(ofstream& OutFile);
    virtual void Load(ifstream& Infile);
    virtual Card* Clone() const;
    virtual ~Card_CRD();
};

