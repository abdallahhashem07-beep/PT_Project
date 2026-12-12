#include "SelectCardAction.h"
#include"ApplicationManager.h"
#include"Grid.h"
#include"Input.h"
#include"Card.h"
SelectCardAction::SelectCardAction(ApplicationManager* pApp):Action(pApp)
{
	
}

void SelectCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	CardPosition = CellPosition();   // invalid (-1,-1) until a card cell is clicked

	pOutput->PrintMessage("Click on the card cell you want to select or press q to cancel ");

	while (true)
	{
		if (pInput->IsQPressed())    // q: cancel
		{
			pOutput->ClearStatusBar();
			return;
		}

		CellPosition clickedPos;
		if (pInput->IsCellClicked(clickedPos))   // a click happened: clickedPos is now filled in
		{
			if (clickedPos.IsValidCell() && pGrid->GetCardAtCell(clickedPos) != NULL)
			{
				CardPosition = clickedPos;
				return;
			}
			pOutput->PrintMessage("There is no card in this cell! Click on a card cell or press q to cancel: ");
		}
	}
}

void SelectCardAction::Execute()
{
	ReadActionParameters();
	if (!CardPosition.IsValidCell())
		return;
	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->GetCardAtCell(CardPosition);
	pGrid->SetSelectedCard(pCard);

	// 4- Print a message to the user on the statusbar
	pGrid->GetOutput()->PrintMessage("Card " + pCard->GetCardCode() + " in cell " + to_string(CardPosition.GetCellNum()) + " is selected");


}

SelectCardAction::~SelectCardAction()
{
}
