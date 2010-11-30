#ifndef __MyCFD_H_
#define __MyCFD_H_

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
	void   setDelay(long in)		{d = in;}
	long   getDelay() const			{return d;}

	void   setZero(long in)			{z = in;}
	long   getZero() const			{return z;}

	void   setThresh(double in)		{t = in;}
	double getThresh() const		{return t;}

	void   setFraction(double in)	{f = in;}
	double getFraction() const		{return f;}

	void   setTSLow(long in)		{low = in;}
	long   getTSLow() const			{return low;}

	void   setTSHigh(long in)		{high = in;}
	long   getTSHigh() const		{return high;}

private:
	long low;		///< the lower timestamp value
	long high;		///< the higher timestamp value
	long d;			///< the delay value of the cfd
	long z;			///< the zero value of the cfd
	double f;		///< the fraction value of the cfd
	double t;		///< the threshold value of the cfd in mV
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
	double getFraction(long TS);
	long   getDelay(long TS);
	long   getZero(long TS);
	double getThreshold(long TS);
	bool   isInRange(long TS);

	TRemiAcqirisCFDValue * add(long TSLow, long TSHigh, long Delay, double Fraction, long Zero, double Threshold);

private:
	std::vector<TRemiAcqirisCFDValue*> cfdsets;	//vector of Pointers to the cfd values
};


#endif