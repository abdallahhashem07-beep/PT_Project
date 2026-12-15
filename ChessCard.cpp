#include "ChessCard.h"

ChessCard::ChessCard(const CellPosition& pos) : Card(pos)
{
}

color ChessCard::GetCellColor()
{
	return UI.CellColor_HasChessCard;
}

void ChessCard::HighlightRange(Grid* pGrid, CellPosition range[], int count, bool highlight)
{
	for (int i = 0; i < count; i++)
	{
		pGrid->HighlightCell(range[i], highlight);
	}
}

bool ChessCard::IsInRange(CellPosition pos, CellPosition range[], int count)
{
	if (!pos.IsValidCell())
		return false;

	for (int i = 0; i < count; i++)
	{
		// match row and col
		if (range[i].VCell() == pos.VCell() && range[i].HCell() == pos.HCell())
			return true;
	}
	return false;
}

int ChessCard::GetPlayersInRange(Grid* pGrid, CellPosition range[], int count, Player* players[])
{
	int total = 0;
	for (int i = 0; i < count; i++)
	{
		Player* temp[MaxPlayerCount];
		int c = pGrid->GetPlayersInCell(range[i], temp);
		for (int j = 0; j < c; j++)
		{
			// avoid duplicate player
			bool found = false;
			for (int k = 0; k < total; k++)
			{
				if (players[k] == temp[j])
					found = true;
			}
			if (!found)
			{
				players[total] = temp[j];
				total++;
			}
		}
	}
	return total;
}

Card* ChessCard::Clone() const
{
	return nullptr;
}

void ChessCard::Save(ofstream& OutFile) const
{
}

void ChessCard::Load(ifstream& InFile)
{
}

ChessCard::~ChessCard()
{
}