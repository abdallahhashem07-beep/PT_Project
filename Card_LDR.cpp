#include "Card_LDR.h"

Card_LDR::Card_LDR(const CellPosition & pos) : NormalCard(pos) // set the cell position of the card
{
	cardCode = "LDR"; // set the inherited cardCode data member
}



Card* Card_LDR::Clone() const
{
	return new Card_LDR(*this);
}
//
//void Card_LDR::Save(ofstream& OutFile) const
//{
//	Card::Save(OutFile); 
//	OutFile << "\t" << rows << endl;
//}
//
//void Card_LDR::Load(ifstream& InFile)
//{
//	int r;
//	InFile >> r;
//	SetRows(r);
//}

Card_LDR::~Card_LDR(void)
{
}

void Card_LDR::SetRows(int rows)
{
	///TOODO: Make any needed validations (if any)
	if (rows <= 0 )
	{
		this->rows = 0;
		return;
	}
	if (position.IsValidCell() && rows > position.VCell())
		rows = position.VCell();
	this->rows = rows;
	
}

void Card_LDR::ReadCardInputs(Grid * pGrid)
{

	// == Here are some guideline steps (numbered below) (numbered below) to implement this function ==
	
	// 1- Get a Pointer to the Input / Output Interfaces from the Grid
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	// 2- Read an Integer from the user using the Input class and set the "rows" data member with it
	//    Don't forget to first print to a descriptive message
	
	pOutput->PrintMessage("New Card_LDR: Enter its number of rows ...");
	int r = pInput->GetInteger(pOutput);
	//while (rows <= 0)
	//{
	//	pOutput->PrintMessage("number of rows must be greater than 0 ");
	//	r = pInput->GetInteger(pOutput);

	//}
	SetRows(r); // Use the setter to perform the validations

	// [ Note ]:
	// In Card_LDR, the only card input of Card_LDR is the number of "rows" for the player to move up
	// Card inputs are the inputs you need to take from the user in the time of adding the Card in the grid in "design mode"
	// to be able to perform its Apply() action later

	// 3- Clear the status bar
	
	pOutput->ClearStatusBar();

}

void Card_LDR::Apply(Grid* pGrid, Player* pPlayer)
{

	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- As written below the "Roll Dice" action in the document ==> Check the Project Document
	//    If he reaches a card, show “You have reached a card: <card type, card inputs>. Click to continue.”, wait for a click, then apply the card action.
	
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">" + ". Click to continue ...");
	 
	int targetv = position.VCell() - rows;

	if (targetv < 0)
	{
		targetv = 0;
	}
	CellPosition cPos = position;
	cPos.SetVCell(targetv);
	pGrid->UpdatePlayerCell(pPlayer, cPos);

	// 2- Move the player up the number of "rows"
	
	///TODO: Complete the function as described in part 2




}

void Card_LDR::Save(ofstream& OutFile) const
{
	NormalCard::Save(OutFile);
	OutFile << " " << rows << endl;
}

void Card_LDR::Load(ifstream& Infile)
{
	NormalCard::Load(Infile); 
	int r;
	Infile >> r;              
	SetRows(r);
}
