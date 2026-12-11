#pragma once
#include "Action.h"

class SwitchToDesignModeAction : public Action
{
public:
	SwitchToDesignModeAction(ApplicationManager* pApp);  // Constructor

	// ============ Virtual Functions ============

	virtual void ReadActionParameters(); // Reads parameters required for action to execute 

	virtual void Execute();  // Executes action (code depends on action type so virtual)

	virtual ~SwitchToDesignModeAction();  // Virtual Destructor
};

