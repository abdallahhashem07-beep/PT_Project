#pragma once
#include "Action.h"
class MoveCardAction :
    public Action
{
    CellPosition destination;
public:

	MoveCardAction(ApplicationManager* pApp);  // Constructor

	// ============ Virtual Functions ============

	virtual void ReadActionParameters() ; // Reads parameters required for action to execute 
	// (code depends on action type so virtual)

	virtual void Execute() ;  // Executes action (code depends on action type so virtual)

	virtual ~MoveCardAction();  // Virtual Destructor
};

