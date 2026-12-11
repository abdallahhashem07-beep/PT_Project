#include "SwitchToDesignModeAction.h"

#include "Grid.h"
#include "Output.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) : Action(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

// ============ Virtual Functions ============

void SwitchToDesignModeAction::ReadActionParameters()
{
	// No parameters to read from the user
}

void SwitchToDesignModeAction::Execute()
{

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pGrid->ResetPlayers();
	pGrid->SetEndGame(false);

	pOut->CreateDesignModeToolBar();

	pOut->ClearStatusBar();
	pOut->PrintMessage("Switched to Design Mode.");
	pGrid->UpdateInterface();
}

SwitchToDesignModeAction::~SwitchToDesignModeAction()
{
}