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
	mNumTriple = fConfigFile->read("num_triple", 1);
	mNumElectron = fConfigFile->read("num_electron", 1);
	mNumDelayedSingle = fConfigFile->read("num_delayed_single", 1);
	mNumDelayedDouble = fConfigFile->read("num_delayed_double", 1);
	
	
	//---------------------------------//
	// Read Tof to Tau conversion file //
	//---------------------------------//
	
	    ifstream source;                    // build a read-Stream

	    source.open("tofToTauConversion", ios_base::in);  // open data
	    string line;
	    mLinenumber = 0;
	    while(getline(source, line))    //read stream line by line
	    {
		  mLinenumber ++;
	    }
	    source.close();

	    
	    mConversion = new double*[3];
	    for(int i = 0; i < 3; ++i)
	    mConversion[i] = new double[mLinenumber];
	    int j=0;
	    source.open("tofToTauConversion", ios_base::in);
	    while(getline(source, line))    //read stream line by line
	    {
		istringstream in(line);     //make a stream for the line itself
		in >> mConversion[0][j] >> mConversion[1][j] >> mConversion[2][j];      //now read the whitespace-separated floats
	      j++;
	      }
	    source.close();

	    mDeltaConversion = ( mConversion[0][mLinenumber-1] - mConversion[0][0] ) / ( mLinenumber - 1 );
	
	
	TString folder;
	
	//-----------------------------------------//
	// Create (and clear) Tof an hit Pos. file //
	//-----------------------------------------//
fstream filestr;
				filestr.open ("ToFs.txt", fstream::in | fstream::out | fstream::trunc);
				filestr.close();
				
				fstream filestr1;
				filestr1.open ("Pos.txt", fstream::in | fstream::out | fstream::trunc);
				filestr1.close();
				
				fstream filestr2;
				filestr2.open ("Test.txt", fstream::in | fstream::out | fstream::trunc);
				filestr2.close();

	//-------------------//
	// Create histograms //
	//-------------------//
	folder = "ions/";
	fHistTof = MakeH1<TH1I>("Tof", "Time of flight", "tof_bins", "tof_min", "tof_max", folder, "Tof [ns]");
	//fHistElectronTof = MakeH1<TH1I>("Tof2", "Time of flight", "tof_bins", "tof_min", "tof_max", folder, "Tof [ns]");
	fHistXtof = MakeH2<TH2I>("XvsTof", "X vs time of flight", "tof_bins_coarse", "tof_min", "tof_max", "xy_bins", "xy_min", "xy_max", folder, "Tof [ns]", "X [mm]");
	fHistYtof = MakeH2<TH2I>("YvsTof", "Y vs time of flight", "tof_bins_coarse", "tof_min", "tof_max", "xy_bins", "xy_min", "xy_max", folder, "Tof [ns]", "Y [mm]");
	fHistXY = MakeH2<TH2I>("XY", "XY detector position", "xy_bins", "xy_min", "xy_max", "xy_bins", "xy_min", "xy_max", folder, "X [mm]", "Y [mm]");
	fHistTofATofB = MakeH2<TH2I>("TofAvsTofB", "Ion A time of flight vs Ion B time of flight", "tof_bins_coarse", "tof_min", "tof_max", "tof_bins_coarse", "tof_min", "tof_max", folder, "Tof A [ns]", "Tof B [ns]");
	fHistTofATofB1 = MakeH2<TH2I>("TofAvsTofBMod", "Ion A time of flight vs ToFB*(TofB+ToFA)/(TofB-ToFA) of flight", "tof_bins_coarse_coarse", "tof_min", "tof_max_double", "tof_bins_coarse_coarse", "tof_min", "tof_max_double", folder, "Tof A [ns]", "Tof B [ns]");
	fHistTofABTofC = MakeH2<TH2I>("TofA+BvsTofC", "Ion A time + Ion B time vs Ion C time of flight", "tof_bins_coarse", "tof_min", "tof_max", "tof_bins_coarse", "tof_min", "tof_max_double", folder, "Tof A + Tof B [ns]", "Tof C [ns]");
	fNewtonPlotA = MakeH2<TH2I>("Newton plot for triple decy ion A", "NewtonA", "xy_mom_bins", "xy_mom_min", "xy_mom_max", "xy_mom_bins", "xy_mom_min", "xy_mom_max", folder, "Momentum [a.u.]; Ion A direction", "Momentum [a.u.]; Up ion B, Down ion C");
	fNewtonPlotB = MakeH2<TH2I>("Newton plot for triple decy ion B", "NewtonB", "xy_mom_bins", "xy_mom_min", "xy_mom_max", "xy_mom_bins", "xy_mom_min", "xy_mom_max", folder, "Momentum [a.u.]; Ion B direction", "Momentum [a.u.]; Up ion C, Down ion A");
	fNewtonPlotC = MakeH2<TH2I>("Newton plot for triple decy ion C", "NewtonC", "xy_mom_bins", "xy_mom_min", "xy_mom_max", "xy_mom_bins", "xy_mom_min", "xy_mom_max", folder, "Momentum [a.u.]; Ion C direction", "Momentum [a.u.]; Up ion A, Down ion B");
	fPsumZ = MakeH1<TH1I>("PSum Z", "Pz1 + Pz2", "xy_bins", "xy_min", "xy_max",  folder, "PSumZ [a.u.]");
	fPsumX = MakeH1<TH1I>("PSum X", "Pz1 + Pz2", "xy_bins", "xy_min", "xy_max",  folder, "PSumX [a.u.]");
	fPsumY = MakeH1<TH1I>("PSum Y", "Pz1 + Pz2", "xy_bins", "xy_min", "xy_max",  folder, "PSumY [a.u.]");
	fKER = MakeH1<TH1I>("KER", "KER", "KER_bins", "KER_min", "KER_max",  folder, "KER [eV]");
	fHistTofvsTau = MakeH2<TH2I>("TofvsTau", "Ion A time of flight vs decay time of mother", "tof_bins_coarse", "tof_min", "tof_max", "tof_bins_coarse", "tof_min", "tof_max", folder, "Tof [ns]", "Tau [ns]");
	fHistTauA = MakeH1<TH1I>("TauA", "Decay time ionA", "tof_bins", "tof_min", "tof_max", folder, "Tof [ns]");
	fHistTauB = MakeH1<TH1I>("TauB", "Decay time ionB", "tof_bins", "tof_min", "tof_max", folder, "Tof [ns]");
	  
	 
	folder = "electrons/";
	fHistElectronTof = MakeH1<TH1I>("ElTof", "Time of flight", "tof_bins_electrons", "tof_min_electrons", "tof_max_electrons", folder, "Tof [ns]");
	fHistElectronRadius = MakeH1<TH1I>("ElRad", "Time of flight", "xy_bins", "xy_min", "xy_max", folder, "Tof [ns]");
	fHistElectronXtof = MakeH2<TH2I>("ElXvsTof", "X vs time of flight", "tof_bins_coarse_electrons", "tof_min_electrons", "tof_max_electrons", "xy_bins_electrons", "xy_min", "xy_max", folder, "Tof [ns]", "X [mm]");
	fHistElectronYtof = MakeH2<TH2I>("ElYvsTof", "Y vs time of flight", "tof_bins_coarse_electrons", "tof_min_electrons", "tof_max_electrons", "xy_bins_electrons", "xy_min", "xy_max", folder, "Tof [ns]", "Y [mm]");
	fHistElectronRtof = MakeH2<TH2I>("ElRvsTof", "R vs time of flight", "tof_bins_coarse_electrons", "tof_min_electrons", "tof_max_electrons", "xy_bins_electrons", "xy_0", "xy_max", folder, "Tof [ns]", "R [mm]");
	fHistElectronRTofOverTomega = MakeH2<TH2I>("ElRvsTofOverT_omega", "R vs Tof/T_omega", "tof_bins_coarse_electrons", "normalized_bins_min", "normalized_bins_max", "xy_bins_electrons", "xy_0", "xy_max", folder, "Tof/T_omega", "R [mm]");
	fHistElectronXY = MakeH2<TH2I>("ElXY", "XY detector position", "xy_bins_electrons", "xy_min", "xy_max", "xy_bins_electrons", "xy_min", "xy_max", folder, "X [mm]", "Y [mm]");
	fHistElectronPxPy = MakeH2<TH2I>("ElPxPy", "Reconstructed Px vs. Py", "xy_bins_electrons", "Pxy_min", "Pxy_max", "xy_bins_electrons", "Pxy_min", "Pxy_max", folder, "Px [a.u.]", "Py [a.u.]");
	fHistElectronPxPz = MakeH2<TH2I>("ElPxPz", "Reconstructed Px vs. Pz", "xy_bins_electrons", "Pxy_min", "Pxy_max", "xy_bins_electrons", "Pxy_min", "Pxy_max", folder, "Px [a.u.]", "Pz [a.u.]");
	fHistElectronPyPz = MakeH2<TH2I>("ElPyPz", "Reconstructed Py vs. Pz", "xy_bins_electrons", "Pxy_min", "Pxy_max", "xy_bins_electrons", "Pxy_min", "Pxy_max", folder, "Py [a.u.]", "Pz [a.u.]");
	fHistElectronEnergy = MakeH1<TH1I>("ElEn", "Reconstructed Energy", "xy_bins_electrons", "En_min", "En_max", folder, "Energy [eV]");
	fHistElectronPxPyOriginal = MakeH2<TH2I>("ElPxPyOrig", "Input Px vs. Py", "xy_bins_electrons", "Pxy_min", "Pxy_max", "xy_bins_electrons", "Pxy_min", "Pxy_max", folder, "Px [a.u.]", "Py [a.u.]");
	fHistElectronPxPzOriginal = MakeH2<TH2I>("ElPxPzOrig", "Input Px vs. Pz", "xy_bins_electrons", "Pxy_min", "Pxy_max", "xy_bins_electrons", "Pxy_min", "Pxy_max", folder, "Px [a.u.]", "Pz [a.u.]");
	fHistElectronPyPzOriginal = MakeH2<TH2I>("ElPyPzOrig", "Input Py vs. Pz", "xy_bins_electrons", "Pxy_min", "Pxy_max", "xy_bins_electrons", "Pxy_min", "Pxy_max", folder, "Py [a.u.]", "Pz [a.u.]");
	fHistElectronPzEn = MakeH2<TH2I>("ElPzEn", "Reconstructed Pz vs. Energy", "Pxy_bins_electrons","Pxy_min", "Pxy_max",  "En_bins", "En_min", "En_max", folder, "Pz [a.u.]", "Energy [eV]");
	fHistElectronPxEn =  MakeH2<TH2I>("ElPxEn", "Reconstructed Px vs. Energy", "Pxy_bins_electrons","Pxy_min", "Pxy_max",  "En_bins", "En_min", "En_max", folder, "Pz [a.u.]", "Energy [eV]");
	fHistElectronPyEn =  MakeH2<TH2I>("ElPyEn", "Reconstructed Py vs. Energy", "Pxy_bins_electrons","Pxy_min", "Pxy_max",  "En_bins", "En_min", "En_max", folder, "Pz [a.u.]", "Energy [eV]");
	
	
	folder = "test/";
	fHistTest = MakeH1<TH1I>("Test", "test", "tof_bins", "tof_min", "tof_max", folder, "Tau [ns]");
	fHist2dTest = MakeH2<TH2I>("2dTest", "test", "xy_bins", "xy_min", "xy_max", "xy_bins", "xy_min", "xy_max", folder, "Momentum [a.u.]; Ion A direction", "Momentum [a.u.]; Up ion B, Down ion C");
	fHistTofATofBCtest = MakeH2<TH2I>("TofAvsTofB+TofC", "Ion A time vs  Ion B + Ion C time of flight", "tof_bins_coarse", "tof_min", "tof_max", "tof_bins_coarse", "tof_min", "tof_max_double", folder, "Tof A ", "Tof B [ns] + Tof C [ns]");
	fHistTofBTofCAtest = MakeH2<TH2I>("TofBvsTofC+TofA", "Ion B time vs  Ion C + Ion A time of flight", "tof_bins_coarse", "tof_min", "tof_max", "tof_bins_coarse", "tof_min", "tof_max_double", folder, "Tof B ", "Tof C [ns] + Tof A [ns]");
	fHistTofCTofABtest = MakeH2<TH2I>("TofCvsTofA+TofB", "Ion C time vs  Ion A + Ion B time of flight", "tof_bins_coarse", "tof_min", "tof_max", "tof_bins_coarse", "tof_min", "tof_max_double", folder, "Tof C ", "Tof A [ns] + Tof B [ns]");

	
	
	//fHistTofABTofC = MakeH2<TH2I>("TofA+BvsTofC", "Ion A time + Ion B time vs Ion C time of flight", "tof_bins_coarse", "tof_min", "tof_max", "tof_bins_coarse", "tof_min", "tof_max", folder, "Tof A + Tof B [ns]", "Tof C [ns]");
	
	 //-------------------//
	 
	  
	
	//-------------------//
	// Create parameters //
	//-------------------//
	
	fParaSpect = MakeParam<TRemiSpectParameter>("Par Spectrometer");
	fParaBeam = MakeParam<TRemiBeamParameter>("Par Beam");
	fParaODE = MakeParam<TRemiODEParameter>("Par ODE Triple");
	fParaODEElectron = MakeParam<TRemiODEElectronParameter>("Par ODE Electrons");
	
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
	
	// Everything for triple ions
	basefolder = "triple/";
	fTriplePara = std::vector<TRemiTripleParameter*> (mNumTriple);
	fTripleParaIonA = std::vector<TRemiIonParameter*> (mNumTriple);
	fTripleParaIonB = std::vector<TRemiIonParameter*> (mNumTriple);
	fTripleParaIonC = std::vector<TRemiIonParameter*> (mNumTriple);
	for (Long_t i = 0; i<mNumTriple; i++)
	{
		folder = basefolder + i;
		paraname = "Par triple "; paraname += i;
		fTriplePara[i] = MakeParam<TRemiTripleParameter>(paraname, folder);
		paraname += " ionA";
		fTripleParaIonA[i] = MakeParam<TRemiIonParameter>(paraname, folder);
		paraname = "Par triple "; paraname += i;
		paraname += " ionB";
		fTripleParaIonB[i] = MakeParam<TRemiIonParameter>(paraname, folder);
		paraname = "Par triple "; paraname += i;
		paraname += " ionC";
		fTripleParaIonC[i] = MakeParam<TRemiIonParameter>(paraname, folder);
	}
	
	basefolder = "electrons/";
	folder = basefolder;
	fParaElectron = std::vector<TRemiElectronParameter*> (mNumElectron);
	for (Long_t i = 0; i<mNumElectron; i++)
	{
		paraname = "Electron "; paraname += i;
		fParaElectron[i] = MakeParam<TRemiElectronParameter>(paraname, folder);  
	}
	
	// Everything for delayed single ions
	basefolder = "delayedSingle/";
	fDelayedSinglePara = std::vector<TRemiDelayedSingleParameter*> (mNumDelayedSingle);
	fDelayedSingleIonMother = std::vector<TRemiIonParameter*> (mNumDelayedSingle);
	fDelayedSingleIonA = std::vector<TRemiIonParameter*> (mNumDelayedSingle);
	
	for (Long_t i = 0; i<mNumDelayedSingle; i++)
	{
		folder = basefolder + i;
		paraname = "Par delayed single "; paraname += i;
		fDelayedSinglePara[i] = MakeParam<TRemiDelayedSingleParameter>(paraname, folder);
		paraname = "mother ion";
		fDelayedSingleIonMother[i] = MakeParam<TRemiIonParameter>(paraname, folder);	
		paraname = "daughter ion";
		fDelayedSingleIonA[i] = MakeParam<TRemiIonParameter>(paraname, folder);
	}
	
		// Everything for delayed double ions
	basefolder = "delayedDouble/";
	fDelayedDoublePara = std::vector<TRemiDelayedDoubleParameter*> (mNumDelayedDouble);
	fDelayedDoubleIonMother = std::vector<TRemiIonParameter*> (mNumDelayedDouble);
	fDelayedDoubleIonA = std::vector<TRemiIonParameter*> (mNumDelayedDouble);
	fDelayedDoubleIonB = std::vector<TRemiIonParameter*> (mNumDelayedDouble);
	
	for (Long_t i = 0; i<mNumDelayedDouble; i++)
	{
		folder = basefolder + i;
		paraname = "Par delayed double "; paraname += i;
		fDelayedDoublePara[i] = MakeParam<TRemiDelayedDoubleParameter>(paraname, folder);
		paraname = "Par double ";paraname += " mother ion"; paraname += i; 
		fDelayedDoubleIonMother[i] = MakeParam<TRemiIonParameter>(paraname, folder);	
		paraname = "daughter ionA";paraname += i;
		fDelayedDoubleIonA[i] = MakeParam<TRemiIonParameter>(paraname, folder);
		paraname = "daughter ionB";paraname += i;
		fDelayedDoubleIonB[i] = MakeParam<TRemiIonParameter>(paraname, folder);
	}
	
	
	//---------------------------------------------//
	// Probability distribution for beta-parameter //
	//---------------------------------------------//

	//f1 = new TF1("f1","acos((0.5+[0]*(cos(x)*cos(x)-0.5))",0, 0.5 * TMath::Pi());
	f1 = new TF1("f1","0.5+[0]*(cos(x)*cos(x)-0.5)",0, 0.5 * TMath::Pi());
	//f1 = new TF1("f1","sin(x)*(0.5+[0]*(cos(x)*cos(x)-0.5)",0, 0.5 * TMath::Pi());
	f1->SetParameter(0,1.0);
	f1->SetNpx(20);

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
	SimulateTriple();
	SimulateElectrons();
	SimulateDelayedSingle();
	SimulateDelayedDouble();
	
	return 1;
}

/** \brief Converts a simulated momentum into time-of-flight and position
*/
void TRemiTofSimProc::SimulateParticle(TRemiDetectorHit& Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaIon)
{
	
	const double protonMass = 1.66053886e-27, elementaryCharge = 1.60217653e-19, momentumSi = 1.992851e-24; 
	double mass = ParaIon->Mass * protonMass;
	double charge = ParaIon->Charge * elementaryCharge;
	double momX = Momentum.X() * momentumSi,  momY = Momentum.Y() * momentumSi ,  momZ = Momentum.Z() * momentumSi ;
	double time; 

	// Time-of-flight in [s]
	time = mass * ( 2. * fParaSpect->AccelLength * 0.01 / ( momZ + TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage ) ) + fParaSpect->DriftLength * 0.01 / ( TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage ) ) );

	//Total time in [ns]:
	Hit.SetTof(time / 1.0e-9);
	
	// Position in [mm]
	Hit.SetXY(momX / mass * time * 1.0e3, momY / mass * time * 1.0e3); 
	
	
}

void TRemiTofSimProc::SimulateAccelLength(double &time, TRemiPxyz Momentum, TRemiIonParameter* ParaIon)
{
	
	const double protonMass = 1.66053886e-27, elementaryCharge = 1.60217653e-19, momentumSi = 1.992851e-24; 
	double mass = ParaIon->Mass * protonMass;
	double charge = ParaIon->Charge * elementaryCharge;
	double momZ = Momentum.Z() * momentumSi ;

	// Time-of-flight in [s]
	time = mass * ( 2. * fParaSpect->AccelLength * 0.01 / ( momZ + TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage ) ) );
}

double TRemiTofSimProc::SimulateDecay(double mHalflife)
{
  if(mHalflife != 0.)
  {

	//Possibility to add second decay channel with different half-life
// 	if (fRandom.Rndm()>0.2)
// 	{
// 		mHalflife = mHalflife / 5;
// 	}
      double lambda = TMath::Log(2.) / mHalflife;
      double random = 1. - fRandom.Rndm();
      double result = -1./lambda*TMath::Log( random );
      return result;
  }
  else
  {
    return 0.; //at halflife = 0, the ions will immediately decay!
  }
}

void TRemiTofSimProc::SimulateMother(double &X, double &Y, double &Z, double &time, TRemiPxyz &Momentum, TRemiIonParameter* ParaMother)
{
	
	const double protonMass = 1.66053886e-27, elementaryCharge = 1.60217653e-19, momentumSi = 1.992851e-24; 
	double mass = ParaMother->Mass * protonMass;
	double charge = ParaMother->Charge * elementaryCharge;
	double momX = Momentum.X() * momentumSi,  momY = Momentum.Y() * momentumSi ,  momZ = Momentum.Z() * momentumSi ; 
	
	Z = 1.e3*(0.5 * fParaSpect->Voltage / (fParaSpect->AccelLength * 0.01) * charge / mass * time * 1.e-9 * time * 1.e-9 + momZ * momentumSi / (mass) );	//in mm
	X = momX  / (mass) * time * 1.e-9 * 1.e3; //in mm
	Y = momY  / (mass) * time * 1.e-9 * 1.e3; //in mm
	double momentumAddition =  fParaSpect->Voltage / (fParaSpect->AccelLength * 0.01) * charge * time * 1.e-9 / momentumSi; //mom in [a.u.]
	Momentum.SetZ(Momentum.Z() + momentumAddition);
}
//only implemented for drift == 0!!!
void TRemiTofSimProc::SimulateDaughter(double X, double Y, double Z, double decayTime,TRemiDetectorHit &Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaDaughter)
{

  	const double protonMass = 1.66053886e-27, elementaryCharge = 1.60217653e-19, momentumSi = 1.992851e-24; 
	double mass = ParaDaughter->Mass * protonMass;
	double charge = ParaDaughter->Charge * elementaryCharge;
	double momX = Momentum.X() * momentumSi,  momY = Momentum.Y() * momentumSi ,  momZ = Momentum.Z() * momentumSi ;
	double accelTime; double driftTime; 
	double newMomentumZ;

	// Time-of-flight in [s]
	accelTime = mass * ( 2. * (fParaSpect->AccelLength * 0.01 - Z * 1e-3) / ( momZ + TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage * (fParaSpect->AccelLength * 0.01 - Z * 1e-3) / (fParaSpect->AccelLength * 0.01)) ) );
	
	//newMomentumZ = momZ +  fParaSpect->Voltage * (fParaSpect->AccelLength * 0.01 - Z * 1e-3) / (fParaSpect->AccelLength * 0.01) * accelTime;
	newMomentumZ = momZ +  TMath::Sqrt( 2 * mass * fParaSpect->Voltage * charge );

	driftTime = (fParaSpect->DriftLength * 0.01) / ( newMomentumZ / mass ) ;

	
	//Total time in [ns]:
	Hit.SetTof(accelTime / 1.0e-9 + driftTime / 1.0e-9 + decayTime);
	
	// Position in [mm]
	Hit.SetXY(momX / mass * ( Hit.Tof() - decayTime ) * 1e-9 * 1.0e3 + X, momY / mass * ( Hit.Tof() - decayTime ) * 1e-9 * 1.0e3 +Y ); 

  
}


void TRemiTofSimProc::SimulateMother2(double &X, double &Y, double &Z, double &time, double &accelTime, TRemiPxyz &Momentum, TRemiIonParameter* ParaMother)
{
	
	const double protonMass = 1.66053886e-27, elementaryCharge = 1.60217653e-19, momentumSi = 1.992851e-24; 
	double mass = ParaMother->Mass * protonMass;
	double charge = ParaMother->Charge * elementaryCharge;
	double momX = Momentum.X() * momentumSi,  momY = Momentum.Y() * momentumSi; 
	
	Z = 1.e3 * ( (fParaSpect->AccelLength * 0.01) + TMath::Sqrt( 2 * charge / mass * fParaSpect->Voltage ) * ( time  * 1.e-9 - accelTime ) ); //in mm
	X = momX  / (mass) * time * 1.e-9 * 1.e3; //in mm
	Y = momY  / (mass) * time * 1.e-9 * 1.e3; //in mm
	double momentumAddition =  TMath::Sqrt( 2 * fParaSpect->Voltage * charge * mass ) / momentumSi; //mom in [a.u.]
	Momentum.SetZ(Momentum.Z() + momentumAddition);
}

//only implemented for drift == 0!!!
void TRemiTofSimProc::SimulateDaughter2(double X, double Y, double Z, double decayTime,TRemiDetectorHit &Hit, TRemiPxyz Momentum, TRemiIonParameter* ParaDaughter)
{

  	const double protonMass = 1.66053886e-27, elementaryCharge = 1.60217653e-19, momentumSi = 1.992851e-24; 
	double mass = ParaDaughter->Mass * protonMass;
	//double charge = ParaDaughter->Charge * elementaryCharge;
	double momX = Momentum.X() * momentumSi,  momY = Momentum.Y() * momentumSi ,  momZ = Momentum.Z() * momentumSi ;
	//double accelTime; 
	double driftTime; 
	//double newMomentumZ;

	// Time-of-flight in [s]
	driftTime = (fParaSpect->DriftLength * 0.01 + fParaSpect->AccelLength * 0.01 - Z  * 1e-3 ) / ( momZ / mass ) ;

	
	//Total time in [ns]:
	Hit.SetTof(driftTime / 1.0e-9 + decayTime);
	
	// Position in [mm]
	Hit.SetXY(momX / mass * ( driftTime) * 1.0e3 + X, momY / mass * ( driftTime ) * 1.0e3 +Y ); 

  
}

void TRemiTofSimProc::SimulateElectron(TRemiElectronHit& Hit, TRemiPxyz Momentum, TRemiElectronParameter* ParaElectron)
{
	
	const double charge = 1.60217653e-19, mass = 9.10938291e-31, momentumSi = 1.992851e-24;
	double time;
	double momZ = Momentum.Z()*momentumSi, momRad = TMath::Sqrt(Momentum.X()*momentumSi * Momentum.X()*momentumSi + Momentum.Y()*momentumSi * Momentum.Y()*momentumSi );

	
	// Time-of-flight in [s]
	time = mass * ( 2. * fParaSpect->AccelLength * 0.01 / ( momZ + TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage ) ) + fParaSpect->DriftLength * 0.01 / ( TMath::Sqrt( momZ * momZ + 2. * mass * charge * fParaSpect->Voltage ) ) ) ;

	
	
	if( fParaSpect->MagneticTheta==0  && fParaSpect->MagneticField==0)
	{
		//Total time in [ns]: 
		Hit.SetTof(time/ 1.0e-9);
		// Position in [m]
		//Magnetic field parallel to electric field
		double omega = TMath::Abs(charge) * fParaSpect->MagneticField * 1e-4 / mass;
		double alpha = omega * time;
		double radius_0 = momRad / (omega * mass) ;
		double radius = 2.0 * radius_0 * TMath::Abs(TMath::Sin( alpha / 2. ) ) ;
		double phi_0 = Momentum.Phi() * 2. * TMath::Pi() / 360.0;
		int integer = static_cast<int>(alpha / (2. * TMath::Pi()));
		double modulus = alpha - static_cast<double> ( integer ) * (2. * TMath::Pi());
		double phi = (phi_0 - ( modulus ) / 2.) * 180.0 / TMath::Pi();
		
		Hit.SetPhiR(phi,radius * 1.0e3 );
		fHistElectronRTofOverTomega->Fill(time*omega/(2.*TMath::Pi() ), radius * 1.0e3 );
	}
	else
	{
		//Magnetic field in arbitrary direction
		double r0[3], rOld[3],  v0[3],vOld[3]; 
		double Ez= fParaSpect->Voltage / (fParaSpect->AccelLength * 0.01);
		double B[3];
		double t=0,t_start = 0, t_start_old=0, tOld;
		double precision = fParaODEElectron->Precision;
		
		B[0] = fParaSpect->MagneticField * 1e-4* TMath::Sin(fParaSpect->MagneticTheta * TMath::Pi() / 180.0) * TMath::Cos(fParaSpect->MagneticPhi * TMath::Pi() / 180.0);
		B[1] = fParaSpect->MagneticField * 1e-4* TMath::Sin(fParaSpect->MagneticTheta * TMath::Pi() / 180.0) * TMath::Sin(fParaSpect->MagneticPhi * TMath::Pi() / 180.0);
		B[2] = fParaSpect->MagneticField * 1e-4* TMath::Cos(fParaSpect->MagneticTheta * TMath::Pi() / 180.0);

		double omega = TMath::Abs(charge) * fParaSpect->MagneticField * 1e-4 / mass;
		
		r0[0]=0.;
		r0[1]=0.;
		r0[2]=0.;
		v0[0]= Momentum.X()*momentumSi/mass;
		v0[1]= Momentum.Y()*momentumSi/mass;
		v0[2]= Momentum.Z()*momentumSi/mass;
			
		int  m=2; 
		double mu[7];
		mu[0]=charge;
		mu[1]=mass;
		mu[2]=Ez;
		for( int i=0; i<3;i++)
		{
		    mu[i+3]=B[i];
		}
		mu[6]=fParaSpect->AccelLength * 0.01;
		
		gsl_odeiv2_system sys = {ElectronODE, 0, 6, &mu};
		double epsilon = fParaODEElectron->Epsilon;
		
		while(r0[2] < ( fParaSpect->DriftLength+fParaSpect->AccelLength) * 0.01 )
		{
		  for(int i=0; i<3;i++)
		  {
			rOld[i]=r0[i];
			vOld[i]=v0[i];
			tOld=t;
			t_start_old=t_start;
		  }
		  
		  t_start=t;
		  t = t + time/m;
		  ElectronSolver(r0, v0,  t_start, t, precision, sys);
		
		  if(r0[2] > ( fParaSpect->DriftLength + fParaSpect->AccelLength) * 0.01 * (1+epsilon))
		  {
		      m=2*m;
		      for(int i=0; i<3;i++)
		      {
			  r0[i]=rOld[i];
			  v0[i]=vOld[i];
			  t=tOld;
			  t_start=t_start_old;
		      }
		  }
		}
		
		//Total time in [ns]:
		Hit.SetTof(t/1.0e-9);
		
		fHistElectronRTofOverTomega->Fill(time*omega/(2.*TMath::Pi() ), TMath::Sqrt(r0[0]*r0[0]+r0[1]*r0[1]) * 1.0e3 );
		Hit.SetXY(r0[0]*1.0e3, r0[1]*1.0e3);
	}
}


/** \brief Fills spectra for a single hit */
void TRemiTofSimProc::FillSpectra(TRemiDetectorHit Hit)
{
	fHistTof->Fill(Hit.Tof());
	fHistXtof->Fill(Hit.Tof(), Hit.X());
	fHistYtof->Fill(Hit.Tof(), Hit.Y());
	fHistXY->Fill(Hit.X(), Hit.Y());	
}

void TRemiTofSimProc::FillElectronSpectra(TRemiElectronHit ElectronHit, TRemiElectronParameter* fParaElectron)
{
	  double radius = TMath::Sqrt( ElectronHit.X() *  ElectronHit.X() +  ElectronHit.Y()* ElectronHit.Y() );
	  fHistElectronTof->Fill(ElectronHit.Tof());
	  fHistElectronRadius->Fill(radius);
	  fHistElectronXtof->Fill(ElectronHit.Tof(), ElectronHit.X() - fParaElectron->ShiftX  +fParaElectron->LincorX * ElectronHit.Tof() );
	  fHistElectronYtof->Fill(ElectronHit.Tof(), ElectronHit.Y() - fParaElectron->ShiftY  +fParaElectron->LincorY * ElectronHit.Tof() );
	  //fHistElectronRtof->Fill(ElectronHit.Tof(), ElectronHit.R());
	  fHistElectronRtof->Fill(ElectronHit.Tof(), radius);
	  fHistElectronXY->Fill(ElectronHit.X(), ElectronHit.Y());
}


void TRemiTofSimProc::MomentumCalculation(TRemiElectronHit ElectronHit, TRemiElectronParameter* fParaElectron)
{
  const double charge = 1.60217653e-19, mass = 9.10938291e-31, momentumSi = 1.992851e-24;
  double  x=ElectronHit.X() - fParaElectron->ShiftX  +fParaElectron->LincorX * ElectronHit.Tof();
  double  y=ElectronHit.Y() - fParaElectron->ShiftY +fParaElectron->LincorY * ElectronHit.Tof();
  
  double r = TMath::Sqrt( x * x + y * y ) * 1.e-3; //radius from center in [m]
  double omega = TMath::Abs(charge) * fParaSpect->MagneticField * 1e-4 / mass;
  double alpha = omega * ElectronHit.Tof() * 1.e-9;
  alpha = fmod(alpha, TMath::TwoPi());
  //int integer = static_cast<int>(alpha / (2. * TMath::Pi()));
 // double modulus = alpha - static_cast<double> ( integer ) * (2. * TMath::Pi());
  double PHI = 0.;
  double momRad =  omega * mass * r / ( 2 * TMath::Abs( TMath::Sin( alpha / 2 ) ) );
  if(y > 0) 
   PHI = 360. / TMath::TwoPi() *  TMath::ATan (x / y) ;
  else
    PHI = 360. / TMath::TwoPi() *  TMath::ATan ( x / y ) + 180;
  double momTang = fParaSpect->AccelLength * 0.01  / (ElectronHit.Tof() * 1.e-9) * mass -1./2. * fParaSpect->Voltage * charge * ElectronHit.Tof() * 1.e-9 /(fParaSpect->AccelLength * 0.01);
  double phi = fmod( PHI * TMath::TwoPi() / 360. -  alpha / 2., TMath::TwoPi() );
  double momX = momRad * TMath::Sin( phi );
  double momY = momRad * TMath::Cos( phi );
  
  mMomentum.SetXYZ(momX / momentumSi, momY / momentumSi, momTang / momentumSi);
  
  fHistElectronPxPy->Fill(mMomentum.X(), mMomentum.Y() );
  fHistElectronPxPz->Fill(mMomentum.X(), mMomentum.Z() );
  fHistElectronPyPz->Fill(mMomentum.Y(), mMomentum.Z() );
  double absMom = ( momX * momX + momY * momY +  momTang * momTang );
  fHistElectronEnergy->Fill( absMom / ( 2. * mass) / charge );
  fHistElectronPzEn->Fill(mMomentum.Z(), ( momX * momX + momY * momY +  momTang * momTang ) / ( 2. * mass) / charge ) ;
   fHistElectronPxEn->Fill(mMomentum.X(), ( momX * momX + momY * momY +  momTang * momTang ) / ( 2. * mass) / charge ) ;
   fHistElectronPyEn->Fill(mMomentum.Y(), ( momX * momX + momY * momY +  momTang * momTang ) / ( 2. * mass) / charge ) ;
  	  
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
			r = 0.5 * mRand2*TMath::Pi();
			mBeta = beta;
		}
				
	}
	if(mBeta == beta)
	{
		if(beta != 0)
		{
			r = f1->GetRandom();	
		}
		else
		{
			r = 0.5* mRand2*TMath::Pi();
		}
				
	}
	if(mRand1 > 0.5)
	{
		r = TMath::Pi() - r;
	}
	r= TMath::ACos(2.*r/TMath::Pi()-1);
	return r;
}

//(thermal) Positioning for atoms in molecules
void TRemiTofSimProc::positioning(double r0[][3], double v0[][3], double distance1, double distance2, double alpha, double sigma[3])
{
 for(int i=0; i<3;i++)
    {
      for(int j=0; j<3; j++)
      {
	  v0[i][j]=0;	//v0[particle][coordinate]
      }
    }
    
    alpha = alpha * TMath::Pi() / 180.;  
    

    for(int j=0; j<3; j++)
    {
  
      if(sigma[0]!=0) 
	r0[0][j]= fRandom.Gaus(0.,sigma[0]);
      else 
	r0[0][j] = 0;
    }
    
    if(sigma[1]!=0) 
    {
      r0[1][0] = fRandom.Gaus(0.,sigma[1]);
      r0[1][1] = fRandom.Gaus(0.,sigma[1]);
      r0[1][2] = fRandom.Gaus(distance1,sigma[1]);
    }
    else
    {
      r0[1][0] = 0.;
      r0[1][1] = 0.;
      r0[1][2] = distance1;
    }
      
     if(sigma[2]!=0) 
    {  
      r0[2][0] = fRandom.Gaus(TMath::Sin( alpha ) * distance2,sigma[2]);
      r0[2][1] = fRandom.Gaus(0.,sigma[2]);
      r0[2][2] =  fRandom.Gaus(TMath::Cos( alpha ) * distance2,sigma[2]);
    }
      else
    {
      r0[2][0] = TMath::Sin( alpha ) * distance2;
      r0[2][1] = 0.;
      r0[2][2] = TMath::Cos( alpha ) * distance2;
    }
}


//Rotation of 3 atomic molecule
void rotateMolecule(double r0[][3], double v0[][3], double distance1, double distance2, double alpha, double gamma, double theta, double phi)
{
//     for(int i=0; i<3;i++)
//     {
//       for(int j=0; j<3; j++)
//       {
// 	  v0[i][j]=0;	//v0[particle][coordinate]
//       }
//     }
//     
     gamma = gamma * TMath::Pi() / 180.;  
     theta = theta * TMath::Pi() / 180.;
     phi = phi  * TMath::Pi() / 180.;
//     
//         
//     for(int j=0; j<3; j++)
//     {
//       r0[0][j]=0;
//     }
//     
//     r0[1][0] = 0;
//     r0[1][1] = 0;
//     r0[1][2] = distance1;
//     r0[2][0] = TMath::Sin(alpha) * distance2;
//     r0[2][1] = 0;
//     r0[2][2] = TMath::Cos(alpha) * distance2;
    
    //Define rotation matrix {{a,b,c},{d,e,f},{g,h,i}}
    double a = TMath::Cos(gamma) * TMath::Cos(phi) * TMath::Cos(theta) - TMath::Sin(gamma) * TMath::Sin(phi);
    double b = -TMath::Cos(phi) * TMath::Cos(theta) * TMath::Sin(gamma) - TMath::Cos(gamma) * TMath::Sin(phi);
    double c = TMath::Cos(phi) * TMath::Sin(theta);
    double d = TMath::Cos(phi) * TMath::Sin(gamma) + TMath::Cos(gamma) * TMath::Cos(theta) *TMath::Sin(phi);
    double e = TMath::Cos(phi) * TMath::Cos(gamma) - TMath::Cos(theta) * TMath::Sin(gamma) *TMath::Sin(phi);
    double f = TMath::Sin(phi) * TMath::Sin(theta);
    double g = - TMath::Cos(gamma) * TMath::Sin(theta);
    double h = TMath::Sin(gamma) * TMath::Sin(theta);
    double i = TMath::Cos(theta);
    
    double r0neu[3][3];
    
    for(int j = 0 ; j<3; j++)
    {
      r0neu[j][0] = a * r0[j][0] + b * r0[j][1] + c * r0[j][2];
      r0neu[j][1] = d * r0[j][0] + e * r0[j][1] + f * r0[j][2];
      r0neu[j][2] = g * r0[j][0] + h * r0[j][1] + i * r0[j][2];
    }
        for(int i = 0 ; i<3; i++)
    {
      for(int j =0; j<3;j++)
      {
	r0[i][j]=r0neu[i][j];
      }
    }
    
}


// Create Newton plots, particle A is put along x-axis, particle B in upper half, particle C in lower half
void TRemiTofSimProc::newtonPlot()
{
  double theta = mMomentumA.Theta();
  double phi = mMomentumA.Phi();
  
  mMomentumAnew = mMomentumA;
  mMomentumBnew = mMomentumB;
  mMomentumCnew = mMomentumC;
  
  
  mMomentumAnew.RotateZ(-phi);
  mMomentumAnew.RotateY(-theta);
   
  mMomentumBnew.RotateZ(-phi);
  mMomentumBnew.RotateY(-theta);
    
  mMomentumCnew.RotateZ(-phi);
  mMomentumCnew.RotateY(-theta);
    
  phi = mMomentumBnew.Phi();
  
  mMomentumBnew.RotateZ(-phi);
    
  mMomentumCnew.RotateZ(-phi);
 
   fNewtonPlotA->Fill(mMomentumBnew.Z(), TMath::Abs( mMomentumBnew.X() ));
   fNewtonPlotA->Fill(mMomentumCnew.Z(), - TMath::Abs( mMomentumCnew.X() ));
   
   theta = mMomentumB.Theta();
   phi = mMomentumB.Phi();
   
     
  mMomentumAnew = mMomentumA;
  mMomentumBnew = mMomentumB;
  mMomentumCnew = mMomentumC;
  
  mMomentumBnew.RotateZ(-phi);
  mMomentumBnew.RotateY(-theta);
   
  mMomentumCnew.RotateZ(-phi);
  mMomentumCnew.RotateY(-theta);
    
  mMomentumAnew.RotateZ(-phi);
  mMomentumAnew.RotateY(-theta);
    
  phi = mMomentumCnew.Phi();
  
  mMomentumCnew.RotateZ(-phi);
    
  mMomentumAnew.RotateZ(-phi);
 
   fNewtonPlotB->Fill(mMomentumCnew.Z(), TMath::Abs( mMomentumCnew.X() ));
   fNewtonPlotB->Fill(mMomentumAnew.Z(), - TMath::Abs( mMomentumAnew.X() ));
   
   
   theta = mMomentumC.Theta();
   phi = mMomentumC.Phi();
   
     
  mMomentumAnew = mMomentumA;
  mMomentumBnew = mMomentumB;
  mMomentumCnew = mMomentumC;
  
  mMomentumCnew.RotateZ(-phi);
  mMomentumCnew.RotateY(-theta);
   
  mMomentumAnew.RotateZ(-phi);
  mMomentumAnew.RotateY(-theta);
    
  mMomentumBnew.RotateZ(-phi);
  mMomentumBnew.RotateY(-theta);
    
  phi = mMomentumAnew.Phi();
  
  mMomentumAnew.RotateZ(-phi);
    
  mMomentumBnew.RotateZ(-phi);
 
   fNewtonPlotC->Fill(mMomentumAnew.Z(), TMath::Abs( mMomentumAnew.X() ));
   fNewtonPlotC->Fill(mMomentumBnew.Z(), - TMath::Abs( mMomentumBnew.X() ));
	
		
}

//Solving three particle ODE numerically
void stepper(double r0[][3], double v0[][3], double Q[], double m[], double precision, double kappa, double &t_end)
{

	double t_start = 0.0;
	double t=0;
	double E = 0;
	double coulombEnergy = 0; 
	double kineticEnergy = 0;
	double mTemp[3];
	int n= 0; 
	
	for(int i=0; i<3;i++)
	{
	  mTemp[i] = m[i]*1822.889;
	}
	
	coulombEnergy = Q[0]*Q[1] / (sqrt((r0[0][0]-r0[1][0])*(r0[0][0]-r0[1][0]) + (r0[0][1]-r0[1][1])*(r0[0][1]-r0[1][1]) + (r0[0][2]-r0[1][2])*(r0[0][2]-r0[1][2]) ) ) + Q[0]*Q[2] / (sqrt((r0[0][0]-r0[2][0])*(r0[0][0]-r0[2][0]) + (r0[0][1]-r0[2][1])*(r0[0][1]-r0[2][1]) + (r0[0][2]-r0[2][2])*(r0[0][2]-r0[2][2]) ) ) + Q[1]*Q[2] / (sqrt((r0[1][0]-r0[2][0])*(r0[1][0]-r0[2][0]) + (r0[1][1]-r0[2][1])*(r0[1][1]-r0[2][1]) + (r0[1][2]-r0[2][2])*(r0[1][2]-r0[2][2]) ) );
	
	kineticEnergy = 0.5*  (m[0] * (v0[0][0]*v0[0][0] + v0[0][1]*v0[0][1] + v0[0][2]*v0[0][2]) + m[1] * (v0[1][0]*v0[1][0] + v0[1][1]*v0[1][1]+ v0[1][2]*v0[1][2]) +m[2] * (v0[2][0]*v0[2][0] + v0[2][1]*  v0[2][1]+ v0[2][2]*v0[2][2]) );
	
	
	
	while( coulombEnergy > kappa * kineticEnergy )
	{

	  solver(r0, v0, Q, mTemp , E, t_start, t_end, precision);
	  
	  coulombEnergy = Q[0]*Q[1] / (sqrt((r0[0][0]-r0[1][0])*(r0[0][0]-r0[1][0]) + (r0[0][1]-r0[1][1])*(r0[0][1]-r0[1][1]) + (r0[0][2]-r0[1][2])*(r0[0][2]-r0[1][2]) ) ) + Q[0]*Q[2] / (sqrt((r0[0][0]-r0[2][0])*(r0[0][0]-r0[2][0]) + (r0[0][1]-r0[2][1])*(r0[0][1]-r0[2][1]) + (r0[0][2]-r0[2][2])*(r0[0][2]-r0[2][2]) ) ) + Q[1]*Q[2] / (sqrt((r0[1][0]-r0[2][0])*(r0[1][0]-r0[2][0]) + (r0[1][1]-r0[2][1])*(r0[1][1]-r0[2][1]) + (r0[1][2]-r0[2][2])*(r0[1][2]-r0[2][2]) ) );
	  
	  kineticEnergy = 0.5*1822.889 * (m[0] * (v0[0][0]*v0[0][0] + v0[0][1]*v0[0][1] + v0[0][2]*v0[0][2]) + m[1] * (v0[1][0]*v0[1][0] + v0[1][1]*v0[1][1]+ v0[1][2]*v0[1][2]) +m[2] * (v0[2][0]*v0[2][0] + v0[2][1]*  v0[2][1]+ v0[2][2]*v0[2][2]) );
	  t = t + t_end;
	  n++;
	}
	
	n= n;
	if(n==1)
	{
	  t_end = t_end / 2.;
	}
	if(n > 2)
	{
	  t_end = t_end * double(n-1)/2.;
	}
  
}

/** \brief Performs a simulation on single (atomic) ions */
void TRemiTofSimProc::SimulateSingle()
{
	
	double mBeta[mNumSingle]; const double protonMassOverMomentumSiSquareTimesKb = 0.00577275518636530342, protonMassOverMomentumSi = 0.00083324787452749854;;

	for (Int_t i=0; i<mNumSingle; i++)
	{
		if (fRandom.Rndm() < fSinglePara[i]->RelativeIntensity)
		{
			//Calculate atomic beam velocity
			mBeamMomentum.SetPhiThetaR( fParaBeam->Phi, fParaBeam->Theta , fParaBeam->Velocity * fSingleParaIon[i]->Mass * protonMassOverMomentumSi );
			
			//Calculate thermal momentum
			mTempMomentum.SetX(fRandom.Gaus(0., TMath::Sqrt( fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetY(fRandom.Gaus(0., TMath::Sqrt(fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetZ(fRandom.Gaus(0., TMath::Sqrt( fSinglePara[i]->Temperature * fSingleParaIon[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			
			//Calculate ionization momentum 
			if(fSinglePara[i]->Momentum != 0) 
			{
				mAnisotropMomentum.SetPhiThetaR( 180 - fRandom.Rndm() * 360 , CalculateAnisotropy(fSinglePara[i]->Beta, mBeta[i], f1, fRandom.Rndm(), fRandom.Rndm()) * 180 / TMath::Pi() , fSinglePara[i]->Momentum);
				mAnisotropMomentum.RotateY(-fSinglePara[i]->Theta);
				mAnisotropMomentum.RotateZ(-fSinglePara[i]->Phi);
				
			}
			else	//no need to calculate anisotropy in this case
			{
				mAnisotropMomentum.SetXYZ(0.,0.,0.); 
			}
			
			//Total Momentum 
		
			mMomentum = mBeamMomentum + mTempMomentum + mAnisotropMomentum;
			SimulateParticle(mTempHit, mMomentum, fSingleParaIon[i]);

			// Fill spectra
			FillSpectra(mTempHit);	
		}
	}
}

/** \brief Performs a simulation on a pair of ions */
void TRemiTofSimProc::SimulateDouble()
{
	double mTheta; double mRho;
	double mBeta[mNumDouble];
	double mTofA; double mTofB;
	double D;

	const double protonMassAu = 1822.8884178, protonMassOverMomentumSiSquareTimesKb = 0.00577275518636530342, protonMassOverMomentumSi = 0.00083324787452749854;;
	
	for (Int_t i=0; i<mNumDouble; i++)
	{
		if (fRandom.Rndm() < fDoublePara[i]->RelativeIntensity)
		{
			//Calculate atomic beam velocity
			mBeamMomentum.SetPhiThetaR( fParaBeam->Phi, fParaBeam->Theta , fParaBeam->Velocity * ( fDoubleParaIonA[i]->Mass + fDoubleParaIonB[i]->Mass ) *protonMassOverMomentumSi );

			//Calculate thermal momentum
			mTempMomentum.SetX( fRandom.Gaus(0., TMath::Sqrt( fDoublePara[i]->Temperature * ( fDoubleParaIonA[i]->Mass + fDoubleParaIonB[i]->Mass ) * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetY( fRandom.Gaus(0., TMath::Sqrt( fDoublePara[i]->Temperature * ( fDoubleParaIonA[i]->Mass + fDoubleParaIonB[i]->Mass ) * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetZ( fRandom.Gaus(0., TMath::Sqrt( fDoublePara[i]->Temperature * ( fDoubleParaIonA[i]->Mass + fDoubleParaIonB[i]->Mass ) * protonMassOverMomentumSiSquareTimesKb)));

 			//Calculate coulomb explosion momentum 
			if(fDoublePara[i]->Distance != 0) //Distance = 0 is interpreted as infinite (!) distance!
			{
		
			     if(fDoublePara[i]->Sigma!=0) 
			     {
			     	 D = fRandom.Gaus(fDoublePara[i]->Distance,fDoublePara[i]->Sigma);
			     }
			     else
			     {
			     	D = fDoublePara[i]->Distance;
			     }
   
				mTheta = CalculateAnisotropy(fDoublePara[i]->Beta, mBeta[i], f1, fRandom.Rndm(), fRandom.Rndm()) * 180 / TMath::Pi();
				mRho = TMath::Sqrt( fDoubleParaIonA[i]->Charge * fDoubleParaIonB[i]->Charge / (D * ( 1. / (2.*protonMassAu*fDoubleParaIonA[i]->Mass) + 1. / (2.*protonMassAu*fDoubleParaIonB[i]->Mass) ) ) );
				mCoulombMomentum.SetPhiThetaR( 180 - fRandom.Rndm() * 360 , mTheta , mRho );
				mCoulombMomentum.RotateY(-fDoublePara[i]->Theta);
				mCoulombMomentum.RotateZ(-fDoublePara[i]->Phi);
			}
			else	//no need to calculate anisotropy in this case
			{
				mCoulombMomentum.SetXYZ(0.,0.,0.);
			}
			
			double mTotMass = fDoubleParaIonA[i]->Mass + fDoubleParaIonB[i]->Mass;
			//Apply momentum conservation for particle A:
			mMomentumA = (mBeamMomentum + mTempMomentum) * fDoubleParaIonA[i]->Mass / mTotMass;
			//Total Momentum particle A
			mMomentumA = mMomentumA + mCoulombMomentum;

			//Simulate particle A and fill spectra
			SimulateParticle(mTempHit, mMomentumA, fDoubleParaIonA[i]);
			mTofA = mTempHit.Tof();
			
			// Fill spectra
			FillSpectra(mTempHit);	
			
			//Apply momentum conservation for particle B:
			mMomentumB = (mBeamMomentum + mTempMomentum) * fDoubleParaIonB[i]->Mass / mTotMass;
			//Total Momentum particle B  (note different sign in momCoulomb)
			mMomentumB = mMomentumB - mCoulombMomentum;
			
			//Simulate particle B and fill spectra
			SimulateParticle(mTempHit,mMomentumB, fDoubleParaIonB[i]);
			mTofB = mTempHit.Tof();
			
			
			FillSpectra(mTempHit);	
			
			
			if(mTofA <= mTofB)
			{
				fHistTofATofB->Fill(mTofA, mTofB);
			}
			else
			{
				fHistTofATofB->Fill(mTofB, mTofA);				
			}
		}
	}
}


/** \brief Performs a simulation on a three ions */
void TRemiTofSimProc::SimulateTriple()
{
	double mTheta; double mPhi; double mGamma;
	double r0[3][3];  double v0[3][3]; double Q[3]; double m[3]; double sigma[3];
	double mBeta[mNumTriple];
	
	double mTofA; double mTofB; double mTofC;
	const double  protonMassAu = 1822.8884178, protonMassOverMomentumSi = 0.00083324787452749854, protonMassOverMomentumSiSquareTimesKb = 0.00577275518636530342;

	for (Int_t i=0; i<mNumTriple; i++)
	{
		if (fRandom.Rndm() < fTriplePara[i]->RelativeIntensity)
		{
			//Calculate atomic beam velocity
			mBeamMomentum.SetPhiThetaR( fParaBeam->Phi, fParaBeam->Theta , fParaBeam->Velocity * ( fTripleParaIonA[i]->Mass + fTripleParaIonB[i]->Mass + fTripleParaIonC[i]->Mass ) * protonMassOverMomentumSi );

			//Calculate thermal momentum
			mTempMomentum.SetX( fRandom.Gaus(0., TMath::Sqrt( fTriplePara[i]->Temperature * ( fTripleParaIonA[i]->Mass + fTripleParaIonB[i]->Mass + fTripleParaIonC[i]->Mass  ) * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetY( fRandom.Gaus(0., TMath::Sqrt( fTriplePara[i]->Temperature * ( fTripleParaIonA[i]->Mass + fTripleParaIonB[i]->Mass + fTripleParaIonC[i]->Mass  ) * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetZ( fRandom.Gaus(0., TMath::Sqrt( fTriplePara[i]->Temperature * (  fTripleParaIonA[i]->Mass + fTripleParaIonB[i]->Mass + fTripleParaIonC[i]->Mass  ) * protonMassOverMomentumSiSquareTimesKb)));

 			//Calculate coulomb explosion momentum 
 			
 			//Distance = 0 || alpha = 0 && d1=d2 is interpreted as infinite (!) distance!
			if((fTriplePara[i]->Distance1 && fTriplePara[i]->Distance2) != 0 && (fTriplePara[i]->Alpha != 0 || fTriplePara[i]->Distance1 != fTriplePara[i]->Distance2) ) 
			{
			      Q[0] = fTripleParaIonA[i]->Charge;  m[0] = fTripleParaIonA[i]->Mass; sigma[0] = fTripleParaIonA[i]->Position;
			      Q[1] = fTripleParaIonB[i]->Charge;  m[1] = fTripleParaIonB[i]->Mass; sigma[1] = fTripleParaIonB[i]->Position;
			      Q[2] = fTripleParaIonC[i]->Charge;  m[2] = fTripleParaIonC[i]->Mass; sigma[2] = fTripleParaIonC[i]->Position;
	
			      
			      positioning(r0, v0, fTriplePara[i]->Distance1, fTriplePara[i]->Distance2, fTriplePara[i]->Alpha, sigma);
			      
			 // Use random orientation of lineary molecules or non-linear molecules (only if beta ==0)
			 	//if(fTriplePara[i]->Alpha == 180) 
			 	if((fTriplePara[i]->Alpha == 180 || fTriplePara[i]->Beta == 0) && fTriplePara[i]->Anisotrop == 1) 
			      	{
				mTheta = CalculateAnisotropy(fTriplePara[i]->Beta, mBeta[i], f1, fRandom.Rndm(), fRandom.Rndm()) * 180 / TMath::Pi();
				mPhi = 180 - fRandom.Rndm() * 360;
				mGamma = fRandom.Rndm() * 360;
				//mTheta = 25.04112;
				//mPhi = -141.0162;
				  rotateMolecule(r0, v0, fTriplePara[i]->Distance1, fTriplePara[i]->Distance2, fTriplePara[i]->Alpha, mGamma, mTheta, mPhi);
			      }
			      
			  // No anisotropy possible for non-lineary molecules    
			      else
			      {
				  rotateMolecule(r0, v0, fTriplePara[i]->Distance1, fTriplePara[i]->Distance2, fTriplePara[i]->Alpha, fTriplePara[i]->Gamma, fTriplePara[i]->Theta, fTriplePara[i]->Phi);
			      }
			
			  // Solve ODE numerically				
				stepper(r0, v0, Q, m, fParaODE->Precision, fParaODE->Kappa, fTriplePara[i]->StepSize);
			
			  // Add Momenta				
				mCoulombMomentumA.SetXYZ( m[0] *protonMassAu * v0[0][0],   m[0]*protonMassAu * v0[0][1],   m[0]*protonMassAu * v0[0][2]);
				mCoulombMomentumB.SetXYZ(  m[1] *protonMassAu * v0[1][0],   m[1]*protonMassAu * v0[1][1],   m[1]*protonMassAu * v0[1][2]);
				mCoulombMomentumC.SetXYZ( m[2] *protonMassAu * v0[2][0],   m[2]*protonMassAu * v0[2][1],  m[2]*protonMassAu * v0[2][2]);
			      
			      if(fTriplePara[i]->Alpha == 180) 
			      {
				      
				      mCoulombMomentumA.RotateZ(-fTriplePara[i]->Phi);
				      mCoulombMomentumA.RotateY(-fTriplePara[i]->Theta);
				      mCoulombMomentumB.RotateZ(-fTriplePara[i]->Phi);
				      mCoulombMomentumB.RotateY(-fTriplePara[i]->Theta);
				      mCoulombMomentumC.RotateZ(-fTriplePara[i]->Phi);
				      mCoulombMomentumC.RotateY(-fTriplePara[i]->Theta);
			      }
			}
			else	//no need to calculate anisotropy in this case
			{
				mCoulombMomentumA.SetXYZ(0.,0.,0.);
				mCoulombMomentumB.SetXYZ(0.,0.,0.);
				mCoulombMomentumC.SetXYZ(0.,0.,0.);
			} 
						
			double mTotMass = fTripleParaIonA[i]->Mass + fTripleParaIonB[i]->Mass + fTripleParaIonC[i]->Mass;
			//Apply momentum conservation for particle A:
			mMomentumA = (mBeamMomentum + mTempMomentum) * fTripleParaIonA[i]->Mass / mTotMass;
			//Total Momentum particle A
			mMomentumA = mMomentumA + mCoulombMomentumA;
						
			//Simulate particle A and fill spectra
			SimulateParticle(mTempHit, mMomentumA, fTripleParaIonA[i]);
			mTofA = mTempHit.Tof();
			
			// Fill spectra
			FillSpectra(mTempHit);	
			
			//Apply momentum conservation for particle B:
			mMomentumB = (mBeamMomentum + mTempMomentum) * fTripleParaIonB[i]->Mass / mTotMass;
			//Total Momentum particle B
			mMomentumB = mMomentumB + mCoulombMomentumB;
						
			//Simulate particle B and fill spectra
			SimulateParticle(mTempHit, mMomentumB, fTripleParaIonB[i]);
			mTofB = mTempHit.Tof();
			
			// Fill spectra
			FillSpectra(mTempHit);	
			
			
			//Apply momentum conservation for particle C:
			mMomentumC = (mBeamMomentum + mTempMomentum) * fTripleParaIonC[i]->Mass / mTotMass;
			//Total Momentum particle C
			mMomentumC = mMomentumC + mCoulombMomentumC;
			
			//Simulate particle C and fill spectra
			SimulateParticle(mTempHit, mMomentumC, fTripleParaIonC[i]);
			mTofC = mTempHit.Tof();
			
			// Fill spectra
			FillSpectra(mTempHit);	
			
			double angle1 = mMomentumA.Angle(mMomentumB);
			double angle2 =  mMomentumA.Angle(mMomentumC);
			double angle3 =  mMomentumB.Angle(mMomentumC);
	//		double angle0 =  mMomentumA.Angle(mMomentumA);
			
			if(mTofA <= mTofB)
			{
				fHistTofATofB->Fill(mTofA, mTofB);
				
			}
			else
			{
				fHistTofATofB->Fill(mTofB, mTofA);
				
			}
			
			if(mTofB <= mTofC)
			{
				fHistTofATofB->Fill(mTofB, mTofC);
			}
			else
			{
				fHistTofATofB->Fill(mTofC, mTofB);
				
			}
			
			if(mTofC <= mTofA)
			{
				fHistTofATofB->Fill(mTofC, mTofA);
			}
			else
			{
				fHistTofATofB->Fill(mTofA, mTofC);
				
			}
			
			if(mTofA <= mTofB + mTofC)
			{
				fHistTofABTofC->Fill(mTofA, mTofB + mTofC);
				fHistTofATofBCtest->Fill(mTofA, mTofB + mTofC);
			}
			else
			{
				fHistTofABTofC->Fill(mTofB + mTofC, mTofA);
				fHistTofATofBCtest->Fill(mTofB + mTofC, mTofA);
				
			}
			
			if(mTofB <= mTofC + mTofA)
			{
				fHistTofABTofC->Fill(mTofB, mTofC + mTofA);
				fHistTofBTofCAtest->Fill(mTofB, mTofC + mTofA);
			}
			else
			{
				fHistTofABTofC->Fill(mTofC + mTofA, mTofB);
				fHistTofBTofCAtest->Fill(mTofC + mTofA, mTofB);
				
			}
			
			if(mTofC <= mTofA + mTofB)
			{
				fHistTofABTofC->Fill(mTofC, mTofA + mTofB);
				fHistTofCTofABtest->Fill(mTofC, mTofA + mTofB);
			}
			else
			{
				fHistTofABTofC->Fill(mTofA + mTofB, mTofC);
				fHistTofCTofABtest->Fill(mTofA + mTofB, mTofC);
				
			}

			
			mMomentumSum  = mMomentumA + mMomentumB + mMomentumC;
			
// 			fPsumXY -> Fill(mMomentumSum.X(), mMomentumSum.Y() ) ;
// 			fPsumXZ -> Fill(mMomentumSum.X(), mMomentumSum.Z() );
// 			fPsumYZ ->  Fill(mMomentumSum.Y(), mMomentumSum.Z() );
					
			newtonPlot();
			
		}
	}
}

/** \brief Performs a simulation on an electron */
void TRemiTofSimProc::SimulateElectrons()
{
	
	double mBeta[mNumElectron], energy; const double  energyEvToAu = 0.0367493258778;

	for (Int_t i=0; i<mNumElectron; i++)
	{
		if (fRandom.Rndm() < fParaElectron[i]->RelativeIntensity)
		{
			//Calculate ionization momentum 
			if(fParaElectron[i]->Energy != 0) 
			{
				if(fParaElectron[i]->SigmaEnergy != 0)
				{
				 energy = TMath::Abs( fRandom.Gaus(fParaElectron[i]->Energy, fParaElectron[i]->SigmaEnergy) );
				}
				else
				{
				  energy = fParaElectron[i]->Energy;
				}
			//	mAnisotropMomentum.SetPhiThetaR( 180 - fRandom.Rndm() * 360, 90., TMath::Sqrt(2*energy * energyEvToAu) );
				mAnisotropMomentum.SetPhiThetaR( 180 - fRandom.Rndm() * 360 , CalculateAnisotropy(fParaElectron[i]->Beta, mBeta[i], f1, fRandom.Rndm(), fRandom.Rndm()) * 180 / TMath::Pi() , TMath::Sqrt(2*energy * energyEvToAu) );
				mAnisotropMomentum.RotateY(-fParaElectron[i]->Theta);
				mAnisotropMomentum.RotateZ(-fParaElectron[i]->Phi);
				
			}
			else	//no need to calculate anisotropy in this case
			{
				mAnisotropMomentum.SetXYZ(0.,0.,0.); 
			}
			
			//Total Momentum 
			mMomentum =  mAnisotropMomentum;  
			fHistElectronPxPyOriginal->Fill(mMomentum.X(), mMomentum.Y() );
			fHistElectronPxPzOriginal->Fill(mMomentum.X(), mMomentum.Z() );
			fHistElectronPyPzOriginal->Fill(mMomentum.Y(), mMomentum.Z() );
			  SimulateElectron(mTempElectronHit, mMomentum, fParaElectron[i]);
			
			// Fill spectra
			FillElectronSpectra(mTempElectronHit, fParaElectron[i]);	
			
			// Recalculate Momenta from spectr
			MomentumCalculation(mTempElectronHit, fParaElectron[i] );	
			
		}
	}
}

void TRemiTofSimProc::SimulateDelayedSingle()
{
	
	double mBeta[mNumDelayedSingle]; const double protonMassOverMomentumSiSquareTimesKb = 0.00577275518636530342, protonMassOverMomentumSi = 0.00083324787452749854;;

	for (Int_t i=0; i<mNumDelayedSingle; i++)
	{
		if (fRandom.Rndm() < fDelayedSinglePara[i]->RelativeIntensity)
		{
			//Calculate atomic beam velocity
			mBeamMomentum.SetPhiThetaR( fParaBeam->Phi, fParaBeam->Theta , fParaBeam->Velocity * fDelayedSingleIonMother[i]->Mass * protonMassOverMomentumSi );
			
			//Calculate thermal momentum
			mTempMomentum.SetX(fRandom.Gaus(0., TMath::Sqrt( fDelayedSinglePara[i]->Temperature * fDelayedSingleIonMother[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetY(fRandom.Gaus(0., TMath::Sqrt(fDelayedSinglePara[i]->Temperature * fDelayedSingleIonMother[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetZ(fRandom.Gaus(0., TMath::Sqrt( fDelayedSinglePara[i]->Temperature * fDelayedSingleIonMother[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			
			//Calculate ionization momentum 
			if(fSinglePara[i]->Momentum != 0) 
			{
				mAnisotropMomentum.SetPhiThetaR( 180 - fRandom.Rndm() * 360 , CalculateAnisotropy(fDelayedSinglePara[i]->Beta, mBeta[i], f1, fRandom.Rndm(), fRandom.Rndm()) * 180 / TMath::Pi() , fDelayedSinglePara[i]->Momentum);
				mAnisotropMomentum.RotateY(-fDelayedSinglePara[i]->Theta);
				mAnisotropMomentum.RotateZ(-fDelayedSinglePara[i]->Phi);
				
			}
			else	//no need to calculate anisotropy in this case
			{
				mAnisotropMomentum.SetXYZ(0.,0.,0.); 
			}
			
			//Total Momentum 
			mMotherMomentum = mBeamMomentum + mTempMomentum + mAnisotropMomentum;
			
			//Flight of ion pair:
			double mPosX = 0;
			double mPosY= 0;
			double mPosZ = 0;
			double mDecayTime = 0;
			
			
			mDecayTime = SimulateDecay(fDelayedSinglePara[i]->Halflife);
			SimulateParticle(mTempHit, mMotherMomentum, fDelayedSingleIonMother[i]);
			fHistTest->Fill(mDecayTime);

			if(mDecayTime >  mTempHit.Tof())
			{
			  FillSpectra(mTempHit);
			}
			else{
			SimulateMother(mPosX,mPosY,mPosZ, mDecayTime, mMotherMomentum, fDelayedSingleIonMother[i]);
			
			//Apply momentum conservation for daughter (only velocity of mother and daughter is the same!):
			mMomentum.SetX(mMotherMomentum.X()/ fDelayedSingleIonMother[i]->Mass * fDelayedSingleIonA[i]->Mass);
			mMomentum.SetY(mMotherMomentum.Y()/ fDelayedSingleIonMother[i]->Mass * fDelayedSingleIonA[i]->Mass);
			mMomentum.SetZ(mMotherMomentum.Z()/ fDelayedSingleIonMother[i]->Mass * fDelayedSingleIonA[i]->Mass);
				
			SimulateDaughter(mPosX,mPosY,mPosZ, mDecayTime, mTempHit, mMomentum, fDelayedSingleIonA[i]);
			// Fill spectra
			FillSpectra(mTempHit);	
			}
		}
	}
}

void TRemiTofSimProc::SimulateDelayedDouble()
{
	double mTheta; double mRho;
	double KER;
	double mTofA; double mTofB; double mXA; double mXB; double mYA; double mYB;
	double mBeta[mNumDelayedDouble]; const double protonMassAu = 1822.8884178, protonMassOverMomentumSiSquareTimesKb = 0.00577275518636530342, protonMassOverMomentumSi = 0.00083324787452749854;;
	double D; double smallTau;
	
	
	for (Int_t i=0; i<mNumDelayedDouble; i++)
	{
		if (fRandom.Rndm() < fDelayedDoublePara[i]->RelativeIntensity)
		{
			//Calculate atomic beam velocity
			mBeamMomentum.SetPhiThetaR( fParaBeam->Phi, fParaBeam->Theta , fParaBeam->Velocity * fDelayedDoubleIonMother[i]->Mass * protonMassOverMomentumSi );
			
			//Calculate thermal momentum
			mTempMomentum.SetX(fRandom.Gaus(0., TMath::Sqrt( fDelayedDoublePara[i]->Temperature * fDelayedDoubleIonMother[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetY(fRandom.Gaus(0., TMath::Sqrt(fDelayedDoublePara[i]->Temperature * fDelayedDoubleIonMother[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
			mTempMomentum.SetZ(fRandom.Gaus(0., TMath::Sqrt( fDelayedDoublePara[i]->Temperature * fDelayedDoubleIonMother[i]->Mass * protonMassOverMomentumSiSquareTimesKb)));
	
			//Calculate coulomb explosion momentum 
			if(fDelayedDoublePara[i]->Distance != 0) //Distance = 0 is interpreted as infinite (!) distance!
			{
			  		  
			     if(fDelayedDoublePara[i]->Sigma!=0) 
			     {
			     	 D = fRandom.Gaus(fDelayedDoublePara[i]->Distance,fDelayedDoublePara[i]->Sigma);
				 
				 //Create double peak in KER_bins
				 if (fRandom.Rndm()<0.8)
				 {
				   D=D-1; smallTau=1;
				 }
				 else
				 {
				   D=D+1; smallTau=0;
				 } 
				 
				 
			     }
			     else
			     {
			     	D = fDelayedDoublePara[i]->Distance;
			     }
			     
				mTheta = CalculateAnisotropy(fDelayedDoublePara[i]->Beta, mBeta[i], f1, fRandom.Rndm(), fRandom.Rndm()) * 180 / TMath::Pi();
	//			mTheta = 0;
				mRho = TMath::Sqrt( fDelayedDoubleIonA[i]->Charge * fDelayedDoubleIonB[i]->Charge / (D * ( 1. / (2.*protonMassAu*fDelayedDoubleIonA[i]->Mass) + 1. / (2.*protonMassAu*fDelayedDoubleIonB[i]->Mass) ) ) );
				mCoulombMomentum.SetPhiThetaR( 180 - fRandom.Rndm() * 360 , mTheta , mRho );
				//mCoulombMomentum.SetPhiThetaR( 0, mTheta , mRho );
				mCoulombMomentum.RotateY(-fDelayedDoublePara[i]->Theta);
				mCoulombMomentum.RotateZ(-fDelayedDoublePara[i]->Phi);
			}
			else	//no need to calculate anisotropy in this case
			{
				mCoulombMomentum.SetXYZ(0.,0.,0.);
			}
				double KER = (mRho)*mRho * (1. / (2.*protonMassAu*fDelayedDoubleIonA[i]->Mass) + 1. / (2.*protonMassAu*fDelayedDoubleIonB[i]->Mass)) * 27.2114;
			fKER->Fill(KER);

			//ATTENTION ! ! ! ! 
			//if (mCoulombMomentum.Z() > 0.0 )
			//{
			//	mCoulombMomentum.SetZ( mCoulombMomentum.Z() * (-1) );
			//}


			//Total Momentum 
			mMotherMomentum = mBeamMomentum + mTempMomentum;
			
			//Flight of ion pair:
			double mPosX = 0;
			double mPosY= 0;
			double mPosZ = 0;
			double mDecayTime = 0;
			double mAccelTime = 0;
			double mMotherTof = 0;
			
			if(fDelayedDoublePara[i]->TimeFixed == 0)
			{
			  if (smallTau == 1)
			  {
				mDecayTime = SimulateDecay(fDelayedDoublePara[i]->Halflife/5);
			  }
			  else 
			  {
			    mDecayTime = SimulateDecay(fDelayedDoublePara[i]->Halflife);
			  }
			}
			else
			{
				
				mDecayTime = fDelayedDoublePara[i]->Time + fDelayedDoublePara[i]->Halflife;
				if(mDecayTime > fDelayedDoublePara[i]->TimeMax)
				{
					mDecayTime = 0.;
				}
				 
				fDelayedDoublePara[i]->Time = mDecayTime;
			}	
			
			SimulateParticle(mTempHit, mMotherMomentum, fDelayedDoubleIonMother[i]);
			mMotherTof = mTempHit.Tof();
			
			SimulateAccelLength(mAccelTime, mMotherMomentum, fDelayedDoubleIonMother[i]);
			fHistTest->Fill(mDecayTime);

			if(mDecayTime >  mMotherTof)
			{
				FillSpectra(mTempHit);
			}
			else if( mDecayTime > mAccelTime / 1e-9 )
			{
				SimulateMother2(mPosX,mPosY,mPosZ, mDecayTime,  mAccelTime, mMotherMomentum, fDelayedDoubleIonMother[i]);	
				
				//Apply momentum conservation for daughterA:				
				mMomentum.SetX(mMotherMomentum.X()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonA[i]->Mass);
				mMomentum.SetY(mMotherMomentum.Y()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonA[i]->Mass);
				mMomentum.SetZ(mMotherMomentum.Z()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonA[i]->Mass);
					
				mMomentum = mMomentum + mCoulombMomentum;
				SimulateDaughter2(mPosX,mPosY,mPosZ, mDecayTime, mTempHit, mMomentum, fDelayedDoubleIonA[i]);
				mTofA = mTempHit.Tof();
				
				// Fill spectra
				FillSpectra(mTempHit);	
				mMomentum.SetX(mMotherMomentum.X()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonB[i]->Mass);
				mMomentum.SetY(mMotherMomentum.Y()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonB[i]->Mass);
				mMomentum.SetZ(mMotherMomentum.Z()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonB[i]->Mass);
				fHistTofvsTau->Fill(mTofA,mDecayTime);
			
				mMomentum = mMomentum - mCoulombMomentum;
				SimulateDaughter2(mPosX,mPosY,mPosZ, mDecayTime, mTempHit, mMomentum, fDelayedDoubleIonB[i]);
				mTofB = mTempHit.Tof();
				// Fill spectra
				FillSpectra(mTempHit);	
				
			}
			else{
				SimulateMother(mPosX,mPosY,mPosZ, mDecayTime, mMotherMomentum, fDelayedDoubleIonMother[i]);
			
				//Apply momentum conservation for daughterA:
				mMomentum.SetX(mMotherMomentum.X()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonA[i]->Mass);
				mMomentum.SetY(mMotherMomentum.Y()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonA[i]->Mass);
				mMomentum.SetZ(mMotherMomentum.Z()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonA[i]->Mass);
			
				mMomentum = mMomentum + mCoulombMomentum;
				SimulateDaughter(mPosX,mPosY,mPosZ, mDecayTime, mTempHit, mMomentum, fDelayedDoubleIonA[i]);
				mTofA = mTempHit.Tof();
				mXA= mTempHit.X();
				mYA= mTempHit.Y();

				// Fill spectra
				FillSpectra(mTempHit);	
				mMomentum.SetX(mMotherMomentum.X()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonB[i]->Mass);
				mMomentum.SetY(mMotherMomentum.Y()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonB[i]->Mass);
				mMomentum.SetZ(mMotherMomentum.Z()/ fDelayedDoubleIonMother[i]->Mass * fDelayedDoubleIonB[i]->Mass);
				fHistTofvsTau->Fill(mTofA,mDecayTime);
			
				mMomentum = mMomentum - mCoulombMomentum;
				SimulateDaughter(mPosX,mPosY,mPosZ, mDecayTime, mTempHit, mMomentum, fDelayedDoubleIonB[i]);
				mTofB = mTempHit.Tof();
				mXB= mTempHit.X();
				mYB= mTempHit.Y();
				// Fill spectra
				FillSpectra(mTempHit);	
			}
			
			if(mDecayTime <  mMotherTof)
			{
			
				// Calcualete Pz of ion A:
			
			      	const double protonMass = 1.66053886e-27, elementaryCharge = 1.60217653e-19, momentumSi = 1.992851e-24; 
				double massA = fDelayedDoubleIonA[i]->Mass * protonMass; double massB = fDelayedDoubleIonB[i]->Mass * protonMass;
				double chargeA = fDelayedDoubleIonA[i]->Charge * elementaryCharge; double chargeB = fDelayedDoubleIonB[i]->Charge * elementaryCharge;
	
				double PzA = (fParaSpect->AccelLength * 0.01 * massA / ( mTofA * 1.e-9) - 0.5 * fParaSpect->Voltage * chargeA / ( fParaSpect->AccelLength * 0.01 ) * ( mTofA * 1.e-9)) / momentumSi;
				double PzB = (fParaSpect->AccelLength * 0.01 * massB /( mTofB * 1.e-9) - 0.5 * fParaSpect->Voltage * chargeB / ( fParaSpect->AccelLength * 0.01 ) * ( mTofB * 1.e-9)) / momentumSi;
				fPsumZ->Fill(PzA + PzB);
				fPsumX->Fill(mXA*fDelayedDoubleIonA[i]->Mass + mXB*fDelayedDoubleIonB[i]->Mass);
				fPsumY->Fill(mYA*fDelayedDoubleIonA[i]->Mass + mYB*fDelayedDoubleIonB[i]->Mass);
				
				 if( mTofA >  mConversion[1][0] &&  mTofA <  mConversion[1][mLinenumber-1])
					{
					//int index = floor( (mTofA -  mConversion[1][0]) / mDeltaConversion );
					int index=0;
					while(mTofA > mConversion[1][index] && index < mLinenumber)
					{
					  index ++;
					}
					index --;  
					  
					  
					double TauA;
					TauA = ( mTofA - mConversion[1][index] ) * ( mConversion[0][index + 1] - mConversion[0][index] ) / ( mConversion[1][index + 1] - mConversion[1][index] ) + mConversion[0][index];  
					fHistTauA->Fill( TauA );
					}
				 if( mTofB <  mConversion[2][0] &&  mTofB >  mConversion[2][mLinenumber-1])
					{
					//int index = floor( (mTofB -  mConversion[2][0]) / mDeltaConversion );	
					int index=0;
					while(mTofB < mConversion[2][index] && index < mLinenumber)
					{
					  index ++;
					}
					index --;  
					double TauB;
					TauB = ( mTofB - mConversion[2][index] ) * ( mConversion[0][index + 1] - mConversion[0][index] ) / ( mConversion[2][index + 1] - mConversion[2][index] ) + mConversion[0][index];  
					fHistTauB->Fill( TauB );					  
					}
						
				double TofA = mTofA;
				double TofB = mTofB;
				fstream filestr;
				filestr.open ("ToFs.txt", fstream::in | fstream::out | fstream::app);				
				filestr<<TofA<<"		"<<TofB<<endl;
				
				filestr.close();
				
				fstream filestr1;
				filestr1.open ("Pos.txt", fstream::in | fstream::out | fstream::app);				
				filestr1<<mXA<<"		"<<mYA<<"		"<<mXB<<"		"<<mYB<<endl;
				filestr1.close();
				
				fstream filestr2;
				filestr2.open ("Test.txt", fstream::in | fstream::out | fstream::app);				
				filestr2<<mDecayTime<<"		"<<mCoulombMomentum.Z()<<"		"<<KER<<endl;				
				filestr2.close();
				
					
			
				if(mTofA <= mTofB)
				{
					fHistTofATofB->Fill(mTofA, mTofB);
					fHistTofATofB1->Fill(mTofA, mTofB-mTofA);
				}
				else
				{
					fHistTofATofB->Fill(mTofB, mTofA);
					fHistTofATofB1->Fill(mTofA-mTofB, mTofA);
				}
			}
		}
	}
}
