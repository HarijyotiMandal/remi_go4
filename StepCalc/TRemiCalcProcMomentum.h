//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the header of the actual momentum calculation class
//----------------------------------------------------------------
#ifndef TREMIANLMOMENTUM_H
#define TREMIANLMOMENTUM_H

#include "../Core/TRemiIncludeFunctions.h"
#include "../Core/Point/TRemiParticle.h"

#include "TString.h"

#include <vector>

class TRemiMomentumParameter;
class TRemiDetectorHit;

class ConfigFile;

class TGo4WinCond;
class TGo4PolyCond;

class TH1I;
class TH2I;


/**
 * \brief Main class to calculate a particle's momentum
*/
class TRemiCalcProcMomentum : protected TRemiIncludeFunctions
{
	public:
		TRemiCalcProcMomentum(ConfigFile *CalcConf, TString Particle, Short_t Index=0, TH1I* HistTof=0);
		TRemiCalcProcMomentum();
		virtual ~TRemiCalcProcMomentum();
		
		void	Clear();
		void	CalculateMomentum (std::vector<TRemiParticle> &Particles, std::vector<TRemiDetectorHit> &Hits);
		void	FillMomentumHistograms ();
		void	FillMomentumHistograms2 (Float_t CEP, Int_t counter);
		
		TRemiMomentumParameter*	GetParameter ()	{ return fParaMom; }	///< Returns Parameter object of momentum calculator
		
		TString	GetShortName() const	{ return mShortName; }	///< Returns short name of this particle used for object names
		TString	GetLongName() const	{ return mLongName; }	///< Returns long name of this particle used for object description
		UInt_t	GetIdentifier() const	{ return mIdentifier; }	///< Returns numerical identifier of this particle
		Double_t	GetMassAu() const	{ return mMass/mEMASS; } ///< Returns the mass of the associated particle in atomic units
		
		std::vector<TRemiParticle*> &	GetCalculatedParticles()	{ return mCalculatedParticles; }	///< Returns reference to vector of pointers to recently calculated particles
		TH2I*	fRad_alpha;	///< Histogram visualising moved portion of cyclotron trajectory
		TH1I*	fPlong;	///< Histograms for longitudinal momentum
		TRemiMomentumParameter*	fParaMom;	///< Parameter for momentum calibration and calculation
		TH2I*	fX_Tof;		///< X Position VS tof check histogram with applied Tof condition		
		TH2I*	fY_Tof;		///< Y Position VS tof check histogram with applied Tof condition
		
	protected:
			
		TH2I*	fPlongPtrans;	///< Histograms to show transverse vs. longitudinal momentum
		TH2I*	ftofPtrans;	///< Histograms to show transverse vs. tof
		TH2I*	fPxy;	///< Histograms to show XY momentum
		TH1I*	fEnergy;	///< Histogram to show energy
		TH2I*   fEnergyPlong; ///< Histograms to show energy vs. longitudinal momentum 
		TH2I*   fEnergyPx; ///< Histograms to show energy vs. x momentum
		TH2I*   fEnergyPy; ///< Histograms to show energy vs. y momentum  
		TH2I*   fEnergyPhi; ///< Histograms to show energy vs. momentum azimuthal angle
		TH2I*   fEnergyTheta; ///< Histograms to show energy vs. momentum polar angle
		TH2I*   fEnergyCosTheta; ///< Histograms to show energy vs. cosine of momentum polar angle
		TH2I*   fPtotalPlong; ///< Histograms to show total vs. longitudinal momentum 
		TH2I*   fPtotalPx; ///< Histograms to show total vs. x momentum
		TH2I*   fPtotalPy; ///< Histograms to show total vs. y momentum  
		
		TH1I*	fAnglePolarization;	///< Histogram over the angle between the current momentum and the polarization axis
		
		TH1I*	fNewtonI;	///< Histograms to save number of Newton iterations
		TH1I*	fRadius;	///< Histogram showing radius of particle on detector (after shifting and scaling)
		TH2I*	fXY_shifted;	///< Position check histogram with applied shifting and scaling
	
		TH2I*	frad_Tof;	///< radius VS tof check histogram with applied Tof condition	
		TH2I*	fXY_ConTof;	///< Position check histogram with applied Tof condition
		TH1I*	fNumParticles;	///< Sepctrum for number of particles of this species
		TH2I*   fX_TOF;       ///< Histogram X position vs. TOF to check LinCor of electron wiggles in X direction
		TH2I*   fY_TOF;       ///< Histogram Y position vs. TOF to check LinCor of electron wiggles in Y direction
		
		TH1I*   fHistTheta;    ///< Theta of all detected particles
		TH2I*	fHist3Dmom;    ///< Histogram of Ptrans vs Plong for all electrons

//----------------------------------------------------------step 6----------------------------------------------
//declare the histoz and give them a name-----------------------------------------------------------------------
		TH1I*	fHistPx;
		TH1I*	fHistPy;
		TH1I*	fHistPz;

		TH2I*	fHistPxy;
		TH2I*	fHistPxz;
		TH2I*	fHistPyz;

		TH1I*	fHistPhi;
		
//-------------------------------------------------BW_20140521----------------------------------------------------------------------
//-----------------------------creating a PtransPlong along polarization direction--------------------------------------------------

		TH2I*	fPlongPtransPol;	///< Histograms to show transverse vs. longitudinal momentum in Polarization frame
		TH1I*   fHistThetaPol;    	///< Theta of all detected particles in polarization frame
//----------------------------------------------------------------------------------------------------------------------------------		

		TGo4WinCond*	fConTof;	///< Time-of-flight selection for this species
		TGo4PolyCond*	fConPos;	///< Position selection for this species
		
		TGo4WinCond*	fConRad;	///< Radius selection for centering plots
		
		TGo4WinCond*	fConAnglePol;	///< Condition for the angle with the polarization axis
		TGo4WinCond*	fConEnergy;   ///< Condition on the particle's energy, mainly useful to define different "kinds" of electrons
		
		TH2I*	fXY_ConRad;	///< XY position with radius condition
		TH2I*	fXY_centering;	///< XY position with radius condition for centering

		TString	mShortName;	///< Short name to identify particle in internal object namespace
		TString	mLongName;	///< Long name to identify particle in object descriptions
		UInt_t	mIdentifier;	///< Identifier for current species. Identical to the Hash-code of mShortName
		Double_t	mMassMultiplier;	///< Multiplier for the mass of all species in a group. Is normally 1 for electrons and 1822.89 for ions
		
		TRemiParticle	mNewParticle;	///< Temporary particle object used for new calculation
		
		// Constants for this particle
		TString	specy;	///< Name to identify particle for calculation of momentum
		Double_t mCharge;	///< Charge value in SI
		Double_t plotcoeff;	///< Coefficient for the plot of the long plot 
		Double_t mAbsCharge;	///< Absolute charge value in SI
		Double_t mMass;	///< Mass value in SI
		Int_t mAccelDirection;	///< Acceleration direction
		
	// Constants for all momentum calculators
		static const Double_t	mEMASS = 9.10938215e-31;	///< Electron rest mass
		static const Double_t	mECHARGE = 1.602176487e-19;	///< Elementary charge
		static const Double_t	mAUP = 1.99285179e-24;	///< Momentum conversion a.u. into SI
		static const Double_t	mNANO = 1e-9;	///< Alias for 1e-9
		static const Double_t	mMILLI = 1e-3;	///< Alias for 1e-3
		static const Double_t	mGS2T = 1e-4;	///< Alias for conversion Gauss to Tesla (1e-4)

		
		FILE * pFile; // write data in an external file

		
		std::vector<TRemiParticle*>	mCalculatedParticles;	///< vector with pointers to the recently calculated particles
		
		TRemiPxyz	mPolarizationAxis;	///< Polarization vector
	
	ClassDef(TRemiCalcProcMomentum, 1);
};


#endif
