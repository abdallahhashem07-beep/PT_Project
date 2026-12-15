#include "Player.h"

#include "NormalCard.h"
#include "ChessCard.h"

Player::Player(Cell * pCell, int playerNum) : lives(3), health(100), playerNum(playerNum),justRolledDiceNum(0)
{
	this->pCell = pCell;
	
	skipNextRoll = false;
	// Make all the needed initialization or validations
}

// ====== Setters and Getters ======

void Player::SetHealth(int h)
{
	if (h < 0)
	{
		h = 0;
	}
	if (h > 100)
	{
		h = 100;
	}

	health = h;
}
int Player::GetjustRolledDiceNum()
{
	return justRolledDiceNum;
}

void Player::SetSkipNextRoll(bool skip)
{
	skipNextRoll = skip;
}

bool Player::GetSkipNextRoll() const
{
	return skipNextRoll;
}

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

int Player::GetHealth()
{
	return health;
}

void Player::SetLives(int lives)
{
	// Make any needed validations
	this->lives = lives;
}

int Player::GetLives() const
{
	return lives;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOutput) const
{
	color playerColor = UI.PlayerColors[playerNum];


	///TODO: use the appropriate output function to draw the player with "playerColor"
	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
}
bool Player::IsAlive() const {  //verification of player existence
	return lives > 0;
}

void Player::Reset() {
	lives = 3;
	health = 100;
	justRolledDiceNum = 0;
}

void Player::ClearDrawing(Output* pOutput) const
{
	// To remove the player from cell, draw the player circle with the cell background color

	color cellColor;


	///TODO: Use UI.CellColor_NoCard, UI.CellColor_HasNormCard, UI.CellColor_HasChessCard 
	//       appropriately to set the cellColor variable. 
	//       You will use pCell->GetCard() of class Cell and GetCellColor() of class Card
	//       (Note: NO need for the dynamic_cast here to know the color, 
	//              the virtual GetCellColor() performs the operation)
	Card* Card = pCell->GetCard();
	if (Card != NULL)
		cellColor = Card->GetCellColor();
	else
		cellColor = UI.CellColor_NoCard;

	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
	
	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)

}
//
//void Player::SetHealth(int h)
//{
//	if (h < 0)
//		health = 0;
//	else
//		health = h;
//}

int Player::GetHealth() const
{
	return health;
}

// ====== Game Functions ======

void Player::Kill(Grid* pGrid)
{
	if (IsAlive())
		lives--;
	
	health = 100;
	
	CellPosition startPos(1);
	pGrid->UpdatePlayerCell(this, startPos);
}

void Player::Move(Grid * pGrid, int diceNumber)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Set the justRolledDiceNum with the passed diceNumber, this data is used in some cards
	justRolledDiceNum = diceNumber;
	// 2- Get the player current cell position, say "position", and add to it the diceNumber to update it with the new position
	//    Using the appropriate function of CellPosition class
	int playerNextPosition = diceNumber + GetCell()->GetCellPosition().GetCellNum();
	if (playerNextPosition > 100) {
		pGrid->PrintErrorMessage("Player exceeded 100.");
		return;
	}
	else if (playerNextPosition == 100) {
		pGrid->UpdatePlayerCell(this, CellPosition(99));
		pGrid->SetEndGame(true);
		pGrid->GetOutput()->PrintMessage("Game Over.");
		return;
	}
	// 3- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed "position" (the updated one)
	//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
	pGrid->UpdatePlayerCell(this, CellPosition(playerNextPosition));
	// 4- If the destination cell of the move contains another existing player, kill the existing player (Collision Rule)
	pGrid->CheckPlayerCollision(this);
	// 5- Apply() the card of the reached destination cell (if any)
	if (pCell->GetCard())
	{
		pGrid->PrintErrorMessage("You reached a card. Click to continue.");
		pCell->GetCard()->Apply(pGrid, this);
	}
	// 6- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)


	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).

}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(health) + ", ";
	playersInfo += to_string(lives) + ")";
}