#include "Grid.h"

#include "Cell.h"
#include "Card.h"
#include "Player.h"

Grid::Grid(Input * pInput, Output * pOutput) : pInput(pInput), pOutput(pOutput) // Initializing pInput, pOutput
{
	// Allocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			cellList[i][j] = new Cell(i, j);
		}
	}

	// Allocate thePlayer Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		playerList[i] = new Player(cellList[NumVerticalCells-1][0], i); // first cell
		playerList[i]->Draw(pOutput); // initially draw players in the first cell
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize clipboard with NULL
	clipboard = NULL;

	// Initialize endGame with false
	endGame = false;
	selectedCard = NULL;//we set it to null if it does not point to a card cell
}


// ========= Adding or Removing Cards to Cells =========


bool Grid::AddCardToCell(Card * pNewCard)  ///TODO: think if any validation is needed
{
	// Get the cell position of pNewCard
	CellPosition pos = pNewCard->GetPosition();

	if (pos.IsValidCell()) // Check if valid position
	{
		int cellNum = pos.GetCellNum();
		if (cellNum == 1 || cellNum == 99)
			return false;
		// Get the previous Card of the Cell
		Card * pPrevCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if( pPrevCard)  // the cell already contains a card (if not null)
			return false; // do NOT add and return false

		// Set the card of the Cell with the new card
		cellList[pos.VCell()][pos.HCell()]->SetCard(pNewCard);
		return true; // indicating that addition is done
	}

	return false; // if not a valid position
}

void Grid::RemoveCardFromCell(const CellPosition & pos)
{
	if (pos.IsValidCell()) // Check if valid position
	{
		// Note: you can deallocate the object here before setting the pointer to null if it is needed

		cellList[pos.VCell()][pos.HCell()]->SetCard(NULL);
	}
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
	// Clear the player's circle from the old cell position
	player->ClearDrawing(pOutput);

	// Set the player's CELL with the new position
	Cell * newCell = cellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);	

	// Draw the player's circle on the new cell position
	player->Draw(pOutput);
}


// ========= Setters and Getters Functions =========


Input * Grid::GetInput() const
{
	return pInput;
}

Output * Grid::GetOutput() const
{
	return pOutput;
}

void Grid::SetClipboard(Card * pCard) // to be used in copy/cut
{
	// you may update slightly in implementation if you want (but without breaking responsibilities)
	clipboard = pCard;
}

Card * Grid::GetClipboard() const // to be used in paste
{
	return clipboard;
}

void Grid::SetSelectedCard(Card* pCard)
{
	// remove the highlight of the old selected card 
	if (selectedCard != NULL)
	{
		CellPosition oldPos = selectedCard->GetPosition();
		if (oldPos.IsValidCell())
			cellList[oldPos.VCell()][oldPos.HCell()]->SetHighlighted(false);
	}

	selectedCard = pCard;

	// Highlight the cell of the new selected card 
	if (selectedCard != NULL)
	{
		CellPosition newPos = selectedCard->GetPosition();
		if (newPos.IsValidCell())
			cellList[newPos.VCell()][newPos.HCell()]->SetHighlighted(true);
	}
}

Card* Grid::GetSelectedCard()
{
	return selectedCard;
}



void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}

int Grid::GetCardsCount() const
{
	int count = 0;
	for (int i = NumVerticalCells - 1; i >= 0; i--) // bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // left to right
		{
			if (cellList[i][j]->GetCard() != NULL)
				count++;
		}
	}
	return count;

}

void Grid::AdvanceCurrentPlayer()
{
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount; // this generates value from 0 to MaxPlayerCount - 1 (0 to 3)
		if (playerList[currPlayerNumber]->IsAlive())
		{
			return;
		}
	}
}

void Grid::SaveAll(ofstream& OutFile) const
{
	for (int i = NumVerticalCells - 1; i >= 0; i--) // bottom up (so the cards are saved in increasing cell number)
	{
		for (int j = 0; j < NumHorizontalCells; j++) // left to right
		{
			Card* pCard = cellList[i][j]->GetCard();
			if (pCard != NULL)
				pCard->Save(OutFile); // virtual: each card type saves itself
		}
	}

}


void Grid::HighlightCell(const CellPosition& pos, bool h)
{
	if (!pos.IsValidCell())
		return;

	Cell* pCell = cellList[pos.VCell()][pos.HCell()];
	pCell->SetHighlighted(h);
	pCell->Draw(pOutput);
	pOutput->PrintMessage("Grid: Cell " + to_string(pos.GetCellNum()) + (h ? " highlighted." : " unhighlighted."));
}

int Grid::GetPlayersInCell(const CellPosition& pos, Player* players[]) const
{
	if (!pos.IsValidCell())
		return 0;

	int count = 0;
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		if (playerList[i] != NULL && playerList[i]->GetLives() > 0 && playerList[i]->GetCell() != NULL)
		{
			if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum())
			{
				players[count] = playerList[i];
				count++;
			}
		}
	}
	return count;
}

int Grid::GetCardCount(const string& code) const
{
	int count = 0;
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();
			if (pCard != NULL && pCard->GetCardCode() == code)
			{
				count++;
			}
		}
	}
	return count;
}
// ========= Other Getters =========

void Grid::ResetPlayers()
{
	CellPosition startPosition(1);

	for (int i = 0; i < MaxPlayerCount; i++)
	{
		playerList[i]->Reset();
		UpdatePlayerCell(playerList[i], startPosition);
	}

	currPlayerNumber = 0;
}

void Grid::CheckPlayerCollision(Player* pMovingPlayer)
{
	int currentCellNum = pMovingPlayer->GetCell()->GetCellPosition().GetCellNum();

	if (currentCellNum == 1)
		return;

	for (int i = 0; i < MaxPlayerCount; i++)
	{
		if (playerList[i] != pMovingPlayer && playerList[i]->IsAlive())
		{
			if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == currentCellNum)
			{
				playerList[i]->Kill(this);
			}
		}
	}
}


Player * Grid::GetCurrentPlayer() const
{
	return playerList[currPlayerNumber];
}

int Grid::GetCurrPlayerNumber() {
	return currPlayerNumber;
}

// ========= User Interface Functions =========


void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// 1- Draw cells with or without cards 
		for (int i = NumVerticalCells-1; i >= 0 ; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				cellList[i][j]->Draw(pOutput);
			}
		}

		// 2- Draw players
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->Draw(pOutput);
		}
	}
	else // In PLAY Mode
	{
		// 1- Print Player's Info
		string playersInfo = "";
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->AppendPlayerInfo(playersInfo); // passed by reference
			if (i < MaxPlayerCount-1) // except the last player
				playersInfo += ", ";
		}
		playersInfo += " | Curr = " + to_string(currPlayerNumber);

		pOutput->PrintPlayersInfo(playersInfo);

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cards do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOutput->PrintMessage(msg);
	int x, y;
	pInput->GetPointClicked(x, y);
	pOutput->ClearStatusBar();
}

Card* Grid::GetNextCard(const CellPosition& pos)
{

	for (int i = pos.GetCellNum() + 1; i <= 99; i++)
	{
		CellPosition p(i);
		Card* pCard = cellList[p.VCell()][p.HCell()]->GetCard();
		if (pCard != nullptr)
			return pCard;
	}
	
	return nullptr;
}

Card* Grid::GetPreviousCard(const CellPosition& pos)
{
	for (int i = pos.GetCellNum() - 1; i >= 1; i--)
	{
		CellPosition p(i);
		Card* pCard = cellList[p.VCell()][p.HCell()]->GetCard();
		if (pCard != nullptr)
			return pCard;
	}

	return nullptr;
}


Card* Grid::GetCardAtCell(const CellPosition& pos) const
{
	if (!pos.IsValidCell())
		return NULL;

	return cellList[pos.VCell()][pos.HCell()]->GetCard();
}

void Grid::DeleteAllCards()
{
	
		SetSelectedCard(NULL); // first, because it needs the selected card to be still alive

		for (int i = NumVerticalCells - 1; i >= 0; i--)
		{
			for (int j = 0; j < NumHorizontalCells; j++)
			{
				Card* pCard = cellList[i][j]->GetCard();
				if (pCard != NULL)
				{
					cellList[i][j]->SetCard(NULL);
					delete pCard;
				}
			}
		}
	
}

Grid::~Grid()
{
	delete pInput;
	delete pOutput;

	// Deallocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) 
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			delete cellList[i][j];
		}
	}

	// Deallocate the Player Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		delete playerList[i];
	}
}