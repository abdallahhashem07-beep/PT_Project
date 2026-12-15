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
	pOutput->PrintMessage("New Card_BNS: Enter action ( 1 = Lives, -1 = Health ) ...");
	int a = pInput->GetInteger(pOutput);
	while (a != 1 && a != -1)
	{
		pOutput->PrintMessage("Invalid. Enter 1 for Lives or -1 for Health ...");
		a = pInput->GetInteger(pOutput);
	}
	if (a == 1)
	{
	 SetAction(true);
    }
	else
	{
		SetAction(false);
	}


	int maxAmount = Action ? 3 : 100;
	pOutput->PrintMessage("Enter the amount ( 0 to " + to_string(maxAmount) + " ) ...");
	int amount = pInput->GetInteger(pOutput);
	while (amount < 0 || amount > maxAmount)
	{
		pOutput->PrintMessage("Invalid amount Enter an amount from 0 to " + to_string(maxAmount) + " ...");
		amount = pInput->GetInteger(pOutput);
	}
	SetAmount(amount);

	pOutput->ClearStatusBar();

}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
	string actionText = Action ? "Lives" : "Health";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode +", Action=" + actionText + ", Amount=" + to_string(Amount) + ">. Click to continue ...");
	if (Action)
		pPlayer->SetLives(pPlayer->GetLives() + Amount);
	else
		pPlayer->SetHealth(pPlayer->GetHealth() + Amount); // I added class sethealth and gethealth in player class


}

void Card_BNS::Save(ofstream& OutFile)
{
	NormalCard::Save(OutFile);
	OutFile << " " << Action << " " << Amount << endl;
}

void Card_BNS::Load(ifstream& Infile)
{
	NormalCard::Load(Infile);
	bool act;
	int amount;
	Infile >> act >> amount;
	SetAction(act);
	SetAmount(amount);
}

Card* Card_BNS::Clone() const
{
	return new Card_BNS(*this);
}

Card_BNS::~Card_BNS()
{
}

