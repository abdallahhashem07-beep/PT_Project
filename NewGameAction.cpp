#include "NewGameAction.h"

#include "Grid.h"
#include "Player.h"
#include "Output.h"

NewGameAction::NewGameAction(ApplicationManager* pApp) : Action(pApp)
{
}

void NewGameAction::ReadActionParameters()
{
	// No parameters to read from the user for starting a new game
}

void NewGameAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	
	pGrid->ResetPlayers();

	pGrid->SetEndGame(false);

	pOut->PrintMessage("New Game Started! Player 0's turn.");
	pGrid->UpdateInterface();
}

NewGameAction::~NewGameAction()
{
}