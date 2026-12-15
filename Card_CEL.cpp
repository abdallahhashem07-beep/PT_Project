#include "Card_CEL.h"
#include "Card.h"
#include"NormalCard.h"
Card_CEL::Card_CEL(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "CEL";
}

void Card_CEL::setdestination(CellPosition dest)
{
	if (dest.IsValidCell() && dest.GetCellNum() != position.GetCellNum())
	{
		destination = dest;
	}
}

void Card_CEL::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("New Card_CEL: Click on Cell destination ...");
	CellPosition dest = pInput->GetCellClicked();
	while (!dest.IsValidCell() || dest.GetCellNum() == position.GetCellNum())
	{
		pOutput->PrintMessage("InValid Cell destination ");
		dest= pInput->GetCellClicked();
	}
	setdestination(dest);
	pOutput->ClearStatusBar();
}

void Card_CEL::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(destination.GetCellNum()) + ">" + ". Click to continue ...");
	pGrid->UpdatePlayerCell(pPlayer, destination);

}

void Card_CEL::Save(ofstream& OutFile)
{
	NormalCard::Save(OutFile);
	OutFile << " " << destination.GetCellNum() << endl;
}

void Card_CEL::Load(ifstream& Infile)
{
	NormalCard::Load(Infile);
	int cellNum;
	Infile >> cellNum;
	setdestination(CellPosition(cellNum));
}

Card* Card_CEL::Clone() const
{
	return new Card_CEL(*this);
}



Card_CEL::~Card_CEL()
{
}

