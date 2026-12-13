#include "MoveCardAction.h"
#include"Action.h"
#include"Grid.h"
#include"ApplicationManager.h"
#include"Card.h"
MoveCardAction::MoveCardAction(ApplicationManager* pApp):Action(pApp)
{
}

void MoveCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	destination = CellPosition();
	if (pGrid->GetSelectedCard() == NULL)
	{
		pGrid->PrintErrorMessage("Error: No card is selected! Click to continue ...");
		return;
	}
	pOutput->PrintMessage("Click on the destination cell: ");
	destination = pInput->GetCellClicked();
	if (!destination.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: Invalid cell! Click to continue ...");
		destination = CellPosition();
		return;
	}

	
}

void MoveCardAction::Execute()
{
	ReadActionParameters();
	// If the operation was cancelled, nothing to do
	if (!destination.IsValidCell())
		return;

	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->GetSelectedCard();
	CellPosition oldPosition = pCard->GetPosition();
	// Un-select the card first (the Grid un-highlights its old cell)
	pGrid->SetSelectedCard(NULL);
	// Remove the card from its old cell without deallocating it because we are moving it to another place not deleting it
	pGrid->RemoveCardFromCell(oldPosition);
	//Set the new position of the card and add it to its new cell
	pCard->SetPosition(destination);
	bool added = pGrid->AddCardToCell(pCard);
	//Set the new position of the card and add it to its new cell
	pCard->SetPosition(destination);
	//If the card was not not added to the new cell we keep it at its original cell
	if (!added)
	{
		pCard->SetPosition(oldPosition);
		pGrid->AddCardToCell(pCard);
		pGrid->SetSelectedCard(pCard);
		pGrid->PrintErrorMessage("Error: The card cannot be moved to this cell! Click to continue ...");
		return;
	}
	pGrid->SetSelectedCard(pCard);
	//The moved card is still the selected card so it appears highlighted
	pGrid->GetOutput()->PrintMessage("Card is moved to cell " + to_string(destination.GetCellNum()));

}

MoveCardAction::~MoveCardAction()
{
}
