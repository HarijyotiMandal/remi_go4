#include "TRemiCalcProcDiss.h"

#include "TRandom3.h"

/**
 * \brief Default constructor
 */
TRemiCalcProcDiss::TRemiCalcProcDiss()
{
}

/**
 * \brief This constructor is used
 * \param CalcConf ConfigFile object from TRemiCalcProc
 * \param NameAdd Name addition that is added to histogram and folder names
 */
TRemiCalcProcDiss::TRemiCalcProcDiss(ConfigFile* CalcConf, TString NameAdd) : TRemiIncludeFunctions("Calc")
{
	mNameAdd = NameAdd;
	TString basefolder= "Calc", folder, hname, htitle, paraname, fieldname, basename;
	
	//----------------//
	// Read constants //
	//----------------//
	mNumElec = CalcConf->read("num_electrons", 2);
	mNumIons = CalcConf->read("num_ions", 1);
	
	mNumKERcond = CalcConf->read("num_ker_conditions", 1);
	
	Double_t hist_ptrans_max = CalcConf->read ("anl_ions_hist_ptrans_max", 5.);
	Int_t hist_ptrans_bins = CalcConf->read ("anl_ions_hist_ptrans_bins", 100);
	
	Double_t hist_plong_min = CalcConf->read ("anl_ions_hist_plong_min", 5.);
	Double_t hist_plong_max = CalcConf->read ("anl_ions_hist_plong_max", 5.);
	Int_t hist_plong_bins = CalcConf->read ("anl_ions_hist_plong_bins", 100);
	
// 	Double_t hist_eplong_min = CalcConf->read ("anl_electrons_hist_plong_min", 5.);
// 	Double_t hist_eplong_max = CalcConf->read ("anl_electrons_hist_plong_max", 5.);
// 	Int_t hist_eplong_bins = CalcConf->read ("anl_electrons_hist_plong_bins", 100);
	
	Double_t hist_ker_min = CalcConf->read ("anl_hist_ker_min", 0.);
	Double_t hist_ker_max = CalcConf->read ("anl_hist_ker_max", 100.);
	Int_t hist_ker_bins = CalcConf->read ("anl_hist_ker_bins", 100);
	
	Int_t hist_theta_bins = CalcConf->read ("anl_hist_theta_bins", 18);
	
	// Constants for energy sum spectra
	Double_t hist_esum_min = CalcConf->read ("anl_hist_esum_min", 0.);
	Double_t hist_esum_max = CalcConf->read ("anl_hist_esum_max", 250.);
	Int_t hist_esum_bins = CalcConf->read ("anl_hist_esum_bins", 500);
	
	// Constants for momentum sum spectra
	mHistPsumMax = CalcConf->read ("anl_hist_sum_ptrans_max", 1.); 
//	Int_t hist_sum_ptrans_bins = CalcConf->read ("anl_hist_sum_ptrans_bins", 100);
	
	TString ion_short = CalcConf->read<TString> ("anl_ions_shortname", "I");
	TString electron_short = CalcConf->read<TString> ("anl_electrons_shortname", "e");
	
	TString parname_global = CalcConf->read<std::string>("anl_parname_global");

	//-----------------//
	// Make Parameters //
	//-----------------//
	paraname = "Par " + ion_short + " momentum";
	fParaMomIon = MakeParam<TRemiMomentumParameter> (paraname, basefolder); // Ion momentum object should already exist. In this case it is taken from the Analysis thread
	
	paraname = "Par " + ion_short + " dissociation";
	fParaDiss = MakeParam<TRemiDissociationParameter> (paraname, basefolder);
	
	fParaCalc = MakeParam<TRemiCalcParameter> (parname_global, basefolder); // Global parameter for Analysis step should already exist. In this case it is taken from the Analysis thread
	
	//-------------------//
	// Create histograms //
	//-------------------//
	folder = basefolder + "/Diss/Mom" + mNameAdd;
	
	Long_t i,j;
			
	hname = "Plong_Ion" + mNameAdd;
	htitle = "Longituginal Ion momentum in molecular frame " + mNameAdd;
	fPz_i = MakeH1<TH1I> (hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, folder);
	
	hname = "Ptrans_Ion" + mNameAdd;
	htitle = "Transverse ion momentum in molecular frame " + mNameAdd;
	fPxy_i = MakeH2<TH2I> (hname, htitle, 2 * hist_ptrans_bins, - hist_ptrans_max, hist_ptrans_max, 2 * hist_ptrans_bins, - hist_ptrans_max, hist_ptrans_max, folder, "Px", "Py");
	
	hname = "PlongPtrans_Ion" + mNameAdd;
	htitle = "Transverse vs. Longitudinal ion momentum in molecular frame " + mNameAdd;
	fPlongPtrans_i = MakeH2<TH2I> (hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	
	hname = "PzIonPze" + mNameAdd;
	htitle = "Longitudinal ion momentum vs. electron in molecular frame " + mNameAdd;
	fPzrPze = MakeH2<TH2I> (hname, htitle, "anl_ions_hist_plong_bins", "anl_ions_hist_plong_min", "anl_ions_hist_plong_max", "anl_electrons_hist_plong_bins", "anl_electrons_hist_plong_min", "anl_electrons_hist_plong_max", folder, "Pr_z [a.u.]", "Pe_z [a.u.]");
	
	hname = "PIon" + mNameAdd;
	htitle = "Ion mom - absolute" + mNameAdd;
	fPion = MakeH1<TH1I> (hname, htitle, hist_ptrans_bins, 0, hist_ptrans_max, folder, "|p| ion [a.u.]");
	
	TString xtitle, xsub;
	for(Long_t in=1;in<=mNumElec;in++)
	{
	  xsub = "En_e"; 
	  xsub += in;
	  if(in != mNumElec) xsub += " + ";
	  xtitle += xsub;
	}
	xtitle += " [eV]";
	fPion_esum = MakeH2<TH2I> ("Pion_esum", "Ion momentum vs. electron energy sum", hist_esum_bins, hist_esum_min, hist_esum_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, xtitle, "|p| ion [a.u.]");
	
	hname = "Plong_Isum" + mNameAdd;
	htitle = "Longituginal Ion momentum sum " + mNameAdd;
	fPzi_sum = MakeH1<TH1I> (hname, htitle, 60, -20, 40, folder);
	
	folder = basefolder + "/Diss/KER" + mNameAdd;
	
	hname = "Ker" + mNameAdd;
	htitle = "Kinetic energy release " + mNameAdd;
	fKer = MakeH1<TH1I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max, folder, "KER [eV]");
	
	fKer_En = std::vector<TH2I*> (mNumElec);
	for(i=0; i<mNumElec; i++){
		hname = "KER_En_e"; hname += (i+1);
		htitle = "Kinetic energy release vs electron"; htitle += (i+1); htitle += " energy";
		fKer_En[i] = MakeH2<TH2I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max,hist_esum_bins, hist_esum_min, hist_esum_max, folder, "KER [eV]","En [eV]");
	}
	
	hname = "KER_esum" + mNameAdd;
	htitle = "Kinetic energy release vs energy sum" + mNameAdd;
	fKer_esum = MakeH2<TH2I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max,hist_esum_bins, hist_esum_min, hist_esum_max, folder, "KER [eV]","esum [eV]");
	
	hname = "KER_Theta" + mNameAdd;
	htitle = "Kinetic energy release vs cos(ion theta)" + mNameAdd;
	fKerTheta = MakeH2<TH2F> (hname, htitle, "anl_hist_cos_theta_bins", "anl_hist_cos_theta_min", "anl_hist_cos_theta_max", "anl_hist_ker_bins", "anl_hist_ker_min", "anl_hist_ker_max", folder,"Cos(Theta)","KER [eV]");
	
	folder = basefolder + "/Diss/Theta";
	
	fMolTheta = std::vector<TH1I*> (mNumKERcond);
	fMolCosTheta = std::vector<TH1F*> (mNumKERcond);
	for(i = 0; i<mNumKERcond; i++)
	{
		hname = "Theta_mol_"; hname += i ;
		htitle = "Theta angle of molecular axis : KER cond. "; htitle += i ;
		fMolTheta[i] = MakeSinusoidalH1<TH1I> (hname, htitle, hist_theta_bins, 0, 180, folder, "Theta [deg.]");
		
		hname = "CosTheta_mol_"; hname += i ;
		htitle = "Cos Theta angle of molecular axis - weighted : KER cond. "; htitle += i ;
		fMolCosTheta[i] = MakeH1<TH1F> (hname, htitle, "anl_hist_cos_theta_bins", "anl_hist_cos_theta_min", "anl_hist_cos_theta_max", folder, "Cos(Theta)");
	}
	
	fEn_wKER = std::vector< std::vector<TH1I*> > (mNumElec);
	feTheta = std::vector< std::vector<TH1I*> > (mNumElec);
	feThetaMol = std::vector< std::vector<TH1I*> > (mNumElec);
	for(j=0;j<mNumElec;j++){
		fEn_wKER[j] = std::vector<TH1I*> (mNumKERcond);
		feTheta[j] = std::vector<TH1I*> (mNumKERcond);
		feThetaMol[j] = std::vector<TH1I*> (mNumKERcond);
		for(i=0; i<mNumKERcond; i++){
			hname = "En_KERcond"; hname += j; hname += i;
			htitle = "electron 1 energy w KER condition ";  htitle += j ; htitle += i ;
			fEn_wKER[j][i] = MakeH1<TH1I> (hname, htitle, hist_esum_bins, hist_esum_min, hist_esum_max, folder,"En [eV]");
			
			hname = "Theta_e"; hname += j; hname += i;
			htitle = "Theta angle of electron w KER condition ";  htitle += j ; htitle += i ;
			feTheta[j][i] = MakeSinusoidalH1<TH1I> (hname, htitle, hist_theta_bins, 0, 180, folder, "Theta [deg.]");
			
			hname = "Theta_e_mol"; hname += j; hname += i;
			htitle = "Relative electron ion angle w KER condition "; htitle += j; htitle += i;
			feThetaMol[j][i] = MakeSinusoidalH1<TH1I> (hname, htitle, hist_theta_bins, 0, 180, folder, "Theta [deg.]");
		}
	}
	//-------------------//
	// Create conditions //
	//-------------------//
	fcon_przsum = MakeWinCon("c_Pzr_sum", "Ion longitudinal momentum sum condition", 0, hist_plong_max, "Plong_Isum", "Calc");
	
	Double_t KERValues[mNumKERcond+1];
	for (Int_t i=0; i<=mNumKERcond; i++)
		KERValues[i]=0;
	fcon_ker = MakeIncWinCondArray("c_KER", mNumKERcond, KERValues, "Ker", "Calc");
	
	fcon_thetamol = MakeWinCon("c_ThetaMol", "condition for theta mol", 0, 180, "Theta_mol", "Calc");
	TString cname, ctitle;
	
	fcon_en = std::vector<TGo4WinCond*> (mNumElec);
	for (Long_t i=0; i<mNumElec; i++)
	{
		cname = "c_en" + electron_short + (i+1);
		ctitle = "";
		hname = "En_" + electron_short + (i+1);
		fcon_en[i] = MakeWinCon(cname, ctitle, 0, 0, hname, "Calc");
	}

	
	// Initialise Projectile vector
	Po = TRemiPxyz (0, 0, fParaCalc->P_Proj, kTRUE);
	Pq = TRemiPxyz (kTRUE);
	
	// Initialise constants
	mMASS_RATIO = static_cast<Double_t>(fParaDiss->MOL_MASS - fParaMomIon->MASS) / static_cast<Double_t>(fParaDiss->MOL_MASS);
	mMASS_FACTOR = static_cast<Double_t>(fParaDiss->MOL_MASS)/(static_cast<Double_t>(fParaMomIon->MASS)*static_cast<Double_t>((fParaDiss->MOL_MASS-fParaMomIon->MASS)));
}


TRemiCalcProcDiss::~TRemiCalcProcDiss()
{
}

/**
 * \brief Analyse a dissocation event
 * 
 * This effectively converts the measured recoil momentum into the molecular frame
 */
void TRemiCalcProcDiss::AnalyseDissociation(std::vector<TRemiPxyz> Pr, std::vector<TRemiPxyz> Pe)
{
	Int_t i,j;

	Pr_original = Pr[0];
	Pq = Po;
	DissEsum = 0;
	Pzsum = 0;
	if(mNumElec>1)
	{
		for (i=0; i<mNumElec; i++)
		{
			Pq -= Pe[i]; // Pq becomes the projectile momentum minus all electron momenta, i.e. the momentum transfer to the molecular core
			DissEsum += Pe[i].Energy();
		}
	}
	for (i=0; i<mNumIons; i++)
	{
		Pzsum += Pr[i].Z();
	}

	if(mNumIons==1 && mNumElec>1)
		Pr[0] -= (Pq * mMASS_RATIO);  // only the fraction of Pq corresponding to its mass ratio is transmitted on the ion
	
	// Double_t KER = 2*Pr[0].Energy(fParaMomIon->MASS);
	KER = Pr[0].Length2()*mMASS_FACTOR/2;
	Theta = Pr[0].Theta();
	Double_t weight = 1/TMath::Abs(TMath::Sin(Theta*TMath::DegToRad()));
	if(weight>20) weight=20;
	// Fill some histograms
	fPzi_sum->Fill(Pzsum);
	if(fcon_przsum->Test(Pzsum))
	{
		fPz_i->Fill(Pr[0].Z());
		fPxy_i->Fill(Pr[0].X(), Pr[0].Y());
		fPlongPtrans_i->Fill(Pr[0].Z(), Pr[0].Rho());
		fPion_esum->Fill(DissEsum, Pr[0].Length());
		fPzrPze->Fill(Pr[0].Z(), Pe[0].Z());
		fKer->Fill(KER);
		fPion->Fill(Pr[0].Length());
		for(i=0;i<mNumElec;i++)
			fKer_En[i]->Fill(KER,Pe[i].Energy());
		fKer_esum->Fill(KER,DissEsum);
		fKerTheta->Fill(TMath::Cos(TMath::DegToRad()*Theta),KER);
		for(i=0; i<mNumKERcond; i++){
			if( (fcon_ker->At(i))->Test(KER) ){
				fMolTheta[i]->Fill(Theta);
				fMolCosTheta[i]->Fill(TMath::Cos(TMath::DegToRad()*Theta));
				for(j=0;j<mNumElec;j++){
					fEn_wKER[j][i]->Fill(Pe[j].Energy());
					if(fcon_en[j]->Test(Pe[j].Energy()))
					{
						if(fcon_thetamol->Test(Pr[0].Theta()))
						{
							feThetaMol[j][i]->Fill(Pe[j].Theta());
						}
						feTheta[j][i]->Fill(Pr[0].Angle(Pe[i]));
					}
				}
			}// END if(fcon_ker)
		}// END for(mNumKERcond)
	}// END if(fcon_przsum)
}

ClassImp(TRemiCalcProcDiss);
