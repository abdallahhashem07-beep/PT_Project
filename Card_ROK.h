#pragma once
#include "ChessCard.h"
#include <fstream>
#include "Card.h"

// Rook chess card: highlights same row and column, lets user pick a player in range to move to cell 1
class Card_ROK : public ChessCard
{
public:
	Card_ROK(const CellPosition& pos); // constructor: sets card position and code "ROK"

	virtual void GetRange(CellPosition range[], int& count); // fills range with cells in same row and column
	virtual void Apply(Grid* pGrid, Player* pPlayer); // highlights range and moves chosen player to cell 1
	virtual void Save(ofstream& OutFile) const;
	virtual void Load(ifstream& Infile);
	virtual Card* Clone() const;
	virtual ~Card_ROK();
};