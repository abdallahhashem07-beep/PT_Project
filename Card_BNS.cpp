#include "Card_BNS.h"

Card_BNS::Card_BNS(const CellPosition& pos):NormalCard(pos)
{
	cardCode = "BNS";
	Action = true;
	Amount = 0;
}

void Card_BNS::SetAction(bool act)
{
	Action = act;
}

void Card_BNS::SetAmount(int amount)
{
	int maxamount = Action ? 3 : 100;
	if (amount >= 0 && amount <= maxamount)
		Amount = amount;
}

void Card_BNS::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
}

void Card_BNS::Save(ofstream& OutFile)
{
}

void Card_BNS::load(ifstream& Infile)
{
}

Card_BNS::~Card_BNS()
{
}

