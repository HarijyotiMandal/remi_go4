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
	mNumDouble = fConfigFile->read("num_double", 1);
	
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
	fParaBeam = MakeParam<TRemiBeamParameter>("Par Beam");
	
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
	

	// Everything for double ions
	basefolder = "double/";
	fDoublePara = std::vector<TRemiDoubleParameter*> (mNumDouble);
	fDoubleParaIonA = std::vector<TRemiIonParameter*> (mNumDouble);
	fDoubleParaIonB = std::vector<TRemiIonParameter*> (mNumDouble);
	for (Long_t i = 0; i<mNumDouble; i++)
	{
		folder = basefolder + i;
		paraname = "Par double "; paraname += i;
		fDoublePara[i] = MakeParam<TRemiDoubleParameter>(paraname, folder);
		paraname += " ionA";
		fDoubleParaIonA[i] = MakeParam<TRemiIonParameter>(paraname, folder);
		paraname = "Par double "; paraname += i;
		paraname += " ionB";
		fDoubleParaIonB[i] = MakeParam<TRemiIonParameter>(paraname, folder);
	}

	//---------------------------------------------//
	// Probability distribution for beta-parameter //
	//---------------------------------------------//

	f1 = new TF1("f1","0.5+[0]*(cos(x)*cos(x)-0.5)",0,TMath::Pi()/2.0);
	f1->SetParameter(0,1.0);
	f1->SetNpx(10);

	//Pictures are not redrawn when something changes!
	//f2 = new TF1("f2","sin(x)/x",0,10);
	TGo4Picture* pic = MakePicture("pic1","picture title");
	TGraph* graph2 = MakeGraph("graph2","graphTitle1", f1);	
	AddGraphToPicture(graph2, pic);
	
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
	SimulateDouble();
	
	// Testing
	TRemiXY test (fRandom.Rndm()-.4, fRandom.Rndm()-.6);
	FillTo1DHist(test.Phi(), "PhiTest", "Phi of Test", 360,0,360);
	
	return 1;
}

/** \brief Converts a simulated momentum into time-of-flight and position
*/
void TRemiTofSimProc::SimulateParticle(TRemiDetectorHit& Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaIon)
{
	double mass = ParaIon->Mass * 1.66e-27;
	double charge = ParaIon->Charge * 1.6e-19;
	double momZ = Momentum.Z();
	double time;

	// Time-of-flight
	time = mass * ( 2. * fParaSpect->AccelLength * 0.01 / ( momZ + TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage ) ) + fParaSpect->DriftLength / ( TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage ) ) ) / 1.0e-9;

	//Total time in ns:
	Hit.SetTof(time);
	
	// Position
	// Use approximation of no B field first!
	// Not sure about the unit here!
	Hit.SetXY(Momentum.X() / mass * Hit.GetTof() * 1.0e-6, Momentum.Y() / mass * Hit.GetTof() * 1.0e-6); 
}

/** \brief Fills spectra for a single hit */
void TRemiTofSimProc::FillSpectra(TRemiDetectorHit Hit)
{
	fHistTof->Fill(Hit.Tof());
	fHistXtof->Fill(Hit.Tof(), Hit.X());
	fHistYtof->Fill(Hit.Tof(), Hit.Y());
	fHistXY->Fill(Hit.X(), Hit.Y());
}

double CalculateAnisotropy(float beta, float mBeta, TF1 *f1, float mRand1, float mRand2)
{
		float r = 0;
	if(mBeta != beta)
	{
		if(beta != 0)
		{
			f1->SetParameter(0,beta);
			r = f1->GetRandom();	
			mBeta = beta;
		}
		else
		{
			r = mRand2*TMath::Pi()/2.0;
		}
				
	}
	
	if(mRand1 > 0.5)
	{
		r = TMath::Pi() - r;
	}
	return r;
}

/** \brief Performs a simulation on single (atomic) ions */
void TRemiTofSimProc::SimulateSingle()
{
	double momTempX; double momAnisoX; double momBeamX;
	double momTempY; double momAnisoY; double momBeamY;
	double momTempZ; double momAnisoZ; double momBeamZ;
					   double momBeam;
	double mtheta; 	double mphi;
	double mBeta[mNumSingle]; double mRand1; double mRand2;

	for (Int_t i=0; i<mNumSingle; i++)
	{
		if (fRandom.Rndm() < fSinglePara[i]->RelativeIntensity)
		{
			//Calculate atomic beam velocity
			momBeam = fParaBeam->Velocity * fSingleParaIon[i]->Mass * 1.66e-27;
			mtheta = fParaBeam->Theta*TMath::Pi()/180.;
			mphi = fParaBeam->Phi*TMath::Pi()/180.;
			momBeamX= momBeam * TMath::Sin(mtheta) * TMath::Cos(mphi);
			momBeamY= momBeam * TMath::Sin(mtheta) * TMath::Sin(mphi);
			momBeamZ= momBeam * TMath::Cos(mtheta);
				

			//Calculate thermal momentum
			momTempX = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * 1.66e-27));
			momTempY = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * 1.66e-27));
			momTempZ = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * 1.66e-27));
			mTempMomentum.SetXYZ(momTempX,momTempY,momTempZ);

			//Calculate ionization momentum 
			if(fSinglePara[i]->Momentum != 0) //creating a Vector with length=0 results in overflow
			{
				mRand1 = fRandom.Rndm();
				mRand2 = fRandom.Rndm();
				mtheta = CalculateAnisotropy(fSinglePara[i]->Beta, mBeta[i], f1, mRand1, mRand2);
				mphi = TMath::Pi()-fRandom.Rndm()*2.*TMath::Pi();
				momAnisoX = fSinglePara[i]->Momentum * 1.992851e-24 * TMath::Sin(mtheta) * TMath::Cos(mphi);
				momAnisoY = fSinglePara[i]->Momentum * 1.992851e-24 * TMath::Sin(mtheta) * TMath::Sin(mphi);
				momAnisoZ = fSinglePara[i]->Momentum * 1.992851e-24 * TMath::Cos(mtheta);
				mAnisotropMomentum.SetXYZ(momAnisoX,momAnisoY,momAnisoZ); 
				mAnisotropMomentum.RotateY(-fSinglePara[i]->Theta);
				mAnisotropMomentum.RotateZ(-fSinglePara[i]->Phi);
				momAnisoX = mAnisotropMomentum.X();
				momAnisoY = mAnisotropMomentum.Y();
				momAnisoZ = mAnisotropMomentum.Z();
			}
			else	//no need to calculate anisotropy in this case
			{
				momAnisoX = 0.;
				momAnisoY = 0.;
				momAnisoZ = 0.;
			}
			
			//Total Momentum 
			mMomentum.SetXYZ(momBeamX + momAnisoX + momTempX, momBeamY + momAnisoY + momTempY, momBeamZ + momAnisoZ + momTempZ);
			
			SimulateParticle(mTempHit, mMomentum, fSingleParaIon[i]);
			
			// Fill spectra
			FillSpectra(mTempHit);	
		}
	}
}

/** \brief Performs a simulation on a pair of ions */
void TRemiTofSimProc::SimulateDouble()
{
	double momTempX; double momBeamX; double momCoulombX; 
	double momTempY; double momBeamY; double momCoulombY; 
	double momTempZ; double momBeamZ; double momCoulombZ;
			 double momBeam;  double momCoulomb;
	
	double mtheta; 	double mphi;
	double mBeta[mNumDouble]; double mRand1; double mRand2;
	double mTotalMass[mNumDouble];

	for (Int_t i=0; i<mNumDouble; i++)
	{
		if (fRandom.Rndm() < fDoublePara[i]->RelativeIntensity)
		{
			mTotalMass[i] = fDoubleParaIonA[i]->Mass + fDoubleParaIonB[i]->Mass;
			//Calculate atomic beam velocity
			momBeam = fParaBeam->Velocity * ( mTotalMass[i] ) * 1.66e-27;
			mtheta = fParaBeam->Theta*TMath::Pi()/180.;
			mphi = fParaBeam->Phi*TMath::Pi()/180.;
			momBeamX= momBeam * TMath::Sin(mtheta) * TMath::Cos(mphi);
			momBeamY= momBeam * TMath::Sin(mtheta) * TMath::Sin(mphi);
			momBeamZ= momBeam * TMath::Cos(mtheta);

			//Calculate thermal momentum
			momTempX = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fDoublePara[i]->Temperature * mTotalMass[i] * 1.66e-27));
			momTempY = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fDoublePara[i]->Temperature * mTotalMass[i] * 1.66e-27));
			momTempZ = fRandom.Gaus(0, TMath::Sqrt(TMath::K() * fDoublePara[i]->Temperature * mTotalMass[i] * 1.66e-27));
			mTempMomentum.SetXYZ(momTempX,momTempY,momTempZ);

 			//Calculate coulomb explosion momentum 
			if(fDoublePara[i]->Distance != 0) //Distance = 0 is interpreted as infinite (!) distance!
			{
				
				mRand1 = fRandom.Rndm();
				mRand2= fRandom.Rndm();
				mtheta = CalculateAnisotropy(fDoublePara[i]->Beta, mBeta[i], f1, mRand1, mRand2);
				mphi = TMath::Pi()-fRandom.Rndm()*2.*TMath::Pi();
				momCoulomb = 1.992851e-24 * TMath::Sqrt( fDoubleParaIonA[i]->Charge * fDoubleParaIonB[i]->Charge / (fDoublePara[i]->Distance * fDoublePara[i]->Distance * ( 1. / (2.*1822.889*fDoubleParaIonA[i]->Mass) + 1. / (2.*1822.889*fDoubleParaIonB[i]->Mass) ) ) );
				
				momCoulombX = momCoulomb * TMath::Sin(mtheta) * TMath::Cos(mphi);
				momCoulombY = momCoulomb * TMath::Sin(mtheta) * TMath::Sin(mphi);
				momCoulombZ = momCoulomb * TMath::Cos(mtheta);
				mCoulombMomentum.SetXYZ(momCoulombX, momCoulombY, momCoulombZ); 
				mCoulombMomentum.RotateY(-fDoublePara[i]->Theta);
				mCoulombMomentum.RotateZ(-fDoublePara[i]->Phi);
				momCoulombX = mCoulombMomentum.X();
				momCoulombY = mCoulombMomentum.Y();
				momCoulombZ = mCoulombMomentum.Z(); 
			}
			else	//no need to calculate anisotropy in this case
			{
				momCoulombX = 0.;
				momCoulombY = 0.;
				momCoulombZ = 0.;
			}
			//Total Momentum particle A
			mMomentum.SetXYZ(momBeamX + momCoulombX + momTempX, momBeamY +momCoulombY + momTempY, momBeamZ + momCoulombZ + momTempZ);
			//Simulate particle A and fill spectra
			SimulateParticle(mTempHit, mMomentum, fDoubleParaIonA[i]);
			FillSpectra(mTempHit);	
			
			//Total Momentum particle B  (note different sign in momCoulomb)
			mMomentum.SetXYZ(momBeamX - momCoulombX + momTempX, momBeamY - momCoulombY + momTempY, momBeamZ - momCoulombZ + momTempZ);
			//Simulate particle B and fill spectra
			SimulateParticle(mTempHit, mMomentum, fDoubleParaIonB[i]);
			FillSpectra(mTempHit);	
		
		}
	}
}

