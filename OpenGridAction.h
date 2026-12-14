#pragma once
#include "Action.h"
#include "ApplicationManager.h"
class OpenGridAction :
    public Action
{
	string fileName;// we will get it from the userin read action parameters
public:
    OpenGridAction(ApplicationManager* pApp);
	virtual void ReadActionParameters(); // Reads parameters required for action to execute 
	// (code depends on action type so virtual)

	virtual void Execute() ;  // Executes action (code depends on action type so virtual)

	virtual ~OpenGridAction();  // Virtual Destructor
};

