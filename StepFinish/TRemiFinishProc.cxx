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
	
	//---------------------------------------//
	// Initialise constants from Config file //
	//---------------------------------------//
	
		
	// read particle and coincidence names from cCalc.conf
 	ConfigFile CalcConf( "cCalc.conf" );	
	
	// non-coincident particles 
	TString fieldname, basename, cname, ctitle, hxtitle, hytitle, paraname;
	
	int mNumCalcIonSpecies = CalcConf.read ("calc_ions_num_species", 1);
	int mNumCalcEleSpecies = CalcConf.read ("calc_electrons_num_species", 1);
	
	mNumSpecies = CalcConf.read ("calc_output_num_species", 1);
	mSpeciesShortName = new TString[mNumSpecies];
	mSpeciesLongName = new TString[mNumSpecies];		
	mSpeciesIdentifier = new UInt_t[mNumSpecies];
	mSpeciesType = new TString[mNumSpecies];
	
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
		  mSpeciesLongName[i] =  CalcConf.read (fieldname.Data(), "Species"+TString(j));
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
		  mSpeciesLongName[i] =  CalcConf.read (fieldname.Data(), "Species"+TString(j));
		  mSpeciesType[i] = "ele";
		}	
	      }
	      
	      
	}
	    
	    
	// coincidences
	
	int mNumCalcCoincidences = CalcConf.read ("calc_num_coincidences", 1);
	
	mNumCoincidences = CalcConf.read ("calc_output_num_coincidences", 1);
	mCoincidencesShortName = new TString[mNumCoincidences];
	mCoincidencesLongName = new TString[mNumCoincidences];	
	mCoincidencesIdentifier = new UInt_t[mNumCoincidences];
	mCoincidencesNumParticles = new int[mNumCoincidences];	
	mCoincidencesParticlesShortName = new TString*[mNumCoincidences];	
	mCoincidencesParticlesLongName = new TString*[mNumCoincidences];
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
		  mCoincidencesLongName[i] =  CalcConf.read (fieldname.Data(), "Coincidences"+TString(j));
		  fieldname.Form(basename + "_%i_num_particles", j);
		  mCoincidencesNumParticles[i] =  CalcConf.read (fieldname.Data(), 1);
		  
		  
	//Create properties like shortname, longname, hash-index 	
	//and particle type for all particles in every coincidence defines in calc-output
		  
	 	  mCoincidencesParticlesShortName[i] = new TString[mCoincidencesNumParticles[i]];
         	  mCoincidencesParticlesLongName[i] = new TString[mCoincidencesNumParticles[i]];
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
//		     	basename="calc_ions_species";
			fieldname.Form("calc_ions_species_%i_shortname", l);
			if ( mCoincidencesParticlesIdentifier[i][k] == CalcConf.read (fieldname.Data(), "Species"+TString(j)).Hash() )
			{
			  fieldname.Form("calc_ions_species_%i_longname", l);
			  mCoincidencesParticlesLongName[i][k] = CalcConf.read (fieldname.Data(), "Coincidences"+TString(k));
			  mCoincidencesParticlesType[i][k] = "ion";			  
			}
		   }
		   
		   for ( int l = 0; l < mNumCalcEleSpecies; l++)
		   {
//		     	basename="calc_electrons_species";
			fieldname.Form("calc_electrons_species_%i_shortname", l);
			if ( mCoincidencesParticlesIdentifier[i][k] == CalcConf.read (fieldname.Data(), "Species"+TString(j)).Hash() )
			{
			  fieldname.Form("calc_electrons_species_%i_longname", l);
			  mCoincidencesParticlesLongName[i][k] = CalcConf.read (fieldname.Data(), "Coincidences"+TString(k));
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
	Int_t HistMomBins, HistMomSumBins, HistEnergyBins;
	Float_t HistMomMin, HistMomMax, HistMomSumMin, HistMomSumMax, HistEnergyMin, HistEnergyMax;
	
	folder = basefolder + "/numbers";
	
	fHistNumParticles = MakeH1<TH1I>("NumParticles", "Number of particles per Event", "fin_hist_numbers_max", "null", "fin_hist_numbers_max", folder);
	fHistNumCoincidences = MakeH1<TH1I>("NumCoincidences", "Number of coincidences per Event", "fin_hist_numbers_max", "null", "fin_hist_numbers_max", folder);
	
	folder = basefolder + "/asym";	
	fHistAsymEleEnergy = MakeH1<TH1F>("AsymEleEnergy", "Electron asymmetry as function of energy", "fin_hist_electron_energy_bins", "fin_hist_electron_energy_min", "fin_hist_electron_energy_max", folder, "Energy (eV)");
		
	// create any histograms here. Please not that you have to define them in the .h file!
	
	
	//Create histogreams of non-coincident particles from calc-step output
	fHistPz = std::vector<TH1I*>(mNumSpecies);
	fHistPx = std::vector<TH1I*>(mNumSpecies);
	fHistPy = std::vector<TH1I*>(mNumSpecies);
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
		
		folder = basefolder + "/particles/momentum/" + mSpeciesShortName[i];
		hname = "Pz_" + mSpeciesShortName[i];
		htitle = "Pz of "+ mSpeciesLongName[i] + " ";
		fHistPz[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Pz (a.u.)");
	
		folder = basefolder + "/particles/momentum/" + mSpeciesShortName[i];
		hname = "Px_" + mSpeciesShortName[i];
		htitle = "Px of "+ mSpeciesLongName[i] + " ";
		fHistPx[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Px (a.u.)");
	
		folder = basefolder + "/particles/momentum/" + mSpeciesShortName[i];
		hname = "Py_" + mSpeciesShortName[i];
		htitle = "Py of "+ mSpeciesLongName[i] + " ";
		fHistPy[i] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Py (a.u.)");

	}	
			
	
	//Create histograms of coincidences from calc-step output
	fHistPzSum = std::vector<TH1I*>(mNumCoincidences);
	fHistPxSum = std::vector<TH1I*>(mNumCoincidences);
	fHistPySum = std::vector<TH1I*>(mNumCoincidences);
    	fHistPzSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPxSingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
    	fHistPySingle = std::vector< std::vector<TH1I*> >(mNumCoincidences);
	for ( int i = 0; i < mNumCoincidences; i++)
	{
	  
	  	basename = "fin_";			
		Particle = "ions";
	  
		BinsName = basename + Particle + "_hist_mom_sum_bins";
		HistMomSumBins = fConfigFile->read(BinsName.Data(), 100);
		MinName = basename + Particle + "_hist_mom_sum_min";
		HistMomSumMin = fConfigFile->read(MinName.Data(), -50.);
		MaxName = basename + Particle + "_hist_mom_sum_max";
		HistMomSumMax = fConfigFile->read(MaxName.Data(), 50.);
		
		folder = basefolder + "/coincidences/" + mCoincidencesShortName[i] + "/sum/";
		hname = "Pz_sum_" + mCoincidencesShortName[i];
		htitle = "Pz_sum_ "+ mCoincidencesLongName[i];
		fHistPzSum[i] = MakeH1<TH1I>(hname, htitle,  HistMomSumBins, HistMomSumMin, HistMomSumMax, folder, "Pz_sum (a.u.)");
		
		hname = "Px_sum_" + mCoincidencesShortName[i];
		htitle = "Px_sum_ "+ mCoincidencesLongName[i];
		fHistPxSum[i] = MakeH1<TH1I>(hname, htitle,  HistMomSumBins, HistMomSumMin, HistMomSumMax, folder, "Px_sum (a.u.)");
		
		hname = "Py_sum_" + mCoincidencesShortName[i];
		htitle = "Py_sum_ "+ mCoincidencesLongName[i];
		fHistPySum[i] = MakeH1<TH1I>(hname, htitle,  HistMomSumBins, HistMomSumMin, HistMomSumMax, folder, "Py_sum (a.u.)");
		
		//Create histograms of single particles in coincidences from calc-step output		
		fHistPzSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistPxSingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);
		fHistPySingle[i] = std::vector<TH1I*>(mCoincidencesNumParticles[i]);

		for ( int j = 0; j < mCoincidencesNumParticles[i]; j++)
		{
 		
		  folder = basefolder + "/coincidences/" + mCoincidencesShortName[i] + "/single/" + mCoincidencesParticlesShortName[i][j] + "/momentum/";
		  		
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
						  
		  hname = "Pz_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Pz "+ mCoincidencesParticlesLongName[i][j];
		  fHistPzSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Pz (a.u.)");
	
		  hname = "Px_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Px "+ mCoincidencesParticlesLongName[i][j];
		  fHistPxSingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Pz (a.u.)");
		  
		  hname = "Py_" + mCoincidencesParticlesShortName[i][j] +"_in_" + mCoincidencesShortName[i];
		  htitle = "Py "+ mCoincidencesParticlesLongName[i][j];
		  fHistPySingle[i][j] = MakeH1<TH1I>(hname, htitle, HistMomBins, HistMomMin, HistMomMax, folder, "Pz (a.u.)");
	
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
		UInt_t i;
		
		//-----------------------------------------------------------------//
		// Loop through all non-coincident particles passed from Calc step //
		//-----------------------------------------------------------------//
		
		for (i=0; i<fInput->fParticles.size(); i++)
		{					
			for (int j = 0; j < mNumSpecies; j++)
			{
			  // Identify input particles by their hash-index and assign to correct histogram
			  if (fInput->fParticles[i].GetIdentifier() == mSpeciesIdentifier[j])
			  {
			    fHistPz[j]->Fill( fInput->fParticles[i].Mom().Z() );
			    fHistPx[j]->Fill( fInput->fParticles[i].Mom().X() );
			    fHistPy[j]->Fill( fInput->fParticles[i].Mom().Y() );
			  }
			}
		}
		


		
		//-------------------------------------------------------------//
		// Loop through all coincident particles passed from Calc step //
		//-------------------------------------------------------------//
		
		for (i=0; i<fInput->fCoincidences.size(); i++)
		{
			for (int j = 0; j < mNumCoincidences; j++)
			{
			  // Identify input coincidences by their hash-index and assign to correct histogram
			  if (fInput->fCoincidences[i].GetIdentifier() == mCoincidencesIdentifier[j])
			  {
			    fHistPzSum[j]->Fill( fInput->fCoincidences[i].GetMomentumSum().Z() );
			    fHistPxSum[j]->Fill( fInput->fCoincidences[i].GetMomentumSum().X() );
			    fHistPySum[j]->Fill( fInput->fCoincidences[i].GetMomentumSum().Y() );
			  }
			}

		}

		fOutput->SetValid(kTRUE);       // events are not stored until kTRUE is set
		
	} //  if (fInput->IsValid())
	
	// Disable rescaling of Fill 'n' Go histograms
	DisableRescaleFillToHist();
	
	return valid;
} // Finish Processor

