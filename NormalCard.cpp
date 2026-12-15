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

void NormalCard::Save(ofstream& OutFile)
{

}

void NormalCard::Load(ifstream& Infile)
{
}

Card* NormalCard::Clone() const
{
	return nullptr;
}
