#include "Card_DIC.h"

Card_DIC::Card_DIC(const CellPosition& pos) :NormalCard(pos)
{
	cardCode = "DIC";
	Action = true;
}

void Card_DIC::setAction(bool Act)
{
	Action = Act;
}

void Card_DIC::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_DIC: Enter Action ( 1 = Extra roll, -1 = Skip next roll. )...");
	int A = pInput->GetInteger(pOutput);
	while (A != 1 && A != -1)
	{
		pOutput->PrintMessage("Invalid. Enter 1 for Extra roll or -1 for Skip next roll ...");
		A = pInput->GetInteger(pOutput);
	}
	if (A == 1)
	{
		setAction(true);
	}
	else
		setAction(false);

	pOutput->ClearStatusBar();
}

void Card_DIC::Apply(Grid* pGrid, Player* pPlayer)
{
	string ActionText = Action ? "Extra roll" : "Skip next roll";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Action=" + ActionText + ">" + ". Click to continue ...");

	if (Action)
	{
		int dice = 1 + rand() % 6; // not sure about this line
		pGrid->PrintErrorMessage("Extra roll! You rolled " + to_string(dice) + ". Click to continue ...");
		pPlayer->Move(pGrid, dice);

	}
	else
	{
		pPlayer->SetSkipNextRoll(true); // need to make this func in player class
	}

}

void Card_DIC::Save(ofstream& OutFile)
{
	NormalCard::Save(OutFile);
	OutFile << " " << Action << endl;
}

void Card_DIC::Load(ifstream& Infile)
{
	NormalCard::Load(Infile);
	bool Act;
	Infile >> Act;
	setAction(Act);
}

Card* Card_DIC::Clone() const
{
	return new Card_DIC(*this);
}

Card_DIC::~Card_DIC()
{
}
