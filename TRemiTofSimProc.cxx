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
	double momZ = Momentum.Z();
	double accelTime;
	double driftTime;

	// Time-of-flight
	// Time in acceleration length (t = ( - p_z + sqrt(p_z^2 + 2 * mass * charge * Volt. * length) ) / ( Volt. * charge)  ) in ns.
	accelTime = ( (-momZ + TMath::Sqrt( momZ*momZ + 2 * mass * charge * fParaSpect->Voltage * fParaSpect->AccelLength * .01) ) / ( charge * fParaSpect->Voltage )  )/ 1e-9; 

	//Time in drift length (t = length / a * t_accel + length / v_init) in ns.
	driftTime = fParaSpect->DriftLength * ( 1 / (charge * fParaSpect->Voltage / mass * accelTime) + 1/( momZ / mass ) )/ 1e-9;
	
	//Total time in ns:
	Hit.SetTof(accelTime + driftTime);
	
	// Position
	// Use approximation of no B field first!
	// Not sure about the unit here!
	Hit.SetXY(Momentum.X() / mass * Hit.GetTof() * 1e-6, Momentum.Y() / mass * Hit.GetTof() * 1e-6); 
}

/** \brief Fills spectra for a single hit */
void TRemiTofSimProc::FillSpectra(TRemiDetectorHit Hit)
{
	fHistTof->Fill(Hit.Tof());
	fHistXtof->Fill(Hit.Tof(), Hit.X());
	fHistYtof->Fill(Hit.Tof(), Hit.Y());
	fHistXY->Fill(Hit.X(), Hit.Y());
}

double CalculateAnisotropy(double beta)
{
	
	TF1 *f1 = new TF1("f1",Form("0.5+%f*(cos(x)*cos(x)-0.5)", beta),0,TMath::Pi());
	double r = f1->GetRandom();
	return r;
}

/** \brief Performs a simulation on single (atomic) ions */
void TRemiTofSimProc::SimulateSingle()
{
	double momTempX; double momAnisoX;
	double momTempY; double momAnisoY;
	double momTempZ; double momAnisoZ;
	double theta; 	double phi;

	for (Int_t i=0; i<mNumSingle; i++)
	{
		if (fRandom.Rndm() < fSinglePara[i]->RelativeIntensity)
		{
			//Calculate thermal momentum
			momTempX = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * 1.66e-27));
			momTempY = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * 1.66e-27));
			momTempZ = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * 1.66e-27));
			mTempMomentum.SetXYZ(momTempX,momTempY,momTempZ);

			//Calculate ionization momentum 
			theta = CalculateAnisotropy(fSinglePara[i]->Beta);
			phi = TMath::Pi()-fRandom.Rndm()*2*TMath::Pi();
			momAnisoX = fSinglePara[i]->Momentum * 1.995e-24 * TMath::Sin(theta) * TMath::Cos(phi);
			momAnisoY = fSinglePara[i]->Momentum * 1.995e-24 * TMath::Sin(theta) * TMath::Sin(phi);
			momAnisoZ = fSinglePara[i]->Momentum * 1.995e-24 * TMath::Cos(theta);
			mAnisotropMomentum.SetXYZ(momAnisoX,momAnisoY,momAnisoZ);
			mMomentum.SetXYZ(momAnisoX+momTempX,momAnisoY+ momTempY,momAnisoZ+momTempZ);
			

			SimulateParticle(mTempHit, mMomentum, fSingleParaIon[i]);
			
			// Fill spectra
			FillSpectra(mTempHit);
			
		}
	}
}


