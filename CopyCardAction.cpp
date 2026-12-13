#include "CopyCardAction.h"
#include"SelectCardAction.h"
#include"Grid.h"
#include"Card.h"

CopyCardAction::CopyCardAction(ApplicationManager* pApp):Action(pApp)
{

}

void CopyCardAction::ReadActionParameters()
{

}

void CopyCardAction::Execute()
{
	//  Get a pointer to the Grid and its selected card
	Grid* pGrid = pManager->GetGrid();
	Card* pSelected = pGrid->GetSelectedCard();

	// If no card is selected, print the error message on statusbar and cancel
	if (pSelected == NULL)
	{
		pGrid->PrintErrorMessage("Error: No card is selected! Click to continue ...");
		return;
	}
	Card* pCopy = pSelected->Clone();

	//  Set the clipboard of the Grid with the copy
	
	pGrid->SetClipboard(pCopy);

	//  Print a message to the user on the statusbar
	pGrid->GetOutput()->PrintMessage("Card " + pSelected->GetCardCode() + " is copied to the clipboard");

}

CopyCardAction::~CopyCardAction()
{
}
