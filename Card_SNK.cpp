#include "Card_SNK.h"

Card_SNK::Card_SNK(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "SNK";
}

void Card_SNK::SetRows(int rows)
{
	if (rows <= 0)
	{
		return;
	}
	if (position.IsValidCell())
	{
		int maxRows = NumVerticalCells - 1 - position.VCell();
		if (rows > maxRows)
		rows = maxRows;
	}
	this->rows = rows;
}

void Card_SNK::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("New Card_SNK: Enter its number of rows ...");
	int r = pInput->GetInteger(pOutput);
	
	
	
	while (rows <= 0)
	{
		pOutput->PrintMessage("number of rows must be greater than 0 ");
		 r = pInput->GetInteger(pOutput);
		
	}
	
	SetRows(r);
	pOutput->ClearStatusBar();
}

void Card_SNK::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">" + ". Click to continue ...");
	int targetv = position.VCell() + rows;
	if (targetv > NumVerticalCells - 1)
		targetv = NumVerticalCells - 1;
	CellPosition cPos = position;
	cPos.SetVCell(targetv);
	pGrid->UpdatePlayerCell(pPlayer, cPos);
}

void Card_SNK::Save(ofstream& OutFile)
{
	NormalCard::Save(OutFile);
	OutFile << " " << rows << endl;
}

void Card_SNK::Load(ifstream& Infile)
{
	NormalCard::Load(Infile);
	int r;
	Infile >> r;
	SetRows(r);
}

Card* Card_SNK::Clone() const
{
	return new Card_SNK(*this);
}

Card_SNK::~Card_SNK()
{
}
