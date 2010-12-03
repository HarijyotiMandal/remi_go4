#ifndef __TRemiAcqirisPeak_H__
#define __TRemiAcqirisPeak_H__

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


// 23.01.2008 Version dahingehend ge�ndert, dass TRemiAcqirisSoftTdc Zeitwerte zwar in samples liefert, die get-Funktionen aber Zeitwerte ausschlieslich in ns zur�ckgeben!!!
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

		void   setCoM(Double_t in)				{com = in*sampDist_ns;}
		Double_t getCoM() const					{return com;}

		void   setCFD(Double_t in)				{cfd = in*sampDist_ns;}
		Double_t getCFD() const					{return cfd;}
		
		void   setWichtung(Double_t in)			{wichtung = in;}
		Double_t getWichtung() const				{return wichtung;}

		void   setIntegral(Double_t in)			{integral = in;}
		Double_t getIntegral() const				{return integral;}

		void   setHeight(Double_t in)				{height = in;}
		Double_t getHeight() const				{return height;}
		
		void   setWidth(Double_t in)				{width = in;}
		Double_t getWidth() const					{return width;}

		void   setFWHM(Double_t in)				{fwhm = in*sampDist_ns;}
		Double_t getFWHM() const					{return fwhm;}

		void   setPosHalfLeft(Double_t in)		{PosHalfLeft = in;}
		Double_t getPosHalfLeft() const			{return PosHalfLeft;}

		void   setPosHalfRight(Double_t in)		{PosHalfRight = in;}
		Double_t getPosHalfRight() const			{return PosHalfRight;}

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

		void   setUsed(Bool_t in)				{used = in;}
		Bool_t   getUsed() const				{return used;}

		TRemiAcqirisPuls * getParentPuls()				{return parentPuls;}

	private:
		Double_t sampDist_ns; ///< Distance between 2 samples -- is used to convert timerelated Output directly into ns independent of samplingrate
		
		Double_t cfd;
		Double_t wichtung;
		Double_t integral;
		Double_t height;
		Double_t com;
		Double_t width;
		Double_t fwhm;
		Double_t PosHalfLeft;
		Double_t PosHalfRight;
		Long_t startpos;
		Long_t stoppos;
		Long_t maxpos;
		Long_t maximum;
		Long_t polarity;
		Bool_t used;
		TRemiAcqirisPuls * parentPuls;
};

#endif
