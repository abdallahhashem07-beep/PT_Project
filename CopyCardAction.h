#pragma once
#include "Action.h"

class CopyCardAction :
    public Action
{
	public:
		CopyCardAction(ApplicationManager* pApp);
		virtual void ReadActionParameters(); // Reads parameters required for action to execute 
	// (code depends on action type so virtual)

	virtual void Execute() ;  // Executes action (code depends on action type so virtual)

	virtual ~CopyCardAction();  // Virtual Destructor
};

