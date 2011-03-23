#ifndef __TRemiAcqirisSoftAdc_H__
#define __TRemiAcqirisSoftAdc_H__

#include "../Core/TRemiIncludeFunctions.h"

#include "../Core/Extern/ConfigFile.h"

#include "TString.h"

#include <vector>

class TRemiAcqirisEvent;
class TRemiAcqirisPuls;
class TRemiAcqirisChannel;
class TRemiAcqirisPeak;




class TRemiAcqirisSoftAdc : public TRemiIncludeFunctions
{
public:
	TRemiAcqirisSoftAdc();
	TRemiAcqirisSoftAdc(ConfigFile* AcqConf);
	~TRemiAcqirisSoftAdc()		{}
	void runAdc(TRemiAcqirisEvent &Event);

	enum eMethod {kNone=0, kLastInt=1, kFirstInt=2, kFirstTime=3};
	enum eBits {k8Bit=8, k16Bit=16};
// 	enum ePolarity{kNeg=-1, kBad=0, kPos=1};
	
private:
	template<class T> void runAdcTemplate(TRemiAcqirisEvent &Event);
	
	template<class T> void LastInt(TRemiAcqirisEvent &Event, TRemiAcqirisChannel* Channel);
	template<class T> void FirstInt(TRemiAcqirisEvent &Event, TRemiAcqirisChannel* Channel);
	template<class T> void FirstTime(TRemiAcqirisEvent &Event, TRemiAcqirisChannel* Channel);
	
	void fillRawSpectra(TRemiAcqirisEvent &Event);
	
	void initWatchMode();
	template<class T> void watchMode(TRemiAcqirisEvent &Event);
	
	Int_t mNumAcqChan;	///< No. of Channels defined in the config file
	
	std::vector<Int_t>	mMethod;	///< ADC method for each channel
	
	std::vector<TH1I*>	fHistRawAdc;	///< Histograms showing all peaks per Acqiris channel

	Bool_t mWatchMode;	///< Flag if TDC watching is activated
	std::vector< std::vector< TGraph* > >	fPulseGraph;	///< Graphs of Pulse traces
	std::vector< TGo4Picture* >	fPicGraphs;	///< Pictures with graphs for each channel
	Int_t mNumPulseGraphs;	///< No. of pulses to show per channel
	Int_t mNumPulseGraphColumns;	///< No. of columns in pulse pictures

};


#endif
