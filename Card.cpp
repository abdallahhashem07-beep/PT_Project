#include "Card.h"


Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	uniqueID[pos.GetCellNum()] = pos.GetCellNum();
}

CellPosition Card::GetPosition() const
{
	return position;
}

void Card::SetCardCode(string ccode)
{
	///TOODO: Make any needed validations (if any)

	cardCode = ccode; 
}

string Card::GetCardCode()
{
	return cardCode;
}


void Card::Draw(Output* pOutput, bool highlighted) const
{
	pOutput->DrawCell(position, cardCode, highlighted);
}


void Card::ReadCardInputs(Grid * pGrid)
{
	// we should not make it pure virtual because some Cards doesn't have parameters
	// and if we make it pure virtual, that will make those Cards abstract classes
}


void Card::Save(ofstream& OutFile)
{

}

void Card::load(ifstream& Infile)
{

}

Card::~Card()
{
}
