#include "Card.h"
#include<fstream>
int Card::nextCardID = 1;
Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	cardID = nextCardID++; // Gives the card a new unique ID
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

void Card::Save(ofstream& OutFile) const
{
	OutFile << cardID << "\t" << cardCode << "\t" << position.GetCellNum();

}

void Card::Load(ifstream& InFile)
{

}


void Card::SetPosition(const CellPosition& pos)
{
	position = pos;
}

Card::~Card()
{
}
