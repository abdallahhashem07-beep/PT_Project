#pragma once
#include "Action.h"

class SwitchToPlayModeAction : public Action
{
public:
	SwitchToPlayModeAction(ApplicationManager* pApp);  // Constructor

	// ============ Virtual Functions ============

	virtual void ReadActionParameters(); // Reads parameters required for action to execute 

	virtual void Execute();  // Executes action (code depends on action type so virtual)

	virtual ~SwitchToPlayModeAction();  // Virtual Destructor
};

