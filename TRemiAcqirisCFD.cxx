#include "TRemiAcqirisCFD.h"


//______________________________________________________________________________________________________________________
TRemiAcqirisCFDValue* TRemiAcqirisCFD::add(Long_t TSLow, Long_t TSHigh, Long_t Delay, Double_t Fraction, Long_t Zero, Double_t threshold)
{
	//--create a new cfdvalue object--//
	TRemiAcqirisCFDValue * v = new TRemiAcqirisCFDValue();

	//--set its values to the ones that we want--//
	v->setDelay(Delay);
	v->setFraction(Fraction);
	v->setZero(Zero); 
	v->setThresh(threshold);

	v->setTSLow(TSLow);
	v->setTSHigh(TSHigh);

	//--add it to the vector and return it--//
	cfdsets.push_back(v);
	return v;
}

//______________________________________________________________________________________________________________________
bool TRemiAcqirisCFD::isInRange(Long_t TS)
{
	//--go through all cfd values and check wether--//
	//--the timestamp is between the high and low timestamp of the value--//
	for (Int_t i=0;i<cfdsets.size();++i)
		if((cfdsets[i]->getTSLow() <= TS) && (TS <= cfdsets[i]->getTSHigh()))
			return true;

	//when we are here this is not the case so we have to return false--//
	return false;
}
	
//______________________________________________________________________________________________________________________
Long_t TRemiAcqirisCFD::getDelay(Long_t TS)
{
	//--go through all cfd values and check wether--//
	//--the timestamp is between the high and low timestamp of the value--//

	for (Int_t i=0;i<cfdsets.size();++i)
		if((cfdsets[i]->getTSLow() <= TS) && (TS <= cfdsets[i]->getTSHigh()))
			return cfdsets[i]->getDelay();

	//--if we haven't found anything return 0--//
	return 0;
}

//______________________________________________________________________________________________________________________
Double_t TRemiAcqirisCFD::getFraction(Long_t TS)
{
	//--go through all cfd values and check wether--//
	//--the timestamp is between the high and low timestamp of the value--//

	for (Int_t i=0;i<cfdsets.size();++i)
		if((cfdsets[i]->getTSLow() <= TS) && (TS <= cfdsets[i]->getTSHigh()))
			return cfdsets[i]->getFraction();

	//--if we haven't found anything return 0--//
	return 0;
}

//______________________________________________________________________________________________________________________
Long_t TRemiAcqirisCFD::getZero(Long_t TS)
{
	//--go through all cfd values and check wether--//
	//--the timestamp is between the high and low timestamp of the value--//

	for (Int_t i=0;i<cfdsets.size();++i)
		if((cfdsets[i]->getTSLow() <= TS) && (TS <= cfdsets[i]->getTSHigh()))
			return cfdsets[i]->getZero();

	//--if we haven't found anything return 0--//
	return 0;
}

//______________________________________________________________________________________________________________________
Double_t TRemiAcqirisCFD::getThreshold(Long_t TS)
{
	//--go through all cfd values and check wether--//
	//--the timestamp is between the high and low timestamp of the value--//

	for (Int_t i=0;i<cfdsets.size();++i)
		if((cfdsets[i]->getTSLow() <= TS) && (TS <= cfdsets[i]->getTSHigh()))
			return cfdsets[i]->getThresh();

	//--if we haven't found anything return 0--//
	return 0;
}