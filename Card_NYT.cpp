#include "Card_NYT.h"

Card_NYT::Card_NYT(const CellPosition& pos) : ChessCard(pos)
{
	// set card code for Knight card
	cardCode = "NYT";
}

void Card_NYT::GetRange(CellPosition range[], int& count)
{
	count = 0;
	int r = position.VCell();
	int c = position.HCell();

	// all 8 L-shape knight offsets
	int dr[8] = { -2, -2, 2, 2, -1, -1, 1, 1 };
	int dc[8] = { -1, 1, -1, 1, -2, 2, -2, 2 };

	for (int i = 0; i < 8; i++)
	{
		CellPosition pos(r + dr[i], c + dc[i]);
		// keep only cells inside grid boundaries
		if (pos.IsValidCell())
		{
			range[count] = pos;
			count++;
		}
	}
}

void Card_NYT::Apply(Grid* pGrid, Player* pPlayer)
{
	CellPosition range[40];
	int count = 0;
	GetRange(range, count);

	// highlight L-shape cells around knight
	HighlightRange(pGrid, range, count, true);
	pGrid->GetOutput()->PrintMessage("Card NYT activated: L-shape cells highlighted.");

	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	Player* allPlayers[MaxPlayerCount];
	int total = GetPlayersInRange(pGrid, range, count, allPlayers);

	// perform 2 selection clicks inside the knight's L-shape range
	for (int click = 1; click <= 2; click++)
	{
		if (total > 0)
			pOut->PrintMessage("Card NYT (Click " + to_string(click) + "/2): Click a highlighted cell with a player.");
		else
			pOut->PrintMessage("Card NYT (Click " + to_string(click) + "/2): No players in range. Click any highlighted cell.");

		Player* cellPlayers[MaxPlayerCount];
		int c = 0;

		// validate clicked cell is inside L-shape range
		while (true)
		{
			CellPosition clicked = pIn->GetCellClicked();
			if (IsInRange(clicked, range, count))
			{
				c = pGrid->GetPlayersInCell(clicked, cellPlayers);
				if (total == 0 || c > 0)
					break;
			}
			pOut->PrintMessage("Card NYT: Invalid cell! Click a valid highlighted cell.");
		}

		// if there is a player on the clicked cell, ask user to choose bonus
		if (c > 0)
		{
			pOut->PrintMessage("Card NYT: Enter 1 for +1 Life, or 2 for +25% Health:");
			int choice = pIn->GetInteger(pOut);

			while (choice != 1 && choice != 2)
			{
				pOut->PrintMessage("Card NYT: Invalid input! Enter 1 for +1 Life, or 2 for +25% Health:");
				choice = pIn->GetInteger(pOut);
			}

			if (choice == 1)
			{
				cellPlayers[0]->SetLives(cellPlayers[0]->GetLives() + 1);
				pOut->PrintMessage("Card NYT: Granted +1 Life to player.");
			}
			else
			{
				int h = cellPlayers[0]->GetHealth();
				cellPlayers[0]->SetHealth(h + (h * 25) / 100);
				pOut->PrintMessage("Card NYT: Granted +25% Health to player.");
			}

			pGrid->UpdateInterface();
		}
		else
		{
			pOut->PrintMessage("Card NYT: No player on clicked cell.");
		}
	}

	// clear status bar, remove highlight, and refresh UI
	pOut->ClearStatusBar();
	HighlightRange(pGrid, range, count, false);
	pGrid->UpdateInterface();
}

void Card_NYT::Save(ofstream& OutFile) const
{
	Card::Save(OutFile);
	OutFile << endl;
}

void Card_NYT::Load(ifstream& Infile)
{

}

Card* Card_NYT::Clone() const
{
	return new Card_NYT(*this);
}

Card_NYT::~Card_NYT()
{
}