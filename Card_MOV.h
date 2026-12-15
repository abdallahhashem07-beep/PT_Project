#pragma once
#include "NormalCard.h"
class Card_MOV :
    public NormalCard
{
    bool Direction; //forward=true , backwward=false
public:
    Card_MOV(const CellPosition& pos);
    void setDirection(bool direc);
    virtual void ReadCardInputs(Grid* pGrid);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Save(ofstream& OutFile);
    virtual void Load(ifstream& Infile);
    virtual Card* Clone() const;
    virtual ~Card_MOV();
};

