#ifndef _SORTEDEVENT_H__
#define _SORTEDEVENT_H__

#include <vector>

#include "TRemiAcqirisSortedVals.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisDetector.h"





class SortedEvent
{
public:
	SortedEvent()	{}
	SortedEvent(std::vector<TRemiAcqirisSortedVals> IonHits, std::vector<double> in_Int_analog, std::vector<double> in_Int_digital,double delay, long IdDet) :ionHits(IonHits),Int_analog(in_Int_analog),Int_digital(in_Int_digital),idDet(IdDet)	{}
	SortedEvent(std::vector<TRemiAcqirisSortedVals> IonHits, std::vector<TRemiAcqirisSortedVals> ElecHits, std::vector<double> in_Int_analog, std::vector<double> in_Int_digital,double delay) :ionHits(IonHits),elecHits(ElecHits),Int_analog(in_Int_analog),Int_digital(in_Int_digital),idDet(kIonElec)	{}
	~SortedEvent()	{}
	void read(TRemiAcqirisArchive &ar);
	void write(TRemiAcqirisArchive &ar);
	void clear()	{ionHits.clear();elecHits.clear();Int_analog.clear();Int_digital.clear();}

	//--------------------- SETTERS ----------------------------------------------------
	void set_DetHits(TRemiAcqirisDetector *det);
	void set_IdDet(TRemiAcqirisDetector *det);
	void set_IonHits(std::vector<TRemiAcqirisSortedVals> in)				{ionHits=in;}
	void set_ElecHits(std::vector<TRemiAcqirisSortedVals> in)				{elecHits=in;}
	void set_Int_analog(std::vector<double> in)					{Int_analog=in;}
	void set_Int_digital(std::vector<double> in)				{Int_digital=in;}
	void set_Delay(double in)									{delay=in;}
	//--------------------- GETTERS ----------------------------------------------------
	long get_NIonHits()						{return ionHits.size();}
	long get_NElecHits()					{return elecHits.size();}
	TRemiAcqirisSortedVals * const get_IonHit(long index)		{return (index < ionHits.size())?(&ionHits[index]):0;}
	TRemiAcqirisSortedVals * const get_ElecHit(long index)	{return (index< elecHits.size())?(&elecHits[index]):0;}
	double get_Int_analog_SbS(long index)	{return (index<Int_analog.size())?Int_analog[index]:-1.;}
	double get_Int_digital_SbS(long index)	{return (index<Int_digital.size())?Int_digital[index]:-1.;}
	double get_Delay()						{return delay;}
	long get_NbrMinibunches()				{return Int_analog.size();}

private:
	std::vector<TRemiAcqirisSortedVals>				ionHits;
	std::vector<TRemiAcqirisSortedVals>				elecHits;
	std::vector<double>						Int_analog;
	std::vector<double>						Int_digital;
	double									delay;
	long									idDet;
};

#endif