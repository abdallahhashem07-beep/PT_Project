#include "PasteCardAction.h"
#include"Grid.h"

PasteCardAction::PasteCardAction(ApplicationManager* pApp):Action(pApp)
{

}

void PasteCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	destination = CellPosition();//it is initially set to (-1,-1) by the default constructor
	
	if (pGrid->GetClipboard() == NULL)// checking if there is a copied card or no
	{
		pGrid->PrintErrorMessage("Error: The clipboard is empty, copy a card first! Click to continue ...");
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
}

PasteCardAction::~PasteCardAction()
{
}
