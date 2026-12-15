#include "Card_ROK.h"

Card_ROK::Card_ROK(const CellPosition& pos) : ChessCard(pos)
{
	// set card code for Rook card
	cardCode = "ROK";
}

void Card_ROK::GetRange(CellPosition range[], int& count)
{
	count = 0;
	int r = position.VCell();
	int c = position.HCell();

	// add all cells in the same horizontal row
	for (int j = 0; j < NumHorizontalCells; j++)
	{
		if (j != c)
		{
			range[count] = CellPosition(r, j);
			count++;
		}
	}

	// add all cells in the same vertical column
	for (int i = 0; i < NumVerticalCells; i++)
	{
		if (i != r)
		{
			range[count] = CellPosition(i, c);
			count++;
		}
	}
}

void Card_ROK::Apply(Grid* pGrid, Player* pPlayer)
{
	CellPosition range[40];
	int count = 0;
	GetRange(range, count);

	// highlight row and column to show Rook range
	HighlightRange(pGrid, range, count, true);
	pGrid->GetOutput()->PrintMessage("Card ROK activated: row and column highlighted.");

	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	// check if any player is currently standing in range
	Player* allPlayers[MaxPlayerCount];
	int total = GetPlayersInRange(pGrid, range, count, allPlayers);

	if (total == 0)
	{
		pOut->PrintMessage("Card ROK: No players in range.");
		pGrid->PrintErrorMessage("Card ROK: No players in range. Click to continue.");
		HighlightRange(pGrid, range, count, false);
		pGrid->UpdateInterface();
		return;
	}

	pOut->PrintMessage("Card ROK: Click a highlighted cell with a player to move to cell 1.");

	Player* cellPlayers[MaxPlayerCount];
	int c = 0;

	// keep waiting until user clicks a valid highlighted cell containing a player
	while (true)
	{
		CellPosition clicked = pIn->GetCellClicked();
		if (IsInRange(clicked, range, count))
		{
			c = pGrid->GetPlayersInCell(clicked, cellPlayers);
			if (c > 0)
				break;
		}
		pOut->PrintMessage("Card ROK: Invalid cell! Click a highlighted cell with a player.");
	}

	// move selected player to cell 1 without killing them
	pGrid->UpdatePlayerCell(cellPlayers[0], CellPosition(1));
	pOut->PrintMessage("Card ROK: Moved player to cell 1.");

	// remove highlight and refresh grid display
	HighlightRange(pGrid, range, count, false);
	pGrid->UpdateInterface();
}

void Card_ROK::Save(ofstream& OutFile) const
{
	Card::Save(OutFile);
	OutFile << endl;
}

void Card_ROK::Load(ifstream& Infile)
{
}

Card* Card_ROK::Clone() const
{
	return new Card_ROK(*this);
}

Card_ROK::~Card_ROK()
{
}