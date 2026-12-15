#include "Card_KNG.h"
#include"Card.h"
#include"ChessCard.h"
Card_KNG::Card_KNG(const CellPosition& pos) : ChessCard(pos)
{
	cardCode = "KNG";
}

void Card_KNG::GetRange(CellPosition range[], int& count)
{
	count = 0;
	int r = position.VCell();
	int c = position.HCell();

	// check 8 cells around king
	for (int dr = -1; dr <= 1; dr++)
	{
		for (int dc = -1; dc <= 1; dc++)
		{
			if (dr == 0 && dc == 0)
				continue;

			CellPosition pos(r + dr, c + dc);
			if (pos.IsValidCell())
			{
				range[count] = pos;
				count++;
			}
		}
	}
}

bool Card_KNG::IsValidToAdd(Grid* pGrid)
{
	// max 2 kings allowed on the grid
	if (pGrid->GetCardCount("KNG") >= 2)
		return false;

	return true;
}

void Card_KNG::Apply(Grid* pGrid, Player* pPlayer)
{
	CellPosition range[40];
	int count = 0;
	GetRange(range, count);

	HighlightRange(pGrid, range, count, true);
	pGrid->GetOutput()->PrintMessage("King card activated! Highlighted cells are in range.");
	pGrid->PrintErrorMessage("Card KNG: Players in highlighted cells will be killed. Click to continue.");

	Player* players[MaxPlayerCount];
	int numPlayers = GetPlayersInRange(pGrid, range, count, players);

	if (numPlayers == 0)
	{
		pGrid->GetOutput()->PrintMessage("Card KNG: No players in range.");
	}
	else
	{
		for (int i = 0; i < numPlayers; i++)
		{
			players[i]->Kill(pGrid);
		}
		pGrid->GetOutput()->PrintMessage("Card KNG: Killed players in range.");
	}

	HighlightRange(pGrid, range, count, false);
	pGrid->UpdateInterface();
}

Card* Card_KNG::Clone() const
{
	return new Card_KNG(*this);
}

void Card_KNG::Save(ofstream& OutFile) const
{
	Card::Save(OutFile);
	OutFile << endl;
}

void Card_KNG::Load(ifstream& InFile)
{

}



Card_KNG::~Card_KNG()
{
}
