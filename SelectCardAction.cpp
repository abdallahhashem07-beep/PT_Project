#include "SelectCardAction.h"
#include"ApplicationManager.h"
#include"Grid.h"
SelectCardAction::SelectCardAction(ApplicationManager* pApp):Action(pApp)
{
	
}

void SelectCardAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
}

void SelectCardAction::Execute()
{
}

SelectCardAction::~SelectCardAction()
{
}
