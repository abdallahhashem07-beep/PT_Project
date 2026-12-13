#include "ShuffleCardAction.h"
#include"Grid.h"
#include"Card.h"
#include<random>
ShuffleCardAction::ShuffleCardAction(ApplicationManager* pApp):Action(pApp)
{
}

void ShuffleCardAction::ReadActionParameters()
{
	
}

void ShuffleCardAction::Execute()
{
	
		ReadActionParameters();

		Grid* pGrid = pManager->GetGrid();
		Card* pCard = pGrid->GetSelectedCard();

		// no card selected ==> error
		if (pCard == NULL)
		{
			pGrid->PrintErrorMessage("Error: No card is selected! Click to continue ...");
			return;
		}

		CellPosition oldPosition = pCard->GetPosition();
		srand((int)time(NULL));

		// try random cells (2 to 98) until an empty cell that is valid for this card is found
		for (int i = 0; i < 1000; i++)
		{
			CellPosition newPosition(rand() % 97 + 2);   // a random number from 2 to 98

			if (pGrid->GetCardAtCell(newPosition) == NULL )
			{
				pGrid->SetSelectedCard(NULL);            // un-highlight the old cell
				pGrid->RemoveCardFromCell(oldPosition);
				pCard->SetPosition(newPosition);
				pGrid->AddCardToCell(pCard);
				pGrid->SetSelectedCard(pCard);           // highlight the new cell

				pGrid->GetOutput()->PrintMessage("Card is shuffled to cell " + to_string(newPosition.GetCellNum()));
				return;
			}
		}

		pGrid->PrintErrorMessage("Error: No valid cell was found to shuffle the card to! Click to continue ...");
}

ShuffleCardAction::~ShuffleCardAction()
{
}
