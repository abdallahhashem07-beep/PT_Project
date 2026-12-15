#pragma once
#include "ChessCard.h"

// Queen chess card: lowers health of players in same row, column, and diagonals by 25
class Card_QUN : public ChessCard
{
public:
	Card_QUN(const CellPosition& pos); // constructor: sets card position and code "QUN"

	virtual void GetRange(CellPosition range[], int& count); // fills range with row, column, and diagonal cells
	virtual void Apply(Grid* pGrid, Player* pPlayer); // highlights range and reduces health of players in range by 25

	virtual ~Card_QUN();
};

