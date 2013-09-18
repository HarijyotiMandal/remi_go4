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

#include "TH1.h"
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
	Int_t HistMomBins, HistMomSumBins, HistEnergyBins, HistEtotBins, HistDelayBins;
	Float_t HistMomMin, HistMomSumMin, HistEnergyMin, HistEtotMin, HistDelayMin;
	Float_t HistMomMax, HistMomSumMax, HistEnergyMax, HistEtotMax, HistDelayMax;
	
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
 	fHistDelayCoinc = std::vector<TH1I*>(mNumCoincidences);
    	fHistPzSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPxSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPySingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistEnSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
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
		
		
		// Energy and momentum Sum related Histograms
		folder = basefolder + "/coincidences/" + mCoincidencesShortName[i] + "/sum/";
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
		
		hname = "KER_fin_" + mCoincidencesShortName[i];
		htitle = "Total energy of all ions (KER) "+ mCoincidencesLongName[i];
		fHistKER[i] = MakeH1<TH1I>(hname, htitle, HistEnergyBins, HistEnergyMin, HistEnergyMax, folder, "KER (eV)");	
		
		//Delay related Histograms
		hname = "CoincVsDelay_fin_" + mCoincidencesShortName[i];
		htitle = "Events vs Delay in "+ mCoincidencesLongName[i];
		fHistDelayCoinc[i] = MakeH1<TH1I>(hname, htitle, HistDelayBins, HistDelayMin, HistDelayMax, folder, "KER (eV)");	
		
		
		
		//Create histograms of single particles in coincidences from calc-step output		
		fHistPzSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistPxSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistPySingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistEnSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);

		for ( int j = 0; j < mCoincidencesNumParticles[i]; j++)
		{
 		
		  folder = basefolder + "/coincidences/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/mom/";
		  		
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
	
	
		}
		
	}	
	
	cout << "**** TRemiFinishProc: Created Histograms" << endl;
	
	// ---------------------- //
	// Creation of conditions //
	// ---------------------- //
	
	// Create any conditions here. Please not that you have to define them in the .h file!
	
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
	  
	  
 	  Float_t mKER = 0;
	  
	  //Loop through all coincidences
	  for (UInt_t i=0; i<fInput->fCoincidences.size(); i++)
	  {
	    
	  // Identify input coincidences by their hash-index and assign to correct histogram
	    for (int j = 0; j < mNumCoincidences; j++)
	    {
	      if (fInput->fCoincidences[i].GetIdentifier() == mCoincidencesIdentifier[j])
	      {
	
 		mKER = 0;
    
	 //Loop through all particles in each coincidence	
		for (UInt_t k = 0; k < fInput->fCoincidences[i].GetSize(); k++)
		{
		  
	 // Identify particles in input coincidences by their hash-index and assign to correct histogram
		  for (int l = 0; l < mCoincidencesNumParticles[j]; l++)
		  {
		    if (fInput->fCoincidences[i].GetParticle(k).GetIdentifier() == mCoincidencesParticlesIdentifier[j][l])
		    {
		      fHistPzSingle[j][l]->Fill( fInput->fCoincidences[i].GetParticle(k).GetMomentum().Z() );
		      fHistPxSingle[j][l]->Fill( fInput->fCoincidences[i].GetParticle(k).GetMomentum().X() );
		      fHistPySingle[j][l]->Fill( fInput->fCoincidences[i].GetParticle(k).GetMomentum().Y() );
		      fHistEnSingle[j][l]->Fill( fInput->fCoincidences[i].GetParticle(k).Energy() );
		      
		      //fill variables for ion-histograms (for example KER)
		      if (mCoincidencesParticlesType[j][l] == "ion" )
		      {
			mKER = mKER + fInput->fCoincidences[i].GetParticle(k).Energy() ; //KER is sum of all E_ion
		      }		
		      
		      //fill variables for electron-histograms
		      if (mCoincidencesParticlesType[j][l] == "ele" )
		      {
			
			
		      }	
		      
		      
		    }
		  }
		  
		}
		
		// Fill sum histograms 	
		fHistPzSum[j]->Fill( fInput->fCoincidences[i].GetMomentumSum().Z() );
		fHistPxSum[j]->Fill( fInput->fCoincidences[i].GetMomentumSum().X() );
		fHistPySum[j]->Fill( fInput->fCoincidences[i].GetMomentumSum().Y() );
 		fHistEtot[j]->Fill( fInput->fCoincidences[i].GetKer() );  //Total kin. Energy in coincidence
		fHistKER[j]->Fill( mKER ); //KER in coincidence
		
		//Fill delay related Histograms
		fHistDelayCoinc[j]->Fill( fInput->fDelayValue );
		
	      }
	    }

	  }

		fOutput->SetValid(kTRUE);       // events are not stored until kTRUE is set
		
	} //  if (fInput->IsValid())
	
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();
	
	return valid;
} // Finish Processor

