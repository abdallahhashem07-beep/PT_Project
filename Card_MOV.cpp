#include "Card_MOV.h"

Card_MOV::Card_MOV(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "MOV";
	Direction = true; //defualt value
}

void Card_MOV::setDirection(bool direc)
{
	Direction = direc;
}



void Card_MOV::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_MOV: Enter direction ( 1 = forward, -1 = backward )...");
	int d = pInput->GetInteger(pOutput);
	while (d != 1 && d != -1)
	{
		pOutput->PrintMessage("Invalid. Enter 1 for forward or -1 for backward ...");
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

void Card_MOV::Apply(Grid* pGrid, Player* pPlayer)
{
	string direcionText = Direction ? "Forward" : "Backward";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode +	", Direction=" + direcionText + ">" + ". Click to continue ...");
	int dice = pPlayer->GetjustRolledDiceNum();//I added this getter in player class
	
	
	if (Direction)
	{
		pPlayer->Move(pGrid, dice);
	}
	else
	{
		int target = position.GetCellNum() - dice;
		if (target < 1) target = 1;

		pGrid->UpdatePlayerCell(pPlayer, CellPosition(target));
		pGrid->CheckPlayerCollision(pPlayer);   //i am not sure about this line 
		
		

		
		
	}
}

void Card_MOV::Save(ofstream& OutFile)
{
	NormalCard::Save(OutFile);
	OutFile << " " << Direction << endl;
}

void Card_MOV::Load(ifstream& Infile)
{
	NormalCard::Load(Infile);
	bool direc;
	Infile >> direc;
	setDirection(direc);
}

Card* Card_MOV::Clone() const
{
	return new Card_MOV(*this);
}

Card_MOV::~Card_MOV()
{
}
