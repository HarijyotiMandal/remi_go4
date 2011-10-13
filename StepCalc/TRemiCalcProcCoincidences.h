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
		
		void Clear();
		
		void FindCoincidences (std::vector<TRemiCoincidence> &Coincidences, std::vector<TRemiParticle> &Particles);
		
		void FillCoincidenceHistograms(std::vector<TRemiCoincidence> &Coincidences);
		
		void StartIterator (std::vector<TRemiCoincidence>::iterator Begin, std::vector<TRemiCoincidence>::iterator End);
		Bool_t GetNextCoincidence(TRemiCoincidence* &Coincidence);
		
		TString	GetLongName()	{ return mLongName; }
		TString GetShortName()	{ return mShortName; }
		
		std::vector<TRemiCoincidence*> &	GetFoundCoincidences()	{ return mFoundCoincidences; }
		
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
		TH1I*	fHistKer;	///< Histogram for total kinetic energy release
		//@}
		
		/** \name Spectra and pictures showing momentum sums vs. individual momentum components */
		//@{
		std::vector<TH2I*>	fHistPxSumVsPx;	///< Spectra showing spectra of the X momentum sum vs. X momentum components
		TGo4Picture*	fPicPxSum;	///< Picture showing spectra of the X momentum sum vs. X momentum components of the particles
		std::vector<TH2I*>	fHistPxVsOther;	///< Spectra showing the X momentum of one particle vs the sum of other particles in the coincidence
		TGo4Picture*	fPicPxVsOther;	///< Picture showing the spectra of X momenta vs. some of other X momenta
		std::vector<TGo4Picture*>	fPicPartSumX;	///< Picture showing X momentum sum related information for each particle
		std::vector<TH2I*>	fHistPySumVsPy;	/// Spectra showing spectra of the Y momentum sum vs. Y momentum components
		TGo4Picture*	fPicPySum;	///< Picture showing spectra of the Y momentum sum vs. Y momentum components of the particles
		std::vector<TH2I*>	fHistPyVsOther;	///< Spectra showing the Y momentum of one particle vs the sum of other particles in the coincidence
		TGo4Picture*	fPicPyVsOther;	///< Picture showing the spectra of Y momenta vs. some of other Y momenta
		std::vector<TGo4Picture*>	fPicPartSumY;	///< Picture showing y momentum sum related information for each particle
		std::vector<TH2I*>	fHistPzSumVsPz;	/// Spectra showing spectra of the Z momentum sum vs. Z momentum components
		TGo4Picture*	fPicPzSum;	///< Picture showing spectra of the Z momentum sum vs. Z momentum components of the particles
		std::vector<TH2I*>	fHistPzVsOther;	///< Spectra showing the Z momentum of one particle vs the sum of other particles in the coincidence
		TGo4Picture*	fPicPzVsOther;	///< Picture showing the spectra of Z momenta vs. some of other Z momenta
		std::vector<TGo4Picture*>	fPicPartSumZ;	///< Picture showing Z momentum sum related information for each particle
		//@}
		
		/** \name Spectra and pictures showing momenta of individual particles with coincidence condition */
		//@{
		std::vector<TH1I*>	fHistPx;	///< Spectra for X momentum of each particle
		std::vector<TH1I*>	fHistPy;	///< Spectra for Y momentum of each particle
		std::vector<TH1I*>	fHistPz;	///< Spectra for Z momentum of each particle
		std::vector<TH2I*>	fHistPxy;	///< Spectra showing XY-plane momentum projection
		std::vector<TH2I*>	fHistPxz;	///< Spectra showing XZ-plane momentum projection
		std::vector<TH2I*>	fHistPyz;	///< Spectra showing YZ-plane momentum projection
		std::vector<TGo4Picture*>	fPicPartMom;	///< Combines all momentum spectra for one particle
		std::vector<TH1I*>	fHistEnergy;	///< Spectra for the individual particle's energy
		std::vector<TH1I*>	fHistPhi;	///< Spectra for the azimuthal angle of each particle
		std::vector<TH1I*>	fHistTheta;	///< Spectra for the polar angle of each particle
		std::vector<TH2I*>	fHistShperical;	///< Spectra for the solid angle distribution of each particle
		//@}
		
		TH1I*	fHistNumCoincidences;	///< Spectrum showing No. of coincidences per event
		
		TRemiPxyz	mMomentumSum;	///< 3D Vector used for the momentum sum
		
		Bool_t mHaveSameSpecies;	///< Flag if this coincidence contains a species more than once
		
		std::vector< std::vector<TRemiParticle>::iterator >	fPartIts;	///< Vector of particle iterators used in the coincidence finder
		
		/** \name Used for the coincidence iterator */
		//@{
		std::vector<TRemiCoincidence>::iterator	fCoinIt;	///< Iterator used to go through the vector of coincidences
		std::vector<TRemiCoincidence>::iterator	fCoinEnd;	///< End of iterator used to go through the vector of coincidences
		Bool_t mIsBegin;	///< Flag if we are at the begin of the vector
		//@}
		
		std::vector<TRemiCoincidence*>	mFoundCoincidences;	///< Vector of pointers to the coincidences found by this handler
		
		ClassDef(TRemiCalcProcCoincidences, 1);
};

#endif // TREMICALCPROCCOINCIDENCES_H
