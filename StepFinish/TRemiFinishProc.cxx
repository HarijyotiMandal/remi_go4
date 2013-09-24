//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This is the main processing file for the Finish step
//----------------------------------------------------------------
#include "TRemiFinishProc.h"

#include "Parameters/TRemiFinishParameter.h"
#include "../EventElement/TRemiFinishEvent.h"
#include "../EventElement/TRemiCalcEvent.h"

#include "TGo4WinCond.h"
#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"

#include "TH1.h"
#include "TH2.h"
#include "TClass.h"

#include "Riostream.h"


//***********************************************************
/**
 * \brief Principal constructor, is used in TRemiFinishFact
 */
TRemiFinishProc::TRemiFinishProc(const char* name)
		:TGo4EventProcessor(name), TRemiIncludeFunctions(FINISHCONFIG)
{
	TString hname, htitle, folder, basefolder = "Fin";
	
	cout << "**** TRemiFinishProc: Create" << endl;
	
// 	TString ohneLeerzeichen = "ohneLehrzeichen";
// 	TString mitLeerzeichen = "mit Lehrzeichen";
// 	string stringMitLeerzeichen = "mit Lehrzeichen";
// 	
// 	cout << ohneLeerzeichen << " " << mitLeerzeichen << " " << stringMitLeerzeichen <<endl;
	
	//---------------------------------------//
	// Initialise constants from Config file //
	//---------------------------------------//
	
		
	// read particle and coincidence names from cCalc.conf
 	ConfigFile CalcConf( "cCalc.conf" );	
	
	// non-coincident particles 
	TString fieldname, alternativeFieldname, basename, cname, ctitle, hxtitle, hytitle, paraname;
	TString FinInput;
	Bool_t Input;
	
	int mNumCalcIonSpecies = CalcConf.read ("calc_ions_num_species", 1);
	int mNumCalcEleSpecies = CalcConf.read ("calc_electrons_num_species", 1);
	
	//check if input species are defines in cFinish.conf
	FinInput = "fin_input_num_species" ;
	Input= fConfigFile->keyExists(FinInput.Data());
	//read number of input species from cFinish.conf
	if(Input)	
	  mNumSpecies = fConfigFile->read ("fin_input_num_species", 1);	
	//read number of output coincidence from cCalc.conf if fin_input does not exist
	else
	  mNumSpecies = CalcConf.read ("calc_output_num_species", 1);
	
	mSpeciesShortName = new TString[mNumSpecies];
	mSpeciesLongName = new string[mNumSpecies];		
	mSpeciesIdentifier = new UInt_t[mNumSpecies];
	mSpeciesType = new TString[mNumSpecies];
	
	
	for ( int i = 0; i < mNumSpecies; i++)
	{	
	  
	  //read input species properties shortnames from cFinish.conf and create hash-index from shortname
	  if(Input)	
	  {
	    basename="fin_input_species";
	  fieldname.Form( basename + "_%i_shortname", i);
	  mSpeciesShortName[i] = fConfigFile->read (fieldname.Data(), "Species"+TString(i));
	  mSpeciesIdentifier[i] = mSpeciesShortName[i].Hash();
	  }
	  //read output species properties shortnames from cCalc.conf
	  //and create hash-index from shortname if fin_input does not exist
	  else
	  {
	  basename="calc_output_species";	  
	  fieldname.Form( basename + "_%i_shortname", i);
	  mSpeciesShortName[i] = CalcConf.read (fieldname.Data(), "Species"+TString(i));
	  mSpeciesIdentifier[i] = mSpeciesShortName[i].Hash();
	  }
	  
// 	  basename="calc_output_species";
// 	  fieldname.Form( basename + "_%i_shortname", i);
// 	  mSpeciesShortName[i] = CalcConf.read (fieldname.Data(), "Species"+TString(i));
// 	  mSpeciesIdentifier[i] = mSpeciesShortName[i].Hash();
	      
	 //Identify particles defined in calc step with hash-index of particles in calc-output shortname. 
	 //Then copy long name and particle type from definition in calc step. 
     
	      for ( int j = 0; j < mNumCalcIonSpecies; j++)
	      {
		basename="calc_ions_species";
		fieldname.Form(basename + "_%i_shortname", j);
		if ( mSpeciesIdentifier[i] == CalcConf.read (fieldname.Data(), "Species"+TString(j)).Hash() )
		{
		  fieldname.Form(basename + "_%i_longname", j);
		  alternativeFieldname.Form("Ion %i", j);
		  mSpeciesLongName[i] =  CalcConf.read <std::string>(fieldname.Data(), alternativeFieldname.Data() );
		  mSpeciesType[i] = "ion";
		}	
	      }
	      
	      for ( int j = 0; j < mNumCalcEleSpecies; j++)
	      {
		basename="calc_electrons_species";
		fieldname.Form(basename + "_%i_shortname", j);
		if ( mSpeciesIdentifier[i] == CalcConf.read (fieldname.Data(), "Species"+TString(j)).Hash() )
		{
		  fieldname.Form(basename + "_%i_longname", j);
		  alternativeFieldname.Form("Electron %i", j);
		  mSpeciesLongName[i] =  CalcConf.read <std::string>(fieldname.Data(), alternativeFieldname.Data() );
		  mSpeciesType[i] = "ele";
		}	
	      }
	      
	      
	}
	    
	    
	// coincidences
	
	int mNumCalcCoincidences = CalcConf.read ("calc_num_coincidences", 1);
	
	//check if input coincidences are defines in cFinish.conf
	FinInput = "fin_input_num_coincidences" ;
	Input= fConfigFile->keyExists(FinInput.Data());
	//read number of input coincidence from cFinish.conf
	if(Input)	
	  mNumCoincidences = fConfigFile->read ("fin_input_num_coincidences", 1);
	//read number of output coincidence from cCalc.conf if fin_input does not exist
	else
	  mNumCoincidences = CalcConf.read ("calc_output_num_coincidences", 1);
	
// 	mNumCoincidences = CalcConf.read ("calc_output_num_coincidences", 1);
	mCoincidencesShortName = new TString[mNumCoincidences];
	mCoincidencesLongName = new string[mNumCoincidences];	
	mCoincidencesIdentifier = new UInt_t[mNumCoincidences];
	mCoincidencesNumParticles = new int[mNumCoincidences];	
	mCoincidencesNumIons = new int[mNumCoincidences];	
	mCoincidencesNumElectrons = new int[mNumCoincidences];	
	mCoincidencesParticlesShortName = new TString*[mNumCoincidences];	
	mCoincidencesParticlesLongName = new string*[mNumCoincidences];
	mCoincidencesParticlesIdentifier = new UInt_t*[mNumCoincidences];
	mCoincidencesParticlesType = new TString*[mNumCoincidences];
	

	
	
	
	for ( int i = 0; i < mNumCoincidences; i++)
	{	
	  
	//read input coincidence properties shortnames from cFinish.conf and create hash-index from shortname
	if(Input)	
	{
	  basename="fin_input_coincidence";
	fieldname.Form( basename + "_%i_shortname", i);
	mCoincidencesShortName[i] = fConfigFile->read (fieldname.Data(), "Coinc"+TString(i));
	mCoincidencesIdentifier[i] = mCoincidencesShortName[i].Hash();
	}
	//read output coincidence properties shortnames from cCalc.conf
	//and create hash-index from shortname if fin_input does not exist
	else
	{
	basename="calc_output_coincidence";	  
	fieldname.Form( basename + "_%i_shortname", i);
	mCoincidencesShortName[i] = CalcConf.read (fieldname.Data(), "Coinc"+TString(i));
	mCoincidencesIdentifier[i] = mCoincidencesShortName[i].Hash();
	}

// 	      basename="calc_output_coincidence";
// 	      fieldname.Form( basename + "_%i_shortname", i);
// 	      mCoincidencesShortName[i] = CalcConf.read (fieldname.Data(), "Coincidences"+TString(i));
// 	      mCoincidencesIdentifier[i] = mCoincidencesShortName[i].Hash();  
	      
	 //Identify coincidences defined in calc step with hash-index of particles in calc-output shortname. 
	 //Then copy long name as well as number of particles in coincidence from definition in calc step.
	      for ( int j = 0; j < mNumCalcCoincidences; j++)
	      {
		basename="calc_coinc";
		fieldname.Form(basename + "_%i_shortname", j);
		if ( mCoincidencesIdentifier[i] == CalcConf.read (fieldname.Data(), "Coincidences"+TString(j)).Hash() )
		{
		  fieldname.Form(basename + "_%i_longname", j);
		  alternativeFieldname.Form("Coincidences %i", j);
		  mCoincidencesLongName[i] = CalcConf.read <std::string>(fieldname.Data(), alternativeFieldname.Data() );
		  fieldname.Form(basename + "_%i_num_particles", j);
		  mCoincidencesNumParticles[i] =  CalcConf.read (fieldname.Data(), 1);
		  
		  
	//Create properties like shortname, longname, hash-index 	
	//and particle type for all particles in every coincidence defines in calc-output
		  
	 	  mCoincidencesParticlesShortName[i] = new TString[mCoincidencesNumParticles[i]];
         	  mCoincidencesParticlesLongName[i] = new string[mCoincidencesNumParticles[i]];
		  mCoincidencesParticlesIdentifier[i]= new UInt_t[mCoincidencesNumParticles[i]];
         	  mCoincidencesParticlesType[i] = new TString[mCoincidencesNumParticles[i]];
		  
		  mCoincidencesNumIons[i] = 0;
		  mCoincidencesNumElectrons[i] = 0;
		  
		  for ( int k = 0; k < mCoincidencesNumParticles[i]; k++)
		  {
		   fieldname.Form(basename + "_%i_particle", j);
		   fieldname.Form(fieldname + "_%i_shortname", k);
		    mCoincidencesParticlesShortName[i][k] = CalcConf.read (fieldname.Data(), "CoincidencesParticles"+TString(k));
	            mCoincidencesParticlesIdentifier[i][k] = mCoincidencesParticlesShortName[i][k].Hash();  
		    
		   for ( int l = 0; l < mNumCalcIonSpecies; l++)
		   {
		    fieldname.Form("calc_ions_species_%i_shortname", l);
		    if ( mCoincidencesParticlesIdentifier[i][k] == CalcConf.read (fieldname.Data(), "Species"+TString(j)).Hash() )
		    {
		      fieldname.Form("calc_ions_species_%i_longname", l);
		      alternativeFieldname.Form("Ion %i", l);
		      mCoincidencesParticlesLongName[i][k] = CalcConf.read <std::string>(fieldname.Data(), alternativeFieldname.Data() );
		      mCoincidencesParticlesType[i][k] = "ion";
		      mCoincidencesNumIons[i] = mCoincidencesNumIons[i] +1;
		    }
		   }
		   
		   for ( int l = 0; l < mNumCalcEleSpecies; l++)
		   {
		    fieldname.Form("calc_electrons_species_%i_shortname", l);
		    if ( mCoincidencesParticlesIdentifier[i][k] == CalcConf.read (fieldname.Data(), "Species"+TString(j)).Hash() )
		    {
		      fieldname.Form("calc_electrons_species_%i_longname", l);
		      alternativeFieldname.Form("Electron %i", l);
		      mCoincidencesParticlesLongName[i][k] = CalcConf.read <std::string>(fieldname.Data(), alternativeFieldname.Data() );
		      mCoincidencesParticlesType[i][k] = "ele";
		      mCoincidencesNumElectrons[i] = mCoincidencesNumElectrons[i] + 1;
		    }
		   }
		   
		  }

		}	
	      }
	}
	
	
// 	here you can read any other property from the Finish.conf config file
	
	cout << "**** TRemiFinishProc: Loaded configuration settings" << endl;

	
	
	//------------------------//
	// Creation of parameters //
	//------------------------//
	 basefolder = "Fin";
	
	fParaFinish = MakeParam<TRemiFinishParameter> ("Par finish", "Finish");
	cout << "**** TRemiFinishProc: Created parameter object 'Par finish'" << endl;
	
	//------------------------//
	// Creation of Histograms //
	//------------------------//
	
	TString Particle = "ions", BinsName, MinName, MaxName;
	Int_t HistMomBins, HistMomSumBins, HistEnergyBins, HistEtotBins, HistDelayBins, HistThetaBins, HistPhiBins;
	Float_t HistMomMin, HistMomSumMin, HistEnergyMin, HistEtotMin, HistDelayMin, HistThetaMin, HistPhiMin;
	Float_t HistMomMax, HistMomSumMax, HistEnergyMax, HistEtotMax, HistDelayMax, HistThetaMax, HistPhiMax;
	
	folder = basefolder + "/numbers";
	
	fHistNumParticles = MakeH1<TH1I>("NumParticles", "Number of particles per Event", "fin_hist_numbers_max", "null", "fin_hist_numbers_max", folder);
	fHistNumCoincidences = MakeH1<TH1I>("NumCoincidences", "Number of coincidences per Event", "fin_hist_numbers_max", "null", "fin_hist_numbers_max", folder);
	
	folder = basefolder + "/asym";	
	fHistAsymEleEnergy = MakeH1<TH1F>("AsymEleEnergy", "Electron asymmetry as function of energy", "fin_hist_electron_energy_bins", "fin_hist_electron_energy_min", "fin_hist_electron_energy_max", folder, "Energy (eV)");
		
	// create any histograms here. Please not that you have to define them in the .h file!
	// Duplicate hnames in calc will cause segmentation faults. Name histograms with suffix _fin to be save!
	
	
	//Create histogreams of non-coincident particles from calc-step output
	fHistPz = std::vector<TH1I*>(mNumSpecies);
	fHistPx = std::vector<TH1I*>(mNumSpecies);
	fHistPy = std::vector<TH1I*>(mNumSpecies);
	fHistEn = std::vector<TH1I*>(mNumSpecies);
	fHistDelay = std::vector<TH1I*>(mNumSpecies);
	for ( int i = 0; i < mNumSpecies; i++)
	{
		basename = "fin_";
		
		if (mSpeciesType[i] == "ion")
			Particle = "ions";
		else 
			Particle = "electrons";
		
		BinsName = basename + Particle + "_hist_mom_bins";
		HistMomBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename + Particle + "_hist_mom_min";
		HistMomMin = fConfigFile->read(MinName.Data(), -50.);
		MaxName = basename + Particle + "_hist_mom_max";
		HistMomMax = fConfigFile->read(MaxName.Data(), 50.);
		BinsName = basename + Particle + "_hist_energy_bins";
		HistEnergyBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename + Particle + "_hist_energy_min";
		HistEnergyMin = fConfigFile->read(MinName.Data(), 0.);
		MaxName = basename + Particle + "_hist_energy_max";
		HistEnergyMax = fConfigFile->read(MaxName.Data(), 50.);
		BinsName = basename + "hist_delay_bins";
		HistDelayBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename +  "hist_delay_min";
		HistDelayMin = fConfigFile->read(MinName.Data(), -100.);
		MaxName = basename + "hist_delay_max";
		HistDelayMax = fConfigFile->read(MaxName.Data(), 100.);
		
		//Momentum and energy histograms
		folder = basefolder + "/particles/" + mSpeciesShortName[i] + "/mom/";
		hname = "Pz_fin_" + mSpeciesShortName[i];
		htitle = "Pz of "+ mSpeciesLongName[i] + " ";
		fHistPz[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Pz (a.u.)");
	
		folder = basefolder + "/particles/" + mSpeciesShortName[i] + "/mom/";;
		hname = "Px_fin_" + mSpeciesShortName[i];
		htitle = "Px of "+ mSpeciesLongName[i] + " ";
		fHistPx[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Px (a.u.)");
	
		folder = basefolder + "/particles/" + mSpeciesShortName[i] + "/mom/";;
		hname = "Py_fin_" + mSpeciesShortName[i];
		htitle = "Py of "+ mSpeciesLongName[i] + " ";
		fHistPy[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Py (a.u.)");
		
		folder = basefolder + "/particles/" + mSpeciesShortName[i] + "/mom/";;
		hname = "En_fin_" + mSpeciesShortName[i];
		htitle = "Energy of "+ mSpeciesLongName[i] + " ";
		fHistEn[i] = MakeH1<TH1I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "En (eV)");
		
		
		//Delay related histograms		
		folder = basefolder + "/particles/" + mSpeciesShortName[i] + "/delay/";
		hname = "CtsVsDelay_fin_" + mSpeciesShortName[i];
		htitle = "Counts vs. Delay of "+ mSpeciesLongName[i] + " ";
		fHistDelay[i] = MakeH1<TH1I>(hname, htitle, HistDelayBins, HistDelayMin, HistDelayMax, folder, "En (eV)");

	}	
			
	
	//Create histograms of coincidences from calc-step output
	fHistPzSum = std::vector<TH1I*>(mNumCoincidences);
	fHistPxSum = std::vector<TH1I*>(mNumCoincidences);
	fHistPySum = std::vector<TH1I*>(mNumCoincidences);
	fHistEtot = std::vector<TH1I*>(mNumCoincidences);
 	fHistKER = std::vector<TH1I*>(mNumCoincidences);
 	fHistKERvsEeTot = std::vector<TH2I*>(mNumCoincidences);
	
 	fHistDeltaPhi = std::vector<TH1I*>(mNumCoincidences);
	
 	fHistDelayCoinc = std::vector<TH1I*>(mNumCoincidences);
 	fHistKERvsDelay = std::vector<TH2I*>(mNumCoincidences);
	
	//Create histograms of single particle in coinc.
    	fHistPzSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPxSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPySingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistEnSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistThetaSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPhiSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
 	fHistThetaVsPhiSingle = std::vector< std::vector<TH2I*> >(mNumCoincidences);
	
	//MFPAD for perpendicular transitions
 	fHistMFPADzxPer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADxyPer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADyzPer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADthetaPer = std::vector< std::vector<TH1I*> >(mNumCoincidences);
 	fHistMFPADphiPer = std::vector< std::vector<TH1I*> >(mNumCoincidences);
 	fHistMFPADthetaVsDelayPer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADthetaVsEePer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADthetaVsKERPer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADphiVsDelayPer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADphiVsEePer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADphiVsKERPer = std::vector< std::vector<TH2I*> >(mNumCoincidences);
	
	//MFPAD for parallel transitions
 	fHistMFPADzxPar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADxyPar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADyzPar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADthetaPar = std::vector< std::vector<TH1I*> >(mNumCoincidences);
 	fHistMFPADphiPar = std::vector< std::vector<TH1I*> >(mNumCoincidences);
 	fHistMFPADthetaVsDelayPar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADthetaVsEePar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADthetaVsKERPar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADphiVsDelayPar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADphiVsEePar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
 	fHistMFPADphiVsKERPar = std::vector< std::vector<TH2I*> >(mNumCoincidences);
	
	//Create histograms of single particle vs. sum property	
    	fHistDeltaPhiVsPz = std::vector< std::vector<TH2I*> >(mNumCoincidences);
	
	
	for ( int i = 0; i < mNumCoincidences; i++)
	{
	  
	  	basename = "fin_";			
		Particle = "ions";
	  
		BinsName = basename + Particle + "_hist_mom_sum_bins";
		HistMomSumBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename + Particle + "_hist_mom_sum_min";
		HistMomSumMin = fConfigFile->read(MinName.Data(), -15.);
		MaxName = basename + Particle + "_hist_mom_sum_max";
		HistMomSumMax = fConfigFile->read(MaxName.Data(), 15.);
		
		BinsName = basename + "hist_total_energy_bins";
		HistEtotBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename + "hist_total_energy_min";
		HistEtotMin = fConfigFile->read(MinName.Data(), 0.);
		MaxName = basename + "hist_total_energy_max";
		HistEtotMax = fConfigFile->read(MaxName.Data(), 40.);
		
		BinsName = basename + Particle + "_hist_energy_bins";
		HistEnergyBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename + Particle + "_hist_energy_min";
		HistEnergyMin = fConfigFile->read(MinName.Data(), 0.);
		MaxName = basename + Particle + "_hist_energy_max";
		HistEnergyMax = fConfigFile->read(MaxName.Data(), 50.);
		
		BinsName = basename + "hist_delay_bins";
		HistDelayBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename +  "hist_delay_min";
		HistDelayMin = fConfigFile->read(MinName.Data(), -100.);
		MaxName = basename + "hist_delay_max";
		HistDelayMax = fConfigFile->read(MaxName.Data(), 100.);
				
		BinsName = basename + "hist_phi_bins";
		HistPhiBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename +  "hist_phi_min";
		HistPhiMin = fConfigFile->read(MinName.Data(), 0.);
		MaxName = basename + "hist_phi_max";
		HistPhiMax = fConfigFile->read(MaxName.Data(), 360.);
		
		
		// Energy and momentum Sum related Histograms
		folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/sum/";
		hname = "Pz_sum_fin_" + mCoincidencesShortName[i];
		htitle = "Pz_sum_ "+ mCoincidencesLongName[i];
		fHistPzSum[i] = MakeH1<TH1I>(hname, htitle,  HistMomSumBins, HistMomSumMin, HistMomSumMax, folder, "Pz_sum (a.u.)");
		
		hname = "Px_sum_fin_" + mCoincidencesShortName[i];
		htitle = "Px_sum_ "+ mCoincidencesLongName[i];
		fHistPxSum[i] = MakeH1<TH1I>(hname, htitle,  HistMomSumBins, HistMomSumMin, HistMomSumMax, folder, "Px_sum (a.u.)");
		
		hname = "Py_sum_fin_" + mCoincidencesShortName[i];
		htitle = "Py_sum_ "+ mCoincidencesLongName[i];
		fHistPySum[i] = MakeH1<TH1I>(hname, htitle,  HistMomSumBins, HistMomSumMin, HistMomSumMax, folder, "Py_sum (a.u.)");
			
		hname = "E_tot_fin_" + mCoincidencesShortName[i];
		htitle = "Total energy of all particles "+ mCoincidencesLongName[i];
		fHistEtot[i] = MakeH1<TH1I>(hname, htitle, HistEtotBins, HistEtotMin, HistEtotMax, folder, "E_tot (eV)");
		
	        if (mCoincidencesNumIons[i] + mCoincidencesNumElectrons[i] ==2)
		{
		  hname = "Deta_Phi_fin_" + mCoincidencesShortName[i];
		  htitle = "Delta Phi in two particle coinc "+ mCoincidencesLongName[i];
		  fHistDeltaPhi[i] = MakeH1<TH1I>(hname, htitle, 2*HistPhiBins, -HistPhiMax, HistPhiMax, folder, "E_tot (eV)");
		}
		
		if (mCoincidencesNumIons[i] >0)
		{
		  hname = "KER_fin_" + mCoincidencesShortName[i];
		  htitle = "Total energy of all ions (KER) "+ mCoincidencesLongName[i];
		  fHistKER[i] = MakeH1<TH1I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "KER (eV)");	
		}
		
		if (mCoincidencesNumIons[i] >0 && mCoincidencesNumElectrons[i] >0 )	
		{
		  hname = "KERvsEeTot_fin_" + mCoincidencesShortName[i];
		  htitle = "KER vs. total energy of electrons "+ mCoincidencesLongName[i];
		  fHistKERvsEeTot[i] = MakeH2<TH2I>(hname, htitle, HistEtotBins, HistEtotMin, HistEtotMax, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "E_e tot (eV)", "KER (eV)");	
		}
		
		//Delay related Histograms
		folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/delay/";
		hname = "CoincVsDelay_fin_" + mCoincidencesShortName[i];
		htitle = "Events vs Delay in "+ mCoincidencesLongName[i];
		fHistDelayCoinc[i] = MakeH1<TH1I>(hname, htitle, HistDelayBins, HistDelayMin, HistDelayMax, folder, "Pump-drobe-delay (fs)");	
		
		if (mCoincidencesNumIons[i] >0)
		{
		  hname = "KERvsDelay_fin_" + mCoincidencesShortName[i];
		  htitle = "KER vs. pump-probe-delay in "+ mCoincidencesLongName[i];
		  fHistKERvsDelay[i] = MakeH2<TH2I>(hname, htitle, HistDelayBins, HistDelayMin, HistDelayMax, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "Pump-probe-delay (fs)", "KER (eV)");	
		}
		
		
		
		//Create histograms of single particles in coincidences from calc-step output		
		fHistPzSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistPxSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistPySingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistEnSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistThetaSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistPhiSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistThetaVsPhiSingle[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		
		//MFPAD for perpendicular transitions		
		fHistMFPADzxPer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADxyPer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADyzPer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaPer[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiPer[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaVsDelayPer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaVsEePer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaVsKERPer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiVsDelayPer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiVsEePer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiVsKERPer[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		
		//MFPAD for parallel transitions		
		fHistMFPADzxPar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADxyPar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADyzPar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaPar[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiPar[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaVsDelayPar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaVsEePar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADthetaVsKERPar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiVsDelayPar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiVsEePar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		fHistMFPADphiVsKERPar[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);
		
		//Create histograms of single particle vs. sum property
		fHistDeltaPhiVsPz[i] = std::vector<TH2I*>(mCoincidencesNumParticles[i]);

		for ( int j = 0; j < mCoincidencesNumParticles[i]; j++)
		{
 		
		if (mCoincidencesParticlesType[i][j] == "ion")
			  Particle = "ions";
		  else 
			  Particle = "electrons";
		  
		  basename = "fin_";
				  
		  BinsName = basename + Particle + "_hist_mom_bins";
		  HistMomBins = fConfigFile->read(BinsName.Data(), 100);
		  MinName = basename + Particle + "_hist_mom_min";
		  HistMomMin = fConfigFile->read(MinName.Data(), -50.);
		  MaxName = basename + Particle + "_hist_mom_max";
		  HistMomMax = fConfigFile->read(MaxName.Data(), 50.);
		  
		  BinsName = basename + Particle + "_hist_energy_bins";
		  HistEnergyBins = fConfigFile->read(BinsName.Data(), 100);
		  MinName = basename + Particle + "_hist_energy_min";
		  HistEnergyMin = fConfigFile->read(MinName.Data(), 0.);
		  MaxName = basename + Particle + "_hist_energy_max";
		  HistEnergyMax = fConfigFile->read(MaxName.Data(), 50.);
		  
		  BinsName = basename + "hist_theta_bins";
		  HistThetaBins = fConfigFile->read(BinsName.Data(), 100);
		  MinName = basename +  "hist_theta_min";
		  HistThetaMin = fConfigFile->read(MinName.Data(), -1.);
		  MaxName = basename + "hist_theta_max";
		  HistThetaMax = fConfigFile->read(MaxName.Data(), 1.);
		  
		  BinsName = basename + "hist_phi_bins";
		  HistPhiBins = fConfigFile->read(BinsName.Data(), 100);
		  MinName = basename +  "hist_phi_min";
		  HistPhiMin = fConfigFile->read(MinName.Data(), 0.);
		  MaxName = basename + "hist_phi_max";
		  HistPhiMax = fConfigFile->read(MaxName.Data(), 360.);
		  
		  
		  //momentum sum and energy related histograms
		  folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/mom/";
			  
		  hname = "Pz_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Pz "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistPzSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Pz (a.u.)");
	
		  hname = "Px_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Px "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistPxSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Px (a.u.)");
		  
		  hname = "Py_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Py "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistPySingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Py (a.u.)");
	
		  hname = "En_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Energy "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistEnSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "En (eV)");
	
		  
		  //angular distribution related histograms
		  folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/angle/";

		  hname = "Theta_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Theta in labframe"+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistThetaSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Cos(Theta)");
		  
		  hname = "Phi_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Phi in labframe"+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistPhiSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistPhiBins, HistPhiMin, HistPhiMax, folder, "Phi [deg]");
		  
		  hname = "Theta_vs_phi_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Theta vs. Phi in labframe"+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistThetaVsPhiSingle[i][j] = MakeH2<TH2I>(hname, htitle, HistPhiBins, HistPhiMin, HistPhiMax, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Phi (deg)", "Theta (rad)");
	
		  //MFPADS only make sense for 2-particle coinc consisting of 1 ele and 1 ion. 
		  //Histo is only created for electron.
		  if(mCoincidencesNumIons[i] ==1 && mCoincidencesNumElectrons[i] == 1 && mCoincidencesParticlesType[i][j] == "ele")
		  {
		    folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/MFPAD_perpendicular/";

		    hname = "MFPADzxPer_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD zx momenta of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADzxPer[i][j] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "P_z (a.u.)", "P_x (a.u.)");
		    
		    hname = "MFPADxyPer_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD xy momenta of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADxyPer[i][j] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "P_x (a.u.)", "P_y (a.u.)");
		    
		    hname = "MFPADyzPer_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD yz momenta of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADyzPer[i][j] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "P_y (a.u.)", "P_z (a.u.)");
		  
		    hname = "MFPADthetaPer_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaPer[i][j] = MakeH1<TH1I>(hname, htitle, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Cos(Theta)");
		 
		    hname = "MFPADphiPer_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD phi of ele mom"+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i] + ". 0Deg is parallel to z.";
		    fHistMFPADphiPer[i][j] = MakeH1<TH1I>(hname, htitle, HistPhiBins, HistPhiMin, HistPhiMax, folder, "Phi [deg]");
		  
		    hname = "MFPADthetaPer_vs_delay_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaVsDelayPer[i][j] = MakeH2<TH2I>(hname, htitle, HistDelayBins, HistDelayMin, HistDelayMax, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Pump-drobe-delay (fs)", "Cos(Theta)");
		 
		    hname = "MFPADthetaPer_vs_Ee_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom vs. electron energy of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaVsEePer[i][j] = MakeH2<TH2I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, HistThetaBins, HistThetaMin, HistThetaMax, folder, "E_e [eV]", "Cos(Theta)");
		 
		    hname = "MFPADthetaPer_vs_KER_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom vs. ion energy of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaVsKERPer[i][j] = MakeH2<TH2I>(hname, htitle, 100, 0, 4, HistThetaBins, HistThetaMin, HistThetaMax, folder, "KER [eV]", "Cos(Theta)");
		 
		    
		    
		    folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/MFPAD_parallel/";

		    hname = "MFPADzxPar_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD zx momenta of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADzxPar[i][j] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "P_z (a.u.)", "P_x (a.u.)");
		    
		    hname = "MFPADxyPar_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD xy momenta of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADxyPar[i][j] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "P_x (a.u.)", "P_y (a.u.)");
		    
		    hname = "MFPADyzPar_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD yz momenta of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADyzPar[i][j] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, HistMomBins, HistMomMin, HistMomMax, folder, "P_y (a.u.)", "P_z (a.u.)");
		  
		    hname = "MFPADthetaPar_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaPar[i][j] = MakeH1<TH1I>(hname, htitle, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Cos(Theta)");
		 
		    hname = "MFPADphiPar_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD phi of ele mom"+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADphiPar[i][j] = MakeH1<TH1I>(hname, htitle, HistPhiBins, HistPhiMin, HistPhiMax, folder, "Phi [deg]");
		  
		    hname = "MFPADthetaPar_vs_delay_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaVsDelayPar[i][j] = MakeH2<TH2I>(hname, htitle, HistDelayBins, HistDelayMin, HistDelayMax, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Pump-drobe-delay (fs)", "Cos(Theta)");
		 
		    hname = "MFPADthetaPar_vs_Ee_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom vs. electron energy of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaVsEePar[i][j] = MakeH2<TH2I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, HistThetaBins, HistThetaMin, HistThetaMax, folder, "E_e [eV]", "Cos(Theta)");
		 
		    hname = "MFPADthetaPar_vs_KER_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		    htitle = "MFPAD theta between molecular axis and ele mom vs. ion energy of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		    fHistMFPADthetaVsKERPar[i][j] = MakeH2<TH2I>(hname, htitle, 100, 0, 4, HistThetaBins, HistThetaMin, HistThetaMax, folder, "KER [eV]", "Cos(Theta)");
		 
		  }
		  
		  //vs sum histograms
		  folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/vsSum/";
		  
		  hname = "DeltaPhi_vs_Pz_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "DeltaPhi vs. Pz of "+ mCoincidencesParticlesLongName[i][j] + " in "  + mCoincidencesLongName[i];
		  fHistDeltaPhiVsPz[i][j] = MakeH2<TH2I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax,  HistPhiBins, -HistPhiMax, HistPhiMax, folder, "Pz (a.u.)", "Phi (deg)");
	
		}
		
	}	
	
	cout << "**** TRemiFinishProc: Created Histograms" << endl;
	
	// ---------------------- //
	// Creation of conditions //
	// ---------------------- //
	
	// Create any conditions here. Please not that you have to define them in the .h file!
	
	
	
	// Conditions that act on energy or momentum sum
	
	fConPzSum = std::vector<TGo4WinCond*>(mNumCoincidences);
	fConPxSum = std::vector<TGo4WinCond*>(mNumCoincidences);
	fConPySum = std::vector<TGo4WinCond*>(mNumCoincidences);
	fConEtot = std::vector<TGo4WinCond*>(mNumCoincidences);
	fConKERvsEeTot = std::vector<TGo4PolyCond*>(mNumCoincidences);
	fConDelayCoinc = std::vector<TGo4WinCond*>(mNumCoincidences);
	
			
	fConPzSingle = std::vector< std::vector<TGo4WinCond*> >(mNumCoincidences);
	fConPxSingle = std::vector< std::vector<TGo4WinCond*> >(mNumCoincidences);
	fConPySingle = std::vector< std::vector<TGo4WinCond*> >(mNumCoincidences);
	fConArrayEnSingle = std::vector< std::vector<TGo4CondArray*> > (mNumCoincidences);
	fConEnSingle = std::vector< std::vector<TGo4WinCond*> >(mNumCoincidences);
	fConThetaSingle =  std::vector< std::vector<TGo4WinCond*> >(mNumCoincidences);
	fConPhiSingle =  std::vector< std::vector<TGo4WinCond*> >(mNumCoincidences);
	

	MinName = basename + "hist_total_energy_min";
	HistEtotMin = fConfigFile->read(MinName.Data(), 0.);
	MaxName = basename + "hist_total_energy_max";
	HistEtotMax = fConfigFile->read(MaxName.Data(), 40.);
	MinName = basename + Particle + "_hist_energy_min";
	HistEnergyMin = fConfigFile->read(MinName.Data(), 0.);
	MaxName = basename + Particle + "_hist_energy_max";
	HistEnergyMax = fConfigFile->read(MaxName.Data(), 50.);
	  		
	for ( int i = 0; i < mNumCoincidences; i++)
	{	
	  
	  //P sum and energy related conditions
	 folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/sum/";
	 
	  cname = "c_PzSum_fin_" + mCoincidencesShortName[i];
	  ctitle = "Condition on Z momentum conservation for " + mCoincidencesLongName[i];
	  hname = "Pz_sum_fin_" + mCoincidencesShortName[i];
	  fConPzSum[i] = MakeWinCon(cname, ctitle, hname, folder);
	  
	  cname = "c_PxSum_fin_" + mCoincidencesShortName[i];
	  ctitle = "Condition on X momentum conservation for " + mCoincidencesLongName[i];
	  hname = "Px_sum_fin_" + mCoincidencesShortName[i];
	  fConPxSum[i] = MakeWinCon(cname, ctitle, hname, folder);
	  
	  cname = "c_PySum_fin_" + mCoincidencesShortName[i];
	  ctitle = "Condition on Y momentum conservation for " + mCoincidencesLongName[i];
	  hname = "Py_sum_fin_" + mCoincidencesShortName[i];
	  fConPySum[i] = MakeWinCon(cname, ctitle, hname, folder);
	  
	  cname = "c_E_tot_fin_" + mCoincidencesShortName[i];
	  ctitle = "Condition on total energy for " + mCoincidencesLongName[i];
	  hname = "E_tot_fin_" + mCoincidencesShortName[i];
	  fConEtot[i] = MakeWinCon(cname, ctitle, hname, folder);
	  
	  if (mCoincidencesNumIons[i] >0 && mCoincidencesNumElectrons[i] >0 )	
	  {
	    cname = "c_KERvsEeTot_fin_" + mCoincidencesShortName[i];
	    ctitle  = "KER vs. total energy of electrons condition "+ mCoincidencesLongName[i];
	    hname = "KERvsEeTot_fin_" + mCoincidencesShortName[i];
	    
	    Double_t xvalues[5] = {HistEtotMin, HistEtotMin, HistEtotMax, HistEtotMax, HistEtotMin};
	    Double_t yvalues[5] = {HistEnergyMin, HistEnergyMax, HistEnergyMax, HistEnergyMin, HistEnergyMin};
	    fConKERvsEeTot[i] = MakePolyCon(cname, ctitle, 5, xvalues, yvalues, hname, folder);
	  }
	  
	  //Delay related conditions
	  folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/delay/";	  
	  
	  cname = "c_CoincVsDelay_fin_" + mCoincidencesShortName[i];
	  htitle = "Condition on delay in "+ mCoincidencesLongName[i];
	  hname = "CoincVsDelay_fin_" + mCoincidencesShortName[i];
	  fConDelayCoinc[i] = MakeWinCon(cname, ctitle, hname, folder);
	  
	  
	  //Create condtion of single particles in coincidences from calc-step output		
	  fConPzSingle[i] = std::vector<TGo4WinCond*>(mCoincidencesNumParticles[i]);
	  fConPxSingle[i] = std::vector<TGo4WinCond*>(mCoincidencesNumParticles[i]);
	  fConPySingle[i] = std::vector<TGo4WinCond*>(mCoincidencesNumParticles[i]);
	  fConArrayEnSingle[i] = std::vector<TGo4CondArray*> (mCoincidencesNumParticles[i]);
	  fConEnSingle[i] = std::vector<TGo4WinCond*>(mCoincidencesNumParticles[i]);
	  fConThetaSingle[i] = std::vector<TGo4WinCond*>(mCoincidencesNumParticles[i]);
	  fConPhiSingle[i] = std::vector<TGo4WinCond*>(mCoincidencesNumParticles[i]);
	  
	  for ( int j = 0; j < mCoincidencesNumParticles[i]; j++)
	  {
	    
	    
	    //Momentum and energy related conditions
	    folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/mom/";
	    
	    cname = "c_Pz_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Condition on Z momentum of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "Pz_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConPzSingle[i][j] = MakeWinCon(cname, ctitle, hname, folder);
	    
	    cname = "c_Px_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Condition on X momentum of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "Px_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConPxSingle[i][j] = MakeWinCon(cname, ctitle, hname, folder);
	    
	    cname = "c_Py_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Condition on Y momentum of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "Py_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConPySingle[i][j] = MakeWinCon(cname, ctitle, hname, folder);
	    
	    cname = "c_Array_en_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Array condition on energy of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "En_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConArrayEnSingle[i][j] = MakeWinConArray(cname, 5, hname, folder);
	    
	    
	    cname = "c_En_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Condition on energy of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "En_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConEnSingle[i][j] = MakeWinCon(cname, ctitle, hname, folder);

	    //Lab-frame angular distribution related conditions
	    	    folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/angle/";
	    
	    cname = "c_Theta_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Condition on Theta of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "Theta_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConThetaSingle[i][j] = MakeWinCon(cname, ctitle, hname, folder);
	    
	    cname = "c_Phi_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Condition on Theta of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "Phi_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConPhiSingle[i][j] = MakeWinCon(cname, ctitle, hname, folder);
	  }

	}
	
	cout << "**** TRemiFinishProc: Created Conditions" << endl;
	
	// Enable rescaling of Fill 'n' Go histograms
	EnableRescaleFillToHist();
	
}
//***********************************************************
TRemiFinishProc::TRemiFinishProc()
        : TGo4EventProcessor("RemiFinishishProc"),fInput(0)
{
}
//***********************************************************
TRemiFinishProc::~TRemiFinishProc()
{
}
//***********************************************************

/**
 * \brief Check Event Class
 */
Bool_t TRemiFinishProc::CheckEventClass(TClass* fl)
{
   return fl->InheritsFrom(TRemiFinishEvent::Class());
}

/**
 * \brief Event processor
 *
 * This functions is called once for every event
 */
Bool_t TRemiFinishProc::BuildEvent(TGo4EventElement* dest)
{
	Bool_t valid=0; // Have a valid output event?
	
	fInput  = (TRemiCalcEvent*) GetInputEvent();
	fOutput = dynamic_cast<TRemiFinishEvent*> (dest);

	// Plotting No. of particles and coincidences
	fHistNumParticles->Fill(fInput->fParticles.size());
	fHistNumCoincidences->Fill(fInput->fCoincidences.size());
	
	if (fInput->IsValid())
	{
	  
	  
	  //-----------------------------------------------------------------//
	  // Loop through all non-coincident particles passed from Calc step //
	  //-----------------------------------------------------------------//
	  
	  for (UInt_t i=0; i<fInput->fParticles.size(); i++)
	  {					
	    for (int j = 0; j < mNumSpecies; j++)
	    {
	      // Identify input particles by their hash-index and assign to correct histogram
	      if (fInput->fParticles[i].GetIdentifier() == mSpeciesIdentifier[j])
	      {
		
		//Fill energy and momentum related histos
		fHistPz[j]->Fill( fInput->fParticles[i].Mom().Z() );
		fHistPx[j]->Fill( fInput->fParticles[i].Mom().X() );
		fHistPy[j]->Fill( fInput->fParticles[i].Mom().Y() );
		fHistEn[j]->Fill( fInput->fParticles[i].Energy() );
		
		//Fill delay related histograms
		fHistDelay[j]->Fill( fInput->fDelayValue );
	      }
	    }
	  }
	  


	  
	  //-------------------------------------------------------------//
	  // Loop through all coincident particles passed from Calc step //
	  //-------------------------------------------------------------//
	  

	  
	  //Loop through all coincidences
	  for (UInt_t i=0; i<fInput->fCoincidences.size(); i++)
	  {
	    
	  // Identify input coincidences by their hash-index and assign to correct histogram
	    for (int j = 0; j < mNumCoincidences; j++)
	    {
	      if (fInput->fCoincidences[i].GetIdentifier() == mCoincidencesIdentifier[j])
	      {
		
			  
	      //Variable for momentum sum and energy
	      Float_t PzSum, PxSum, PySum, Etot, mKER =0, mEeTot = 0;
	      //Variable for single particle momentum and energy
	      Float_t PzSingle[mCoincidencesNumParticles[j]];
	      Float_t PxSingle[mCoincidencesNumParticles[j]];
	      Float_t PySingle[mCoincidencesNumParticles[j]];
	      Float_t EnSingle[mCoincidencesNumParticles[j]];
	      //Variable for single Angle
// 	      Float_t mPhi[2];
	      Float_t ThetaSingle[mCoincidencesNumParticles[j]];
	      Float_t PhiSingle[mCoincidencesNumParticles[j]];
	      

	      
				
	      Bool_t coincConditionsFlag = true;	
	      Bool_t singleConditionsFlag = true;	
	      Bool_t arrayConditionsFlag = false;	
	      Bool_t delayConditionsFlag = true;
	      
	      delayConditionsFlag*= fConDelayCoinc[j]->Test(  fInput->fDelayValue  );

	      
    
	 //Loop through all particles in each coincidence	
		for (UInt_t k = 0; k < fInput->fCoincidences[i].GetSize(); k++)
		{
		  
	 // Identify particles in input coincidences by their hash-index and assign to correct histogram
		  for (int l = 0; l < mCoincidencesNumParticles[j]; l++)
		  {
		    if (fInput->fCoincidences[i].GetParticle(k).GetIdentifier() == mCoincidencesParticlesIdentifier[j][l])
		    {
		      
		      //calculate single particle momentum and energy
		      PzSingle[l] = fInput->fCoincidences[i].GetParticle(k).Mom().Z();
		      PxSingle[l] = fInput->fCoincidences[i].GetParticle(k).Mom().X();
		      PySingle[l] = fInput->fCoincidences[i].GetParticle(k).Mom().Y();
		      EnSingle[l] = fInput->fCoincidences[i].GetParticle(k).Energy();
		      ThetaSingle[l] = TMath::Cos( fInput->fCoincidences[i].GetParticle(k).Mom().Theta() *TMath::DegToRad() ); //cos of theta angle
		      PhiSingle[l] =  fInput->fCoincidences[i].GetParticle(k).Mom().Phi() ;
		      
		      //test conditions that are applied to single particle momentum and energy
		      singleConditionsFlag = true;
		      arrayConditionsFlag = false;
		      singleConditionsFlag*= fConPzSingle[j][l]->Test( PzSingle[l] );
		      singleConditionsFlag*= fConPxSingle[j][l]->Test( PxSingle[l] );
		      singleConditionsFlag*= fConPySingle[j][l]->Test( PySingle[l] );
		      for(int array=0; array<5; array++)
		      {
			arrayConditionsFlag+= fConArrayEnSingle[j][l]->At(array)->Test( EnSingle[l] );
		      }
		      singleConditionsFlag*=arrayConditionsFlag;
		      singleConditionsFlag*= fConEnSingle[j][l]->Test( EnSingle[l] );
		      singleConditionsFlag*= fConThetaSingle[j][l]->Test( ThetaSingle[l] );
		      singleConditionsFlag*= fConPhiSingle[j][l]->Test( PhiSingle[l] );
		      
		      //coincidence Conditions should only be fulfilled if all single condtitions are true
		      coincConditionsFlag*=singleConditionsFlag;
		      
		      //Fill single particle momentum and energy histograms if all conditions are true
		      if (delayConditionsFlag && singleConditionsFlag)
		      {
			fHistPzSingle[j][l]->Fill( PzSingle[l] );
			fHistPxSingle[j][l]->Fill( PxSingle[l] );
			fHistPySingle[j][l]->Fill( PySingle[l] );
			fHistEnSingle[j][l]->Fill( EnSingle[l] );
			fHistThetaSingle[j][l]->Fill( ThetaSingle[l] );
			fHistPhiSingle[j][l]->Fill( PhiSingle[l] );
			fHistThetaVsPhiSingle[j][l]->Fill( PhiSingle[l], ThetaSingle[l] );
			
		      }
		      
		      //fill variables for ion-histograms (for example KER)
		      if (mCoincidencesParticlesType[j][l] == "ion" )
		      {
			mKER = mKER + fInput->fCoincidences[i].GetParticle(k).Energy() ; //KER is sum of all E_ion
		      }		
		      
		      //fill variables for electron-histograms
		      if (mCoincidencesParticlesType[j][l] == "ele" )
		      {			
			mEeTot = mEeTot + fInput->fCoincidences[i].GetParticle(k).Energy() ; //EeTot is sum of all E_e
		      }	
		      
// 		      //fill phi for delta-phi-histogram
// 		      if (mCoincidencesNumParticles[j] == 2 )
// 		      {
// 			mPhi[l] = PhiSingle ;
// 		      }	
		      
		      
		    }
		  }
		  
		}	
		
	      //Calculate momentum sums or total energy
	      PzSum = fInput->fCoincidences[i].GetMomentumSum().Z();
	      PxSum = fInput->fCoincidences[i].GetMomentumSum().X();
	      PySum = fInput->fCoincidences[i].GetMomentumSum().Y();
	      Etot =  fInput->fCoincidences[i].GetKer();
	      
	      coincConditionsFlag *= fConPzSum[j]->Test( PzSum );	
	      coincConditionsFlag *= fConPxSum[j]->Test( PxSum );	
	      coincConditionsFlag *= fConPySum[j]->Test( PySum );	
	      coincConditionsFlag *= fConEtot[j]->Test( Etot );
	      
	      if (mCoincidencesNumIons[j] >0 && mCoincidencesNumElectrons[j] >0 )	
	      {
		coincConditionsFlag *= fConKERvsEeTot[j]->Test(mEeTot, mKER); // KER vs. Ee_tot
	      }
		
		//Fill coinc histograms if all conditions are true
		if(delayConditionsFlag && coincConditionsFlag )
		{
		  // Fill sum histograms 	
		  fHistPzSum[j]->Fill( PzSum );
		  fHistPxSum[j]->Fill( PxSum );
		  fHistPySum[j]->Fill( PySum );
		  fHistEtot[j]->Fill( Etot );  //Total kin. Energy in coincidence
		  
		  
		  if (mCoincidencesNumParticles[j] == 2 )
		  {
		    fHistDeltaPhi[j]->Fill( PhiSingle[0] - PhiSingle[1] );  //Delta Phi in coincidence
		    fHistDeltaPhiVsPz[j][0]->Fill( PzSingle[0],  PhiSingle[0] - PhiSingle[1]);
		    fHistDeltaPhiVsPz[j][1]->Fill( PzSingle[1],  PhiSingle[0] - PhiSingle[1]);
		    
		  }
		  
		  //Fill delay related Histograms
		  fHistDelayCoinc[j]->Fill( fInput->fDelayValue );
		  
		  //Fill histograms which exist only when at least one ion is involved
		  if (mCoincidencesNumIons[j] >0)
		  {
		    fHistKER[j]->Fill( mKER ); //KER in coincidence
		    fHistKERvsDelay[j]->Fill( fInput->fDelayValue, mKER);//KER vs Delay
		  }
		  
		  
		  //Fill histograms which exist only when at least one ion AND one electron are involved		
		  if (mCoincidencesNumIons[j] >0 && mCoincidencesNumElectrons[j] >0 )
		  {
		    fHistKERvsEeTot[j]->Fill(mEeTot, mKER); // KER vs. Ee_tot
		  }
		  
		  //Fill histograms which exist only when exactly one ion AND one electron are involved		
		  if (mCoincidencesNumIons[j] == 1 && mCoincidencesNumElectrons[j] == 1)
		  {
		    int ele=0, ion=1;
		    
		    if (mCoincidencesParticlesType[j][1] == "ele")
		    {
		     ele=1; ion=0;
		    }
		    
		    //Variable for electron momentum in molecular frame
		    Float_t PzMF = PzSingle[ele];
		    Float_t PxMF = PxSingle[ele] * TMath::Cos(PhiSingle[ion]*TMath::DegToRad()) +  PySingle[ele]*TMath::Sin(PhiSingle[ion]*TMath::DegToRad()) ;
		    Float_t PyMF = PySingle[ele] * TMath::Cos(PhiSingle[ion]*TMath::DegToRad()) -  PxSingle[ele]*TMath::Sin(PhiSingle[ion]*TMath::DegToRad() );
		    Float_t CosTheta = PxMF/TMath::Sqrt(PzMF*PzMF + PxMF*PxMF + PyMF*PyMF);
		    Float_t Phi =  TMath::ATan( PyMF / PzMF )*TMath::RadToDeg();
		    if (PzMF<0)
		      Phi = 180 - Phi;
		    if (PzMF>0 && PyMF<0 )
		      Phi = Phi +360;
 		    
		    fHistMFPADzxPer[j][ele]->Fill(   PzMF, PxMF );
		    fHistMFPADxyPer[j][ele]->Fill( PxMF, PyMF );
		    fHistMFPADyzPer[j][ele]->Fill( PyMF,  PzMF);
		    fHistMFPADthetaPer[j][ele]->Fill( CosTheta );
		    fHistMFPADphiPer[j][ele]->Fill( Phi );
		    fHistMFPADthetaVsDelayPer[j][ele]->Fill(fInput->fDelayValue, CosTheta );
		    fHistMFPADthetaVsEePer[j][ele]->Fill(EnSingle[ele], CosTheta );
		    fHistMFPADthetaVsKERPer[j][ele]->Fill(EnSingle[ion], CosTheta );


		      //As realized in attoLab code (is working)
// 		    fMFPAD_PxPy_e->Fill(TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y(),  TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X());		    
// 		    fMFPAD_PxPz_e->Fill(mMomElec[0].Z(), TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X() + TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y());		    
// 		    fMFPAD_PyPz_e->Fill(mMomElec[0].Z(), TMath::Cos((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].Y() - TMath::Sin((mMomIon[0].Phi() + mElectronCorrAngle)*TMath::DegToRad())*mMomElec[0].X());		    
		  
		      //As realized in attoFlash code (not known if it is working)
// 		      	fMFPAD_Pxz[i]->Fill( (*CoinIt)->GetParticle(j).GetMomentum().Z(), (*CoinIt)->GetParticle(j).GetMomentum().X()*TMath::Cos((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()) +  (*CoinIt)->GetParticle(j).GetMomentum().Y()*TMath::Sin((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()) );
// 			fMFPAD_Pxy[i]->Fill( (*CoinIt)->GetParticle(j).GetMomentum().X()*TMath::Cos((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()) +  (*CoinIt)->GetParticle(j).GetMomentum().Y()*TMath::Sin((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()), (*CoinIt)->GetParticle(j).GetMomentum().Y()*TMath::Cos((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()) -  (*CoinIt)->GetParticle(j).GetMomentum().X()*TMath::Sin((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()) );
// 			fMFPAD_Pyz[i]->Fill( (*CoinIt)->GetParticle(j).GetMomentum().Z(), (*CoinIt)->GetParticle(j).GetMomentum().Y()*TMath::Cos((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()) -  (*CoinIt)->GetParticle(j).GetMomentum().X()*TMath::Sin((*CoinIt)->GetParticle(i).GetMomentum().Phi()/180*TMath::Pi()) );
			
		  }
		}
		

		
	      }
	    }

	  }

		fOutput->SetValid(kTRUE);       // events are not stored until kTRUE is set
		
	} //  if (fInput->IsValid())
	
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();
	
	return valid;
} // Finish Processor

