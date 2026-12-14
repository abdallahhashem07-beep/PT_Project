#include "PasteCardAction.h"
#include"Grid.h"
#include"Card.h"

PasteCardAction::PasteCardAction(ApplicationManager* pApp):Action(pApp)
{

}

void PasteCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	destination = CellPosition();//it is initially set to (-1,-1) by the default constructor of class cellposition
	
	if (pGrid->GetClipboard() == NULL)// checking if there is a copied card or no
	{
		pGrid->PrintErrorMessage("Error: The clipboard is empty, copy a card first! Click to continue ...");
		// this is what appears if someone tries to paste when there is nothig already copied
		return;
	}
	pOutput->PrintMessage("Click on the destination cell: ");
	destination = pInput->GetCellClicked();
	if (!destination.IsValidCell())//ckecking destination before pasting
	{
		pGrid->PrintErrorMessage("Error: Invalid cell! Click to continue ...");
		destination = CellPosition();
		return;
	}
}

void PasteCardAction::Execute()
{
	ReadActionParameters();
	if (!destination.IsValidCell())
		return;
	Grid* pGrid = pManager->GetGrid();
	Card* pNewCard = pGrid->GetClipboard()->Clone();
	pNewCard->SetPosition(destination);
	bool added = pGrid->AddCardToCell(pNewCard);
	//If the Card cannot be added in the Cell, print the error message and deallocate the new card
		if (!added)
		{
			pGrid->PrintErrorMessage("Error: The card cannot be pasted in this cell! Click to continue ...");
			delete pNewCard;
			return;
		}

	pGrid->GetOutput()->PrintMessage("Card is pasted in cell " + to_string(destination.GetCellNum()));
}

PasteCardAction::~PasteCardAction()
{
}
