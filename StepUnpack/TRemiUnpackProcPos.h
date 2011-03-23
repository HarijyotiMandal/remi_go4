//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the base class for all position-calculating classes
//----------------------------------------------------------------

#ifndef TREMIUNPACKPROCPOS_H
#define TREMIUNPACKPROCPOS_H

#include "TRemiUnpackProcTof.h"
#include "../Core/Point/TRemiXY.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4PolyCond.h"

#include <vector>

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
		
		void FillPosHistograms() const;
		
		void GetPosition(std::vector<TRemiXY> &Position) const;
		void GetCondPos(std::vector<Bool_t> &CondPos) const;
	
	protected:
		std::vector<TRemiXY> mPos; ///< Object to store X and Y positions 
		Bool_t mIsHole; ///< Detector has hole or not 
		
		std::vector<TH2I*>	fXY;	///< Position spectra
		std::vector<TH1I*>	fX;	///< X coordinate spectra
		std::vector<TH1I*>	fY;	///< Y coordinate spectra
		std::vector<TH2I*>	fXY_ct;	///< Position spectra with time-of-flight condition
		std::vector<TH2I*>	fX_Tof;	///< Spectra showing X vs. time-of-flight
		std::vector<TH2I*>	fY_Tof;	///< Spectra showing Y vs. time-of-flight
		
		std::vector<TH2I*>	fDxDt;	///< Histogram to show time difference of adjacent hits vs. their X-coordinate difference
		std::vector<TH2I*>	fDyDt;	///< Histogram to show time difference of adjacent hits vs. their Y-coordinate difference
		
		// Histograms including all hits
		TH2I*	fAllXY;	///< Position spectra
		TH1I*	fAllX;	///< X coordinate spectra
		TH1I*	fAllY;	///< Y coordinate spectra
		TH2I*	fAllXY_ct;	///< Position spectra with time-of-flight condition
		TH2I*	fAllX_Tof;	///< Spectra showing X vs. time-of-flight
		TH2I*	fAllY_Tof;	///< Spectra showing Y vs. time-of-flight
		
		TH2I*	fAllDxDt;	///< Histogram to show time difference of adjacent hits vs. their X-coordinate difference
		TH2I*	fAllDyDt;	///< Histogram to show time difference of adjacent hits vs. their Y-coordinate difference
		
		std::vector<TGo4PolyCond*>	fcon_pos;	///< Polygon conditions for the position
		TGo4PolyCond*	fAllcon_pos;	///< Polygon conditions for the position
		
		ClassDef(TRemiUnpackProcPos, 1);
};

#endif
