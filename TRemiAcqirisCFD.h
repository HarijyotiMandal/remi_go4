#ifndef __TRemiAcqirisCFD_H_
#define __TRemiAcqirisCFD_H_

#include "Rtypes.h"

#include <vector>

class TRemiAcqirisCFDValue
{
	public:
		TRemiAcqirisCFDValue():low(0),high(0),d(0),z(0),f(0),t(0)	{}
		~TRemiAcqirisCFDValue()									{}

	protected:
		TRemiAcqirisCFDValue& operator=(const TRemiAcqirisCFDValue& in)	{return *this;}
		TRemiAcqirisCFDValue(const TRemiAcqirisCFDValue& in)			{}
		
	public:
		void   setDelay(Long_t in)		{d = in;}
		Long_t   getDelay() const			{return d;}

		void   setZero(Long_t in)			{z = in;}
		Long_t   getZero() const			{return z;}

		void   setThresh(Double_t in)		{t = in;}
		Double_t getThresh() const		{return t;}

		void   setFraction(Double_t in)	{f = in;}
		Double_t getFraction() const		{return f;}

		void   setTSLow(Long_t in)		{low = in;}
		Long_t   getTSLow() const			{return low;}

		void   setTSHigh(Long_t in)		{high = in;}
		Long_t   getTSHigh() const		{return high;}

	private:
		Long_t low;		///< the lower timestamp value
		Long_t high;		///< the higher timestamp value
		Long_t d;			///< the delay value of the cfd
		Long_t z;			///< the zero value of the cfd
		Double_t f;		///< the fraction value of the cfd
		Double_t t;		///< the threshold value of the cfd in mV
};


class TRemiAcqirisCFD
{
	public:
		TRemiAcqirisCFD()								{}
		~TRemiAcqirisCFD()							{for (size_t i=0;i<cfdsets.size();++i) delete cfdsets[i];}

	protected:
		TRemiAcqirisCFD& operator=(const TRemiAcqirisCFD& in)	{return *this;}
		TRemiAcqirisCFD(const TRemiAcqirisCFD& in)				{}

	public:
		Double_t getFraction(Long_t TS);
		Long_t   getDelay(Long_t TS);
		Long_t   getZero(Long_t TS);
		Double_t getThreshold(Long_t TS);
		bool   isInRange(Long_t TS);

		TRemiAcqirisCFDValue * add(Long_t TSLow, Long_t TSHigh, Long_t Delay, Double_t Fraction, Long_t Zero, Double_t Threshold);

	private:
		std::vector<TRemiAcqirisCFDValue*> cfdsets;	//vector of Pointers to the cfd values
};


#endif

