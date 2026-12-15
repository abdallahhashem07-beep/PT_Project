#pragma once
#include "Action.h"

// Action class responsible for deleting the currently selected card from the grid
class DeleteCardAction : public Action
{
	CellPosition cardPos;
public:
	DeleteCardAction(ApplicationManager* pApp); // constructor: passes application manager pointer

	virtual void ReadActionParameters(); // no extra input parameters required
	virtual void Execute(); // checks selected card, removes it from grid, and updates status

	virtual ~DeleteCardAction();
};