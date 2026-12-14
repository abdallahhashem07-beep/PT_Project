#include "OpenGridAction.h"
#include"Card_LDR.h"

OpenGridAction::OpenGridAction(ApplicationManager* pApp):Action(pApp)
{

}

void OpenGridAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Enter the file name of the grid you want to open");
	fileName = pInput->GetString(pOutput);

}

void OpenGridAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	ifstream fin(fileName);
	if (fin.is_open())
	{
		int n;
		fin >> n;
		// Delete the cards of the current grid before loading the new ones
		pGrid->DeleteAllCards();
		for (int i = 0; i < n; i++)
		{
			int cardID, cellNum;
			string cardCode;
			fin >> cardID >> cardCode >> cellNum;

			CellPosition cardPosition(cellNum);

			// If condition on the "cardCode" and create the appropriate card object type
			Card* pCard = NULL; 
			if (cardCode == "LDR")
				pCard = new Card_LDR(cardPosition);

			//check this :the remaining else-if-condition cases of other card types will be added here

			if (pCard != NULL)
			{
				pCard->Load(fin); 
				pGrid->AddCardToCell(pCard); // Add the card object to its Cell
			}
		}
		fin.close();

		pGrid->GetOutput()->PrintMessage("Grid is opened from file: " + fileName);
	}
	else
	{
		pGrid->PrintErrorMessage("Error: Could not open the file! Click to continue ...");
	}

}

OpenGridAction::~OpenGridAction()
{
}
