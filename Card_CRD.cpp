#include "Card_CRD.h"

Card_CRD::Card_CRD(const CellPosition& pos) :NormalCard(pos)
{
	cardCode = "CRD";
	Direction = true;
}

void Card_CRD::setDirection(bool direc)
{
	Direction = direc;
}

void Card_CRD::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_CRD: Enter direction ( 1 = Next Card, -1 = Previous Card )...");
	int d = pInput->GetInteger(pOutput);
	while (d != 1 && d != -1)
	{
		pOutput->PrintMessage("Invalid. Enter 1 for Next Card or -1 for Previous Card ...");
		d = pInput->GetInteger(pOutput);
	}
	if (d == 1)
	{
		setDirection(true);
	}
	else
		setDirection(false);

	pOutput->ClearStatusBar();



}

void Card_CRD::Apply(Grid* pGrid, Player* pPlayer)
{
	string direcionText = Direction ? "Next Card" : "Previous Card";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + direcionText + ">" + ". Click to continue ...");
	
	Card* pTarget = Direction ? pGrid->GetNextCard(position) : pGrid->GetPreviousCard(position); // created these two funcions in grid class
	if (pTarget == NULL)
		return;
	pGrid->UpdatePlayerCell(pPlayer, pTarget->GetPosition());
	pGrid->CheckPlayerCollision(pPlayer);
	if (Direction)
		pTarget->Apply(pGrid, pPlayer);



}

void Card_CRD::Save(ofstream& OutFile)
{
	NormalCard::Save(OutFile);
	OutFile << " " << Direction << endl;
}

void Card_CRD::Load(ifstream& Infile)
{
	NormalCard::Load(Infile);
	bool direc;
	Infile >> direc;
	setDirection(direc);
}

Card* Card_CRD::Clone() const
{
	return new Card_CRD(*this);
}

Card_CRD::~Card_CRD()
{
}
