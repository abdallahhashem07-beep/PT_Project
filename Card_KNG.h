#pragma once
#include "ChessCard.h"
#include "Card.h"
#include <fstream>

// King chess card: kills players in the 8 surrounding cells (max 2 in grid)
class Card_KNG : public ChessCard
{
public:
	Card_KNG(const CellPosition& pos); // set card code to KNG

	virtual void GetRange(CellPosition range[], int& count); // surrounding 8 cells
	virtual bool IsValidToAdd(Grid* pGrid); // check max 2 kings limit
	virtual void Apply(Grid* pGrid, Player* pPlayer); // kill players in range
	virtual Card* Clone() const;
	virtual void Save(ofstream& OutFile) const;													   // It is a virtual function (implementation depends on Card Type)
	virtual void Load(ifstream& InFile);
	virtual ~Card_KNG();
};