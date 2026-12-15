#include "Card.h"
int Card::uniqueID = 1;

Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	id = uniqueID;
	uniqueID++;
}

void Card::setid(int loadid)
{
	id = loadid;
	if (loadid >= uniqueID)
		uniqueID = loadid + 1;
	
}

CellPosition Card::GetPosition() const
{
	return position;
}

void Card::SetCardCode(string ccode)
{
	///TOODO: Make any needed validations (if any)
	if (ccode.length() == 3 )
	{

		cardCode = ccode;
	}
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
	OutFile << id << " " << cardCode << " " << position.GetCellNum() << endl;
}

void Card::Load(ifstream& Infile)
{
	int cellnum;
	Infile >> cellnum;
	position = CellPosition::GetCellPositionFromNum(cellnum);

}


void Card::SetPosition(const CellPosition& pos)
{
	position = pos;
}


Card::~Card()
{
}
