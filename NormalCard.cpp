#include "NormalCard.h"


NormalCard::NormalCard(const CellPosition & pos) : Card(pos)
{
}



NormalCard::~NormalCard()
{
}


color NormalCard::GetCellColor()
{
	return UI.CellColor_HasNormCard;
}