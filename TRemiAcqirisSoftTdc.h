#ifndef __TRemiAcqirisSoftTdc_H__
#define __TRemiAcqirisSoftTdc_H__

#include "TRemiAcqirisCfdParameter.h"
#include "TRemiIncludeFunctions.h"

#include "ConfigFile.h"

#include "TGo4Parameter.h"

#include <map>
#include <vector>

class TRemiAcqirisEvent;
class TRemiAcqirisPuls;
class TRemiAcqirisChannel;
class TRemiAcqirisPeak;
class TDCSetting;

class TRemiAcqirisPunkt
{
public: 
	TRemiAcqirisPunkt():fX(0),fY(0)				{}
	TRemiAcqirisPunkt(Double_t x,Double_t y):
	  fX(x),fY(y)					{}
public:
	Double_t		&x()				{return fX;}
	Double_t		 x()const			{return fX;}
	Double_t		&y()				{return fY;}
	Double_t		 y()const			{return fY;}

private:
	Double_t fX; 
	Double_t fY;
};



class TDCSetting{
public:
	void setValue(Int_t chan,Double_t value)		{set[chan]=value;}
	Double_t getValue(Int_t chan)					{return set[chan];}
	Bool_t exists(Int_t chan);
private:
	std::map<Int_t,Double_t> set;
};

class TRemiAcqirisSoftTdc : public TRemiIncludeFunctions
{
public:
	TRemiAcqirisSoftTdc();
	TRemiAcqirisSoftTdc(ConfigFile *AcqConf);
	~TRemiAcqirisSoftTdc()		{}
	void search_for_Peaks(TRemiAcqirisEvent &Event);
	template<class T> void findPeaks_CoM(TRemiAcqirisEvent &Event, Int_t chan);
	template<class T> void findPeaks_CFD(TRemiAcqirisEvent &Event, Int_t chan);


	enum eMethod{kNone=0, kCoM=1, kCFD=2, kRisingEdge=3, kSearchHighRes=4};
	enum eBits{k8Bit=8,k16Bit=16};
	enum ePolarity{kPos=1, kNeg=2};
private:
	void createNewtonPolynomial(Double_t * x, Double_t * y, Double_t * coeff);
	Double_t evalNewtonPolynomial(Double_t * x,Double_t * coeff, Double_t X);
	Double_t findXForGivenY(Double_t * x, Double_t * coeff, Double_t Y, Double_t Start);
	
	Int_t mNumAcqChan;	///< No. of Channels defined in the config file
	
	
	std::vector< TGo4Parameter* >	fParaSoftTdc;	///< TDC parameters for each channel. The class of each individual parameter object depends on the selected TDC method
};


#endif
