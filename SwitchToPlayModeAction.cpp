#include "SwitchToPlayModeAction.h"

#include "Grid.h"
#include "Output.h"

SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp) : Action(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

// ============ Virtual Functions ============

void SwitchToPlayModeAction::ReadActionParameters()
{
	// No parameters to read from the user
}

void SwitchToPlayModeAction::Execute()
{

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pOut->CreatePlayModeToolBar();

	pOut->ClearStatusBar();
	pOut->PrintMessage("Switched to Play Mode! Player 0's turn.");
	pGrid->UpdateInterface();
}

SwitchToPlayModeAction::~SwitchToPlayModeAction()
{
}