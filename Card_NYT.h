#pragma once
#include "ChessCard.h"

// Knight chess card: highlights L-shape cells and allows 2 clicks to grant +1 life or +25% health
class Card_NYT : public ChessCard
{
public:
	Card_NYT(const CellPosition& pos); // constructor: sets card position and code "NYT"

	virtual void GetRange(CellPosition range[], int& count); // fills range with valid L-shape moves
	virtual void Apply(Grid* pGrid, Player* pPlayer); // runs 2 clicks in L-shape range and applies chosen bonus

	virtual ~Card_NYT();
};
