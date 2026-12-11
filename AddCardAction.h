#pragma once

#include "Action.h"

class AddCardAction : public Action
{
	// [Action Parameters]
	string cardCode;           // 1- the card code
	CellPosition cardPosition; // 2- cell position of the card

	// Note: These parameters should be read in ReadActionParameters()
	
public:
	AddCardAction(ApplicationManager *pApp); // A Constructor
		
	virtual void ReadActionParameters(); // Reads AddCardAction action parameters (cardNumber, cardPosition)
	
	virtual void Execute(); // Creates a new card object of the specific card type
	                        // and reads the card inputs of this card type (if any)
						    // to set the new card's data members
	                        // then adds this card object to its cell object
	
	virtual ~AddCardAction(); // A Virtual Destructor
};

