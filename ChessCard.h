#pragma once
#include "Card.h"
#include <fstream>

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
	virtual Card* Clone() const;
	virtual void Save(ofstream& OutFile) const;													   // It is a virtual function (implementation depends on Card Type)
	virtual void Load(ifstream& InFile);
	virtual ~ChessCard(); // destructor
};