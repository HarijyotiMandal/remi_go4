#ifndef __TRemiAcqirisSoftTDC_H__
#define __TRemiAcqirisSoftTDC_H__

#include <map>

class MyEvent;
class MyPuls;
class MyChannel;
class MyPeak;
class TDCSetting;

class MyPunkt
{
public: 
	MyPunkt():fX(0),fY(0)				{}
	MyPunkt(double x,double y):
	  fX(x),fY(y)					{}
public:
	double		&x()				{return fX;}
	double		 x()const			{return fX;}
	double		&y()				{return fY;}
	double		 y()const			{return fY;}

private:
	double fX; 
	double fY;
};



class TDCSetting{
public:
	void setValue(int chan,double value)		{set[chan]=value;}
	double getValue(int chan)					{return set[chan];}
	bool exists(int chan);
private:
	std::map<int,double> set;
};

class SoftTDC
{
public:
	SoftTDC();
	~SoftTDC()		{}
	void search_for_Peaks(MyEvent &ev);
	template<class T> void findPeaks_CoM(MyEvent &ev);
	template<class T> void findPeaks_CFD(MyEvent &ev);

	void set_Method(long in)													{method=in;}
	void set_CFD_Delay(long chan,double value)									{delays.setValue(chan,value);}
	void set_CFD_Walk(long chan,double value)									{walks.setValue(chan,value);}
	void set_CFD_Threshold(long chan,double value)								{thresholds.setValue(chan,value);}
	void set_CFD_Fraction(long chan,double value)								{fractions.setValue(chan,value);}

	enum eMethod{kCoM=1,kCFD=2};
	enum eBits{k8Bit=8,k16Bit=16};
	enum ePolarity{kPos=1, kNeg=2};
private:
	void createNewtonPolynomial(double * x, double * y, double * coeff);
	double evalNewtonPolynomial(double * x,double * coeff, double X);
	double findXForGivenY(double * x, double * coeff, double Y, double Start);
	
	long method;
	TDCSetting delays;
	TDCSetting walks;
	TDCSetting thresholds;
	TDCSetting fractions;
};


#endif
