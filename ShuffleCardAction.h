#pragma once
#include "Action.h"
class ShuffleCardAction :
    public Action
{
public:
	ShuffleCardAction(ApplicationManager* pApp); 

	virtual void ReadActionParameters(); 

	virtual void Execute(); 

	virtual ~ShuffleCardAction(); 

};

