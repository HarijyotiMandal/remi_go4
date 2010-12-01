#ifndef __TRemiAcquirisPeak_H__
#define __TRemiAcquirisPeak_H__

#include "TRemiAcqirisEvent.h"
#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisPuls.h"

#include "Riostream.h"


enum EPolarity
{
	kBad=0,
	kPositive,
	kNegative
};


// 23.01.2008 Version dahingehend ge�ndert, dass MySoftTDC Zeitwerte zwar in samples liefert, die get-Funktionen aber Zeitwerte ausschlieslich in ns zur�ckgeben!!!
//	Dadurch sollte es m�glich sein Parameter, wie etwa Zeitsummen oder Umskalierungsfaktoren f�r die Detektoren unabh�ngig von der Samplingrate ein einziges Mal festzulegen.





class TRemiAcqirisPeak  
{
public:
	TRemiAcqirisPeak(TRemiAcqirisPuls * pp)						{parentPuls=pp;clear();sampDist_ns = parentPuls->getParentChannel()->getParentEvent()->getSampleInterval()*1.e9;}
	TRemiAcqirisPeak()								{clear();}
	~TRemiAcqirisPeak()								{}

protected:
	TRemiAcqirisPeak(const TRemiAcqirisPeak& d)					{}
	TRemiAcqirisPeak& operator=(const TRemiAcqirisPeak&)		{return *this;}

public:
	void clear();

	void   setCoM(double in)				{com = in*sampDist_ns;}
	double getCoM() const					{return com;}

	void   setCFD(double in)				{cfd = in*sampDist_ns;}
	double getCFD() const					{return cfd;}
	
	void   setWichtung(double in)			{wichtung = in;}
	double getWichtung() const				{return wichtung;}

	void   setIntegral(double in)			{integral = in;}
	double getIntegral() const				{return integral;}

	void   setHeight(double in)				{height = in;}
	double getHeight() const				{return height;}
	
	void   setWidth(double in)				{width = in;}
	double getWidth() const					{return width;}

	void   setFWHM(double in)				{fwhm = in*sampDist_ns;}
	double getFWHM() const					{return fwhm;}

	void   setPosHalfLeft(double in)		{PosHalfLeft = in;}
	double getPosHalfLeft() const			{return PosHalfLeft;}

	void   setPosHalfRight(double in)		{PosHalfRight = in;}
	double getPosHalfRight() const			{return PosHalfRight;}

	void   setStartPos(Long_t in)				{startpos = in;}
	Long_t   getStartPos() const				{return startpos;}

	void   setStopPos(Long_t in)				{stoppos = in;}
	Long_t   getStopPos() const				{return stoppos;}

	void   setMaxPos(Long_t in)				{maxpos = in;}
	Long_t   getMaxPos() const				{return maxpos;}

	void   setMaximum(Long_t in)				{maximum = in;}
	Long_t   getMaximum() const				{return maximum;}

	void   setPolarity(Long_t in)				{polarity = in;}
	Long_t   getPolarity() const				{return polarity;}

	void   setUsed(bool in)				{used = in;}
	bool   getUsed() const				{return used;}

	TRemiAcqirisPuls * getParentPuls()				{return parentPuls;}

private:
	double sampDist_ns; ///< Distance between 2 samples -- is used to convert timerelated Output directly into ns independent of samplingrate
	
	double cfd;
	double wichtung;
	double integral;
	double height;
	double com;
	double width;
	double fwhm;
	double PosHalfLeft;
	double PosHalfRight;
	Long_t startpos;
	Long_t stoppos;
	Long_t maxpos;
	Long_t maximum;
	Long_t polarity;
	bool used;
	TRemiAcqirisPuls * parentPuls;
};

#endif
