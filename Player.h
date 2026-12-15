#pragma once

#include "Grid.h"
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	                       // player number does NOT change after construction (const.)

	int lives;	     	   // current number of player lives
	int health;		       // current value of player's health
	int justRolledDiceNum; // the current dice number which is just rolled by the player
	bool skipNextRoll;     // added it bec it is needed for class Card_DIC
public:

	Player(Cell * pCell, int playerNum); // Constructor making any needed initializations

	// ====== Setters and Getters ======
	int GetjustRolledDiceNum();   //added getter for justRolledDiceNum

	void SetSkipNextRoll(bool skip);
	bool GetSkipNextRoll() const;

	void SetCell(Cell * cell);		// A setter for the pCell
	Cell* GetCell() const;			// A getter for the pCell
	int GetHealth();            //added gat health to be used in Card_BNS
	void SetHealth(int h);      // added set health to be used in Card_BNS
	void SetLives(int lives);		// A setter for the lives
	int GetLives() const;			// a getter for the lives

	//void SetHealth(int h); // setter for player health
	int GetHealth() const; // getter for player health

	///TODO: You can add setters and getters for data members here (if needed)

	bool IsAlive() const;
	void Reset();

	// ====== Drawing Functions ======

	void Draw(Output* pOutput) const;			// Draws the Player's Circle on its current cell

	void ClearDrawing(Output* pOutput) const;	// Clears the Player's Circle from its current cell

	// ====== Game Functions ======

	void Kill(Grid* pGrid);

	void Move(Grid * pGrid, int diceNumber);	// Moves the Player with the passed diceNumber 
	                                            // and Applies the card's effect (if any) of the destination cell 
	
	void AppendPlayerInfo(string & playersInfo) const; // Appends player's info to the input string, 
	                                                   // for example: P0(health, lives)

};

