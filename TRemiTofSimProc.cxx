//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main processing file for the ExtractMBS step
//----------------------------------------------------------------
#include "TRemiTofSimProc.h"

#include "TMath.h"
#include "TClass.h"


/**
 * \brief Default constructor. Not usable!
 */
TRemiTofSimProc::TRemiTofSimProc ()
: TGo4EventProcessor()
{
}

/**
 * \brief Constructor to be used
 */
TRemiTofSimProc::TRemiTofSimProc(const char* name)
: TGo4EventProcessor(name), TRemiIncludeFunctions("cTofSim.conf")
{
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	mNumSingle = fConfigFile->read("num_single", 1);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	TString folder = "";
	fHistTof = MakeH1<TH1I>("Tof", "Time of flight", "tof_bins", "tof_min", "tof_max", folder, "Tof [ns]");
	fHistXtof = MakeH2<TH2I>("XvsTof", "X vs time of flight", "tof_bins_coarse", "tof_min", "tof_max", "xy_bins", "xy_min", "xy_max", folder, "Tof [ns]", "X [mm]");
	fHistYtof = MakeH2<TH2I>("YvsTof", "Y vs time of flight", "tof_bins_coarse", "tof_min", "tof_max", "xy_bins", "xy_min", "xy_max", folder, "Tof [ns]", "Y [mm]");
	fHistXY = MakeH2<TH2I>("XY", "XY detector position", "xy_bins", "xy_min", "xy_max", "xy_bins", "xy_min", "xy_max", folder, "X [mm]", "Y [mm]");
	
	//-------------------//
	// Create parameters //
	//-------------------//
	
	fParaSpect = MakeParam<TRemiSpectParameter>("Par Spectrometer");
	
	//----------------------//
	// Create other objects //
	//----------------------//
	
	TString paraname, basefolder;
	
	// Everything for single ions
	basefolder = "single/";
	fSinglePara = std::vector<TRemiSingleParameter*> (mNumSingle);
	fSingleParaIon = std::vector<TRemiIonParameter*> (mNumSingle);
	for (Long_t i = 0; i<mNumSingle; i++)
	{
		folder = basefolder + i;
		paraname = "Par single "; paraname += i;
		fSinglePara[i] = MakeParam<TRemiSingleParameter>(paraname, folder);
		paraname += " ion";
		fSingleParaIon[i] = MakeParam<TRemiIonParameter>(paraname, folder);
	}
	
	
	gROOT->ProcessLine(".x conpar_online.C()");
}

/**
 * \brief Destructor
 */
TRemiTofSimProc::~TRemiTofSimProc ()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiTofSimProc::CheckEventClass(TClass* ul)
{
	return ul->InheritsFrom(TRemiExtractEvent::Class());
}


/**
 * \brief Main processing function: Simulate Time-of-flights
 *
 */
Bool_t TRemiTofSimProc::BuildEvent(TGo4EventElement* dest)
{

	fInput = dynamic_cast<TGo4MbsEvent*> (GetInputEvent());
	
	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	
	SimulateSingle();
	
	return 1;
}

/** \brief Converts a simulated momentum into time-of-flight and position
*/
void TRemiTofSimProc::SimulateParticle(TRemiDetectorHit& Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaIon)
{
	double mass = ParaIon->Mass * 1.66e-27;
	double charge = ParaIon->Charge * 1.6e-19;
	double momZ = Momentum.Z() * 1.995e-24;
	
	// Time-of-flight
	Hit.SetTof(mass * ( 2 * fParaSpect->AccelLength * .01 / ( TMath::Sqrt( momZ*momZ + 2 * mass * charge * fParaSpect->Voltage ) + momZ ) + fParaSpect->DriftLength * .01 / TMath::Sqrt( Momentum.Z()*Momentum.Z() + 2 * mass * charge * fParaSpect->Voltage ) ) / 1e-9 );
	
	// Position
	// Use approximation of no B field first!
	double radius = Momentum.Rho()* 1.995e-24 / mass * Hit.GetTof() * 1e-6;
	Hit.SetXY(radius * TMath::Cos(Momentum.Phi()), radius * TMath::Sin(Momentum.Phi()));
}

/** \brief Fills spectra for a single hit */
void TRemiTofSimProc::FillSpectra(TRemiDetectorHit Hit)
{
	fHistTof->Fill(Hit.Tof());
	fHistXtof->Fill(Hit.Tof(), Hit.X());
	fHistYtof->Fill(Hit.Tof(), Hit.Y());
	fHistXY->Fill(Hit.X(), Hit.Y());
}


/** \brief Performs a simulation on single (atomic) ions */
void TRemiTofSimProc::SimulateSingle()
{
	double momZ;
	for (Int_t i=0; i<mNumSingle; i++)
	{
		if (fRandom.Rndm() < fSinglePara[i]->RelativeIntensity)
		{
			momZ = fRandom.Gaus(0, TMath::Sqrt(fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass));
			mTempMomentum.SetXYZ(0.,0.,momZ);
			SimulateParticle(mTempHit, mTempMomentum, fSingleParaIon[i]);
			
			// Fill spectra
			FillSpectra(mTempHit);
			
		}
	}
}


