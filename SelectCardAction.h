#pragma once
#include "Action.h"
class SelectCardAction :

    public Action
{
protected:
	CellPosition CardPosition;
public:
	SelectCardAction(ApplicationManager* pApp);
	virtual void ReadActionParameters() ; // Reads parameters required for action to execute 
	// (code depends on action type so virtual)

	virtual void Execute() ;  // Executes action (code depends on action type so virtual)

	virtual ~SelectCardAction();  // Virtual Destructor
};

