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
	
	int mNumCalcIonSpecies = CalcConf.read ("calc_ions_num_species", 1);
	int mNumCalcEleSpecies = CalcConf.read ("calc_electrons_num_species", 1);
	
	mNumSpecies = CalcConf.read ("calc_output_num_species", 1);
	mSpeciesShortName = new TString[mNumSpecies];
	mSpeciesLongName = new string[mNumSpecies];		
	mSpeciesIdentifier = new UInt_t[mNumSpecies];
	mSpeciesType = new TString[mNumSpecies];
	
	fieldname = "calc_ions_species_1_longname";
	string test = CalcConf.read<std::string>(fieldname.Data());
	cout << test;
	
	for ( int i = 0; i < mNumSpecies; i++)
	{	
	  
	  //read output particle properties shortnames from cCalc.conf and create hash-index from shortname
	  
	      basename="calc_output_species";
	      fieldname.Form( basename + "_%i_shortname", i);
	      mSpeciesShortName[i] = CalcConf.read (fieldname.Data(), "Species"+TString(i));
	      mSpeciesIdentifier[i] = mSpeciesShortName[i].Hash();
	      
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
	
	mNumCoincidences = CalcConf.read ("calc_output_num_coincidences", 1);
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
	  
	//read output coincidence properties shortnames from cCalc.conf and create hash-index from shortname

	      basename="calc_output_coincidence";
	      fieldname.Form( basename + "_%i_shortname", i);
	      mCoincidencesShortName[i] = CalcConf.read (fieldname.Data(), "Coincidences"+TString(i));
	      mCoincidencesIdentifier[i] = mCoincidencesShortName[i].Hash();  
	      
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
	
    	fHistPzSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPxSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPySingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistEnSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistThetaSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPhiSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
 	fHistThetaVsPhiSingle = std::vector< std::vector<TH2I*> >(mNumCoincidences);
	
	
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
		  htitle = "Pz "+ mCoincidencesParticlesLongName[i][j];
		  fHistPzSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Pz (a.u.)");
	
		  hname = "Px_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Px "+ mCoincidencesParticlesLongName[i][j];
		  fHistPxSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Px (a.u.)");
		  
		  hname = "Py_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Py "+ mCoincidencesParticlesLongName[i][j];
		  fHistPySingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Py (a.u.)");
	
		  hname = "En_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Energy "+ mCoincidencesParticlesLongName[i][j];
		  fHistEnSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "En (eV)");
	
		  
		  //angular distribution related histograms
		  folder = basefolder + "/coinc/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/angle/";

		  hname = "Theta_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Theta in labframe"+ mCoincidencesParticlesLongName[i][j];
		  fHistThetaSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Theta [rad]");
		  
		  hname = "Phi_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Phi in labframe"+ mCoincidencesParticlesLongName[i][j];
		  fHistPhiSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistPhiBins, HistPhiMin, HistPhiMax, folder, "Phi [deg]");
		  
		  hname = "Theta_vs_phi_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Theta vs. Phi in labframe"+ mCoincidencesParticlesLongName[i][j];
		  fHistThetaVsPhiSingle[i][j] = MakeH2<TH2I>(hname, htitle, HistPhiBins, HistPhiMin, HistPhiMax, HistThetaBins, HistThetaMin, HistThetaMax, folder, "Phi (deg)", "Theta (rad)");
	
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
	    
	    cname = "c_En_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    ctitle = "Condition on energy of "+ mCoincidencesParticlesShortName[i][j]+ " in " + mCoincidencesLongName[i];
	    hname = "En_fin_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
	    fConEnSingle[i][j] = MakeWinCon(cname, ctitle, hname, folder);

	    //Lab-frame angular distribution related conditions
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
	  
	  
 	  Float_t mKER;
 	  Float_t mEeTot;
	  Float_t mPhi[2];
	  //Variable for momentum sum and energy
	  Float_t PzSum, PxSum, PySum, Etot;
	  //Variable for single particle momentum and energy
	  Float_t PzSingle, PxSingle, PySingle, EnSingle, ThetaSingle, PhiSingle;
	  
	  //Loop through all coincidences
	  for (UInt_t i=0; i<fInput->fCoincidences.size(); i++)
	  {
	    
	  // Identify input coincidences by their hash-index and assign to correct histogram
	    for (int j = 0; j < mNumCoincidences; j++)
	    {
	      if (fInput->fCoincidences[i].GetIdentifier() == mCoincidencesIdentifier[j])
	      {
				
	      Bool_t coincConditionsFlag = true;	
	      Bool_t singleConditionsFlag = true;	
	      Bool_t delayConditionsFlag = true;
	      
	      delayConditionsFlag*= fConDelayCoinc[j]->Test(  fInput->fDelayValue  );

	
	      mKER = 0;
	      mEeTot = 0;
	      mPhi[0] = 0; mPhi[1]=0;
    
	 //Loop through all particles in each coincidence	
		for (UInt_t k = 0; k < fInput->fCoincidences[i].GetSize(); k++)
		{
		  
	 // Identify particles in input coincidences by their hash-index and assign to correct histogram
		  for (int l = 0; l < mCoincidencesNumParticles[j]; l++)
		  {
		    if (fInput->fCoincidences[i].GetParticle(k).GetIdentifier() == mCoincidencesParticlesIdentifier[j][l])
		    {
		      
		      //calculate single particle momentum and energy
		      PzSingle = fInput->fCoincidences[i].GetParticle(k).Mom().Z();
		      PxSingle = fInput->fCoincidences[i].GetParticle(k).Mom().Y();
		      PySingle = fInput->fCoincidences[i].GetParticle(k).Mom().Y();
		      EnSingle = fInput->fCoincidences[i].GetParticle(k).Energy();
		      ThetaSingle = TMath::Cos( fInput->fCoincidences[i].GetParticle(k).Mom().Theta() /180*TMath::Pi() ); //cos of theta angle
		      PhiSingle =  fInput->fCoincidences[i].GetParticle(k).Mom().Phi() ;
		      
		      //test conditions that are applied to single particle momentum and energy
		      singleConditionsFlag = true;
		      singleConditionsFlag*= fConPzSingle[j][l]->Test( PzSingle );
		      singleConditionsFlag*= fConPxSingle[j][l]->Test( PxSingle );
		      singleConditionsFlag*= fConPySingle[j][l]->Test( PySingle );
		      singleConditionsFlag*= fConEnSingle[j][l]->Test( EnSingle );
		      singleConditionsFlag*= fConThetaSingle[j][l]->Test( ThetaSingle );
		      singleConditionsFlag*= fConPhiSingle[j][l]->Test( PhiSingle );
		      
		      //coincidence Conditions should only be fulfilled if all single condtitions are true
		      coincConditionsFlag*=singleConditionsFlag;
		      
		      //Fill single particle momentum and energy histograms if all conditions are true
		      if (delayConditionsFlag && singleConditionsFlag)
		      {
			fHistPzSingle[j][l]->Fill( PzSingle );
			fHistPxSingle[j][l]->Fill( PxSingle );
			fHistPySingle[j][l]->Fill( PySingle );
			fHistEnSingle[j][l]->Fill( EnSingle );
			fHistThetaSingle[j][l]->Fill( ThetaSingle );
			fHistPhiSingle[j][l]->Fill( PhiSingle );
			fHistThetaVsPhiSingle[j][l]->Fill( PhiSingle, ThetaSingle );
			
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
		      
		      //fill phi for delta-phi-histogram
		      if (mCoincidencesNumParticles[j] == 2 )
		      {
			mPhi[l] = PhiSingle ;
		      }	
		      
		      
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
		    fHistDeltaPhi[j]->Fill( mPhi[0] - mPhi[1] );  //Delta Phi in coincidence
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

