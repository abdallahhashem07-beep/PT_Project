#pragma once
#include "Card.h"

class ChessCard : public Card
{
protected:
	void HighlightRange(Grid* pGrid, CellPosition range[], int count, bool highlight); // highlight range cells
	bool IsInRange(CellPosition pos, CellPosition range[], int count); // check if cell in range
	int GetPlayersInRange(Grid* pGrid, CellPosition range[], int count, Player* players[]); // get players in range

public:
	ChessCard(const CellPosition& pos); // constructor

	virtual color GetCellColor(); // chess card cell color
	virtual void GetRange(CellPosition range[], int& count) = 0; // range of each piece

	virtual ~ChessCard(); // destructor
};