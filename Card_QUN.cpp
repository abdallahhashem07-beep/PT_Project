#include "Card_QUN.h"

Card_QUN::Card_QUN(const CellPosition& pos) : ChessCard(pos)
{
	// set card code for Queen card
	cardCode = "QUN";
}

void Card_QUN::GetRange(CellPosition range[], int& count)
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

	// add cells in all 4 diagonal directions
	int dr[4] = { -1, -1, 1, 1 };
	int dc[4] = { -1, 1, -1, 1 };

	for (int d = 0; d < 4; d++)
	{
		int step = 1;
		while (true)
		{
			CellPosition pos(r + dr[d] * step, c + dc[d] * step);
			// stop when stepping outside the grid
			if (!pos.IsValidCell())
				break;

			range[count] = pos;
			count++;
			step++;
		}
	}
}

void Card_QUN::Apply(Grid* pGrid, Player* pPlayer)
{
	CellPosition range[40];
	int count = 0;
	GetRange(range, count);

	// highlight row, column, and diagonals to show Queen attack range
	HighlightRange(pGrid, range, count, true);
	pGrid->GetOutput()->PrintMessage("Card QUN activated: row, column, and diagonals highlighted.");
	pGrid->PrintErrorMessage("Card QUN: Players in highlighted cells lose 25 health. Click to continue.");

	// collect players standing inside the Queen range
	Player* players[MaxPlayerCount];
	int numPlayers = GetPlayersInRange(pGrid, range, count, players);

	if (numPlayers == 0)
	{
		pGrid->GetOutput()->PrintMessage("Card QUN: No players found in range.");
	}
	else
	{
		// decrease health by 25 for each player in range; kill if health reaches 0 or less
		for (int i = 0; i < numPlayers; i++)
		{
			int newHealth = players[i]->GetHealth() - 25;
			if (newHealth <= 0)
			{
				players[i]->Kill(pGrid);
				pGrid->GetOutput()->PrintMessage("Card QUN: Player health reached 0, player eliminated.");
			}
			else
			{
				players[i]->SetHealth(newHealth);
			}
		}
		pGrid->GetOutput()->PrintMessage("Card QUN: Reduced health by 25 for " + to_string(numPlayers) + " player(s).");
	}

	// unhighlight cells and update grid UI
	HighlightRange(pGrid, range, count, false);
	pGrid->UpdateInterface();
}

void Card_QUN::Save(ofstream& OutFile) const
{
	Card::Save(OutFile);
	OutFile << endl;
}

void Card_QUN::Load(ifstream& Infile)
{
}

Card* Card_QUN::Clone() const
{
	return new Card_QUN(*this);
}

Card_QUN::~Card_QUN()
{
}