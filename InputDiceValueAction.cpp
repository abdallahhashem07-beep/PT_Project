#include "InputDiceValueAction.h"

#include "Grid.h"
#include "Player.h"

InputDiceValueAction::InputDiceValueAction(ApplicationManager* pApp) : Action(pApp)
{
	diceNumber = 0;
}

void InputDiceValueAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Please enter a dice value (1-6):");
	diceNumber = pIn->GetInteger(pOut);
	pOut->ClearStatusBar();
}

void InputDiceValueAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	
	if (pGrid->GetEndGame())
	{
		pGrid->PrintErrorMessage("The game ended. Click to continue");
		return;
	}
	
	ReadActionParameters();

	// Validation
	if (diceNumber < 1 || diceNumber > 6)
	{
		pGrid->PrintErrorMessage("Invalid dice value.");
		return;
	}

	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Player " + to_string(pGrid->GetCurrPlayerNumber()) + " Entered: " + to_string(diceNumber));

	// 3- Get current player
	Player* pPlayer = pGrid->GetCurrentPlayer();

	// 4- Move the current player
	pPlayer->Move(pGrid, diceNumber);

	// 5- Advance the current player number
	pGrid->AdvanceCurrentPlayer();
}

InputDiceValueAction::~InputDiceValueAction()
{
}