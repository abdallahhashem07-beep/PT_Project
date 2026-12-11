#include "SelectCardAction.h"
#include"ApplicationManager.h"
#include"Grid.h"
#include"Input.h"
SelectCardAction::SelectCardAction(ApplicationManager* pApp):Action(pApp)
{
	
}

void SelectCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	CardPosition = CellPosition();//it is set to (-1,-1) initially
	string msg = "Click on the card cell you want to select or press q to cancel ";

	while (true)
	{
		pOutput->PrintMessage(msg);
		CellPosition clickedPos;
		if (pInput->IsQPressed())//to check if the user pressed q to cancel
		{
			pOutput->ClearStatusBar();
			return;
		}
		if (clickedPos.IsValidCell() && pGrid->GetCardAtCell(clickedPos) != NULL)
		{
			CardPosition = clickedPos; 
			return;
		}
		msg = "There is no card in this cell! Click on a card cell or press q to cancel: ";
	}
}

void SelectCardAction::Execute()
{
	ReadActionParameters();
	if (!CardPosition.IsValidCell())
		return;
	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->GetCardAtCell(CardPosition);


}

SelectCardAction::~SelectCardAction()
{
}
