#pragma once
#include "Card.h"

class NormalCard :	public Card
{

public:

	NormalCard(const CellPosition & pos);

	///TODO: decide the virtual function to override here (if any)
	
	virtual	color GetCellColor(); // Returns the cell background color of the card type
	virtual void Save(ofstream& OutFile) ;
	virtual void Load(ifstream& Infile);
	virtual Card* Clone() const;
	virtual ~NormalCard();
};

