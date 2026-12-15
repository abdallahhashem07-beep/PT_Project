#pragma once
#include<fstream>
#include "Player.h"
#include "CellPosition.h"
#include <string>
#include<fstream>
using namespace std;

// Base Class of All Types of Cards
// Note: We will make each type of Card in a separate class because:
// it may have additional data members, in addition, functions like: Apply(), ...etc. have different implementation depending on card type
class Card
{
	static	int uniqueID;
	
protected:
	CellPosition position; // The current cell position of the card
	int id;
	string cardCode; // A string representing the card code
	int cardID;
	static int nextCardID;
	
public:
	Card(const CellPosition & pos);   // A Constructor for card that takes the cell position of it
	void setid(int loadid);
	
	CellPosition GetPosition() const; // The getter of position

	void SetCardCode(string ccode);   // The setter of card number

	string GetCardCode();             // The getter of card number

	void Draw(Output* pOutput, bool highlighted) const;  // Draws a cell containing the "cardCode" in cell "position" with the correct color
	                                                  // It is not a virtual function, because same implementation for any Card Type

	// ============ Virtual Functions ============

	///TODO: For each of the following virtual functions, decide if it should be [ pure ] virtual or not

	virtual void ReadCardInputs(Grid * pGrid);   // It reads the "design-mode" parameters specific for each Card Type
	                                             // It is a virtual function (implementation depends on Card Type)


	virtual void Apply(Grid* pGrid, Player* pPlayer) = 0;  // Applys the effect/action of the card on the passed Player in "play-mode"
	                                                       // For example, applying a ladder card is by moving player up, and so on
	virtual void Save(ofstream& OutFile) const;													   // It is a virtual function (implementation depends on Card Type)
	virtual void Load(ifstream& InFile);
	// The following functions are examples of what should be supported by the Card class
	// They should be overridden appropriately by each inherited class

	///TODO: Decide the parameters that you should pass to each function ====	
	//virtual void Save(ofstream& OutFile);
	//virtual void Load(ifstream& Infile);
	//virtual void Save(ofstream &OutFile) = 0;	// Saves the GameObject parameters to the file
	//virtual void Load(ifstream &Infile) = 0;	// Loads and Reads the GameObject parameters from the file
	virtual Card* Clone() const = 0; // will be used in design mode by copy and paste
	virtual	color GetCellColor() = 0; // Returns the cell background color of the card type
	void SetPosition(const CellPosition& pos);
	virtual ~Card(); // A Virtual Destructor
};

