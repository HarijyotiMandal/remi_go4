//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class to process a coincidence channel
//----------------------------------------------------------------

#ifndef TREMICALCPROCCOINCIDENCES_H
#define TREMICALCPROCCOINCIDENCES_H

#include "../Core/Point/TRemiCoincidence.h"
#include "../Core/Point/TRemiParticle.h"
#include "../Core/Point/TRemiPxyz.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "../Core/Extern/ConfigFile.h"

#include "TGo4Picture.h"
#include "TGo4WinCond.h"

#include "TH1.h"
#include "TH2.h"
#include "TString.h"
#include "Rtypes.h"

#include <vector>

class TRemiCalcProcCoincidences : public TRemiIncludeFunctions
{
	public :
		TRemiCalcProcCoincidences();
		TRemiCalcProcCoincidences(ConfigFile* CalcConf, TString Particle, Short_t Index=0);
		
		virtual ~TRemiCalcProcCoincidences() {}
		
		void FindCoincidences (std::vector<TRemiCoincidence> &Coincidences, std::vector<TRemiParticle> &Particles);
		
		void FillCoincidenceHistograms(std::vector<TRemiCoincidence> &Coincidences);
		
	private :
		Bool_t GetNextParticle (std::vector< std::vector<TRemiParticle>::iterator > &PartIts, const vector< TRemiParticle >::iterator Start, const vector<TRemiParticle>::iterator Finish, UInt_t Level);
		Bool_t CheckUnique(std::vector< std::vector<TRemiParticle>::iterator > &PartIts, UInt_t Level);
		
		/** \name General properties */
		//@{
		TString	mShortName;	///< Short name identifying this channel
		TString	mLongName;	///< Long name (description) of this channel
		UInt_t	mIdentifier;	///< Hash code identifying this channel
		//@}
		
		/** \name Properties of the constituent particles */
		//@{
		UInt_t	mNumParticles;	///< Number of particles in this coincidence channel
		std::vector<TString>	mParticleNames;	///< Short names of the different species in this channel
		std::vector<UInt_t>	mParticleIdentifiers;	///< Hash codes of the species' short names
		//@}
		
		/** \name Momentum sum conditions */
		//@{
		TGo4WinCond*	fConPxSum;	///< X Momentum sum condition
		TGo4WinCond*	fConPySum;	///< Y Momentum sum condition
		TGo4WinCond*	fConPzSum;	///< Z Momentum sum condition
		//@}
		
		/** \name Spectra and picture showing momentum sums */
		//@{
		TH1I*	fHistPzSum;	///< Histogram for longitudinal momentum sum
		TH1I*	fHistPxSum;	///< Histogram for x-momentum sum
		TH1I*	fHistPySum;	///< Histogram for y-momentum sum
		TGo4Picture*	fPicSums;	///< Picture showing the three momentum sums
		//@}
		
		/** \name Spectra and pictures showing momentum sums vs. individual momentum components */
		//@{
		std::vector<TH2I*>	fHistPxSumVsPx;	/// Spectra showing spectra of the X momentum sum vs. X momentum components
		TGo4Picture*	fPicPxSum;	///< Picture showing spectra of the X momentum sum vs. X momentum components of the particles
		std::vector<TH2I*>	fHistPySumVsPy;	/// Spectra showing spectra of the Y momentum sum vs. Y momentum components
		TGo4Picture*	fPicPySum;	///< Picture showing spectra of the Y momentum sum vs. Y momentum components of the particles
		std::vector<TH2I*>	fHistPzSumVsPz;	/// Spectra showing spectra of the Z momentum sum vs. Z momentum components
		TGo4Picture*	fPicPzSum;	///< Picture showing spectra of the Z momentum sum vs. Z momentum components of the particles
		//@}
		
		TRemiPxyz	mMomentumSum;	///< 3D Vector used for the momentum sum
			
		
		ClassDef(TRemiCalcProcCoincidences, 1);
};

#endif // TREMICALCPROCCOINCIDENCES_H
