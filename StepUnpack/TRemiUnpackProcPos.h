//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the base class for all position-calculating classes
//----------------------------------------------------------------

#ifndef GUARD_TREMI_UNPACK_PROC_POS_H
#define GUARD_TREMI_UNPACK_PROC_POS_H

#include "TRemiUnpackProcTof.h"
#include "../Core/Point/TRemiDetectorHit.h"

#include <vector>

class ConfigFile;

class TH1I;
class TH2I;

class TGo4WinCond;
class TGo4PolyCond;

/**
 * \brief Abstract base class for all position-sensitive detector read-out classes
 * 
 * Provides the pure virtual function CalculatePosition() which is used in TRemiUnpackProc::UnpackProcessor() to calculate a particle's position. The implementation of this function has to be made in each extended class for each detector type
 */
class TRemiUnpackProcPos : public TRemiUnpackProcTof
{
	public:
		TRemiUnpackProcPos();
		
		TRemiUnpackProcPos(ConfigFile* UnpackConf, TString particle);
		
		~TRemiUnpackProcPos();
		
		virtual void CalculatePosition() = 0; ///< Function to calculate position. Has to be overwritten by extended classes
		
		Bool_t FindSingleLayerEvent(std::vector<Float_t>::iterator &value1, std::vector<Float_t>::iterator &value2, std::vector<Float_t> &list1, std::vector<Float_t> &list2, Float_t McpValue, TGo4WinCond* ConTimeSum, TGo4WinCond* ConSort1, TGo4WinCond* ConSort2, TH1I* SumHist=0);
		
		void FillPosHistograms() const;
		
		void GetPosition(std::vector<TRemiXY> &Position) const;
		
		void GetHits(std::vector<TRemiDetectorHit> &Hits) const;
		
// !!! Moved to ProcTof
//		void SetMbIndex(Int_t in)	{ mMbIndex = in;}
		
		Bool_t TestPosCondition(TRemiDetectorHit &Hit);
		Bool_t TestTofCondition(TRemiDetectorHit &Hit);
		
		
	protected:
		// Histograms for sorted hits
		TH1I* 	fSortTof;	//!< Histogram for sorted times-of-flight 
		
		TH2I*	fSortXY;	///< Position spectra
		TH1I*	fSortX;	///< X coordinate spectra
		TH1I*	fSortY;	///< Y coordinate spectra
		TH1I*   fSortR;	///< Radius of detector hit spectra
		TH2I*	fSortXY_ct;	///< Position spectra with time-of-flight condition
		TH2I*	fSortX_Tof;	///< Spectra showing X vs. time-of-flight
		TH2I*	fSortY_Tof;	///< Spectra showing Y vs. time-of-flight
		TH2I*	fSortR_Tof;	///< Spectra showing radius vs. time-of-flight
		TH2I*	fSortR_Tof_ConPos;
		TH2I*	fSortR_Phi;	///< Spectra showing detector hit radius vs. angle
		
		/** \name Plots with differences between neighbouring particles */
		//@{
		TH1I*	fSortTofDiff;	///< Plot showing Tof difference
		TH2I*	fSortXdiffTofDiff;	///< Plot showing X difference vs. Tof difference
		TH2I*	fSortYdiffTofDiff;	///< Plot showing y difference vs. Tof difference
		//@}
		
		TGo4PolyCond*	fSortConPos;	///< Polygon conditions for the position
		TGo4WinCond*	fConRad;	///< Radius condition
		TGo4WinCond*	fSortConY;		///< Y-position condition
		
		TH1I*	fSortTofConPos;	///< Time-of-flight spectrum for sorted hits with position condition
		TH2I*	fSortDelayVsTofConPos;	///< Histogram for Delay vs. sorted time of flight with position condition
		TH2I*	fSortDelayVsTofConRad;	///< Histogram for Delay vs. sorted time of flight with radius condition
		
		TH2I*	fSortDelayVsX;	///< Histogram for Delay vs. sorted X
		TH2I*	fSortDelayVsY;	///< Histogram for Delay vs. sorted Y
		TH2I*	fSortDelayVsR;	///< Histogram for Delay vs. sorted R
		
		TH2I*	fSortDelayVsXConTof;
		TH2I*	fSortDelayVsYConTof;
		TH2I*	fSortDelayVsRConTof;
		TH2I*	fSortDelayVsXConTofConY;
		
		TH2I*	fSortXvsRealtimeConTof;	///< Histogram for sorted X vs. the real time of reading in the data
		
		std::vector<TH1I*>	fSortTofSepIndividual;
		TH1I*				fSortTofSepRemaining;
		
		std::vector<TRemiDetectorHit>	mDetectorHits;	///< Array of successfully sorted detector hits
		
// !!! Moved to ProcTof
//		Int_t mMbIndex;


// !!! Moved to ProcTof
//		// Minibunch conditions
//		TGo4WinCond*	fconMbLaserOn;
//		TGo4WinCond*	fconMbLaserOff;


		// Laser on
		// Histograms for sorted hits
		TH1I* 	fLonSortTof;	//!< Histogram for sorted times-of-flight 
		
		TH2I*	fLonSortXY;	///< Position spectra
		TH1I*	fLonSortX;	///< X coordinate spectra
		TH1I*	fLonSortY;	///< Y coordinate spectra
		TH1I*   fLonSortR;	///< Radius of detector hit spectra
		TH2I*	fLonSortXY_ct;	///< Position spectra with time-of-flight condition
		TH2I*	fLonSortX_Tof;	///< Spectra showing X vs. time-of-flight
		TH2I*	fLonSortY_Tof;	///< Spectra showing Y vs. time-of-flight
		TH2I*	fLonSortR_Tof;	///< Spectra showing radius vs. time-of-flight
		TH2I*	fLonSortR_Tof_ConPos;
		TH2I*	fLonSortR_Phi;	///< Spectra showing detector hit radius vs. angle
		
		/** \name Plots with differences between neighbouring particles */
		//@{
		TH1I*	fLonSortTofDiff;	///< Plot showing Tof difference
		TH2I*	fLonSortXdiffTofDiff;	///< Plot showing X difference vs. Tof difference
		TH2I*	fLonSortYdiffTofDiff;	///< Plot showing y difference vs. Tof difference
		//@}
		
		TGo4PolyCond*	fLonSortConPos;	///< Polygon conditions for the position
		TGo4WinCond*	fLonConRad;	///< Radius condition
		TGo4WinCond*	fLonSortConY;		///< Y-position condition
		
		TH1I*	fLonSortTofConPos;	///< Time-of-flight spectrum for sorted hits with position condition
		TH2I*	fLonSortDelayVsTofConPos;	///< Histogram for Delay vs. sorted time of flight with position condition
		TH2I*	fLonSortDelayVsTofConRad;	///< Histogram for Delay vs. sorted time of flight with radius condition
		
		TH2I*	fLonSortDelayVsX;	///< Histogram for Delay vs. sorted X
		TH2I*	fLonSortDelayVsY;	///< Histogram for Delay vs. sorted Y
		TH2I*	fLonSortDelayVsR;	///< Histogram for Delay vs. sorted R
		
		TH2I*	fLonSortDelayVsXConTof;
		TH2I*	fLonSortDelayVsYConTof;
		TH2I*	fLonSortDelayVsXConTofConY;
		
		TH2I*	fLonSortXvsRealtimeConTof;	///< Histogram for sorted X vs. the real time of reading in the data
		
		std::vector<TH1I*>	fLonSortTofSepIndividual;
		TH1I*				fLonSortTofSepRemaining;


		// Laser off
		// Histograms for sorted hits
		TH1I* 	fLoffSortTof;	//!< Histogram for sorted times-of-flight 
		
		TH2I*	fLoffSortXY;	///< Position spectra
		TH1I*	fLoffSortX;	///< X coordinate spectra
		TH1I*	fLoffSortY;	///< Y coordinate spectra
		TH1I*   fLoffSortR;	///< Radius of detector hit spectra
		TH2I*	fLoffSortXY_ct;	///< Position spectra with time-of-flight condition
		TH2I*	fLoffSortX_Tof;	///< Spectra showing X vs. time-of-flight
		TH2I*	fLoffSortY_Tof;	///< Spectra showing Y vs. time-of-flight
		TH2I*	fLoffSortR_Tof;	///< Spectra showing radius vs. time-of-flight
		TH2I*	fLoffSortR_Tof_ConPos;
		TH2I*	fLoffSortR_Phi;	///< Spectra showing detector hit radius vs. angle
		
		/** \name Plots with differences between neighbouring particles */
		//@{
		TH1I*	fLoffSortTofDiff;	///< Plot showing Tof difference
		TH2I*	fLoffSortXdiffTofDiff;	///< Plot showing X difference vs. Tof difference
		TH2I*	fLoffSortYdiffTofDiff;	///< Plot showing y difference vs. Tof difference
		//@}
		
		TGo4PolyCond*	fLoffSortConPos;	///< Polygon conditions for the position
		TGo4WinCond*	fLoffConRad;	///< Radius condition
		TGo4WinCond*	fLoffSortConY;		///< Y-position condition
		
		TH1I*	fLoffSortTofConPos;	///< Time-of-flight spectrum for sorted hits with position condition
		TH2I*	fLoffSortDelayVsTofConPos;	///< Histogram for Delay vs. sorted time of flight with position condition
		TH2I*	fLoffSortDelayVsTofConRad;	///< Histogram for Delay vs. sorted time of flight with radius condition
		
		TH2I*	fLoffSortDelayVsX;	///< Histogram for Delay vs. sorted X
		TH2I*	fLoffSortDelayVsY;	///< Histogram for Delay vs. sorted Y
		TH2I*	fLoffSortDelayVsR;	///< Histogram for Delay vs. sorted R
		
		TH2I*	fLoffSortDelayVsXConTof;
		TH2I*	fLoffSortDelayVsYConTof;
		TH2I*	fLoffSortDelayVsXConTofConY;
		
		TH2I*	fLoffSortXvsRealtimeConTof;	///< Histogram for sorted X vs. the real time of reading in the data
		
		std::vector<TH1I*>	fLoffSortTofSepIndividual;
		TH1I*				fLoffSortTofSepRemaining;


		// Laser off all
		// Histograms for sorted hits
		TH1I* 	fLoffAllSortTof;	//!< Histogram for sorted times-of-flight 
		
		TH2I*	fLoffAllSortXY;	///< Position spectra
		TH1I*	fLoffAllSortX;	///< X coordinate spectra
		TH1I*	fLoffAllSortY;	///< Y coordinate spectra
		TH1I*   fLoffAllSortR;	///< Radius of detector hit spectra
		TH2I*	fLoffAllSortXY_ct;	///< Position spectra with time-of-flight condition
		TH2I*	fLoffAllSortX_Tof;	///< Spectra showing X vs. time-of-flight
		TH2I*	fLoffAllSortY_Tof;	///< Spectra showing Y vs. time-of-flight
		TH2I*	fLoffAllSortR_Tof;	///< Spectra showing radius vs. time-of-flight
		TH2I*	fLoffAllSortR_Tof_ConPos;
		TH2I*	fLoffAllSortR_Phi;	///< Spectra showing detector hit radius vs. angle
		
		/** \name Plots with differences between neighbouring particles */
		//@{
		TH1I*	fLoffAllSortTofDiff;	///< Plot showing Tof difference
		TH2I*	fLoffAllSortXdiffTofDiff;	///< Plot showing X difference vs. Tof difference
		TH2I*	fLoffAllSortYdiffTofDiff;	///< Plot showing y difference vs. Tof difference
		//@}
		
		TGo4PolyCond*	fLoffAllSortConPos;	///< Polygon conditions for the position
		TGo4WinCond*	fLoffAllConRad;	///< Radius condition
		TGo4WinCond*	fLoffAllSortConY;		///< Y-position condition
		
		TH1I*	fLoffAllSortTofConPos;	///< Time-of-flight spectrum for sorted hits with position condition
		TH2I*	fLoffAllSortDelayVsTofConPos;	///< Histogram for Delay vs. sorted time of flight with position condition
		TH2I*	fLoffAllSortDelayVsTofConRad;	///< Histogram for Delay vs. sorted time of flight with radius condition
		
		TH2I*	fLoffAllSortDelayVsX;	///< Histogram for Delay vs. sorted X
		TH2I*	fLoffAllSortDelayVsY;	///< Histogram for Delay vs. sorted Y
		TH2I*	fLoffAllSortDelayVsR;	///< Histogram for Delay vs. sorted R
		
		TH2I*	fLoffAllSortDelayVsXConTof;
		TH2I*	fLoffAllSortDelayVsYConTof;
		TH2I*	fLoffAllSortDelayVsXConTofConY;
		
		TH2I*	fLoffAllSortXvsRealtimeConTof;	///< Histogram for sorted X vs. the real time of reading in the data
		
		std::vector<TH1I*>	fLoffAllSortTofSepIndividual;
		TH1I*				fLoffAllSortTofSepRemaining;


		TString mDetType;
		
	ClassDef(TRemiUnpackProcPos, 1);
};

#endif // GUARD_TREMI_UNPACK_PROC_POS_H
