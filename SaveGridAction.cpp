#include "SaveGridAction.h"
#include"Grid.h"
#include"Input.h"
#include"Output.h"
#include<fstream>
SaveGridAction::SaveGridAction(ApplicationManager* pApp):Action(pApp)
{
}

void SaveGridAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Enter the file name to save the grid in: ");
	fileName = pInput->GetString(pOutput);// setting the fileName data member with the entered string
}
void SaveGridAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	ofstream fout(fileName);
	fout << pGrid->GetCardsCount() << endl;
	//Ask the grid to save all its cards in the file
	//  as each card writes its own line by calling its virtual Save function
	pGrid->SaveAll(fout); // we pass the ofstream by reference
	//Close the file after using it
	fout.close();

	pGrid->GetOutput()->PrintMessage("Grid is saved in file: " + fileName);
}

SaveGridAction::~SaveGridAction()
{
}
