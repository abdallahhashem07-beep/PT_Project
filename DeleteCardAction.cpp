#include "DeleteCardAction.h"
#include "Grid.h"
#include "Card.h"

DeleteCardAction::DeleteCardAction(ApplicationManager* pApp) : Action(pApp)
{
}

void DeleteCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Delete Card: Click on the cell of the card you want to delete");
	cardPos = pIn->GetCellClicked();
	pOut->ClearStatusBar();
}

void DeleteCardAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	if (!cardPos.IsValidCell())
	{
		pGrid->PrintErrorMessage("Invalid cell! Click to continue.");
		return;
	}

	pGrid->RemoveCardFromCell(cardPos);
}
DeleteCardAction::~DeleteCardAction()
{
}