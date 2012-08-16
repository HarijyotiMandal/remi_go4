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
TRemiCalcProcDiss::TRemiCalcProcDiss(ConfigFile* CalcConf, TString NameAdd) : TRemiIncludeFunctions("Calc.conf")
{
	mNameAdd = NameAdd;
	TString basefolder= "Calc", folder, hname, htitle, paraname, fieldname, basename;
	
	//----------------//
	// Read constants //
	//----------------//
	mNumElec = CalcConf->read("num_electrons", 2);
	mNumIons = CalcConf->read("num_ions", 1);
	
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
	folder = basefolder + "/Diss" + mNameAdd;
			
	hname = "Plong_I" + mNameAdd;
	htitle = "Longituginal Ion momentum in molecular frame " + mNameAdd;
	fPz_i = MakeH1<TH1I> (hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, folder);
	
	hname = "Ptrans_I" + mNameAdd;
	htitle = "Transverse ion momentum in molecular frame " + mNameAdd;
	fPxy_i = MakeH2<TH2I> (hname, htitle, 2 * hist_ptrans_bins, - hist_ptrans_max, hist_ptrans_max, 2 * hist_ptrans_bins, - hist_ptrans_max, hist_ptrans_max, folder, "Px", "Py");
	
	hname = "PlongPtrans_I" + mNameAdd;
	htitle = "Transverse vs. Longitudinal ion momentum in molecular frame " + mNameAdd;
	fPlongPtrans_i = MakeH2<TH2I> (hname, htitle, hist_plong_bins, hist_plong_min, hist_plong_max, hist_ptrans_bins, 0, hist_ptrans_max, folder, "P_z [a.u.]", "P_r [a.u.]");
	
	hname = "PzrPze" + mNameAdd;
	htitle = "Longitudinal ion momentum vs. electron in molecular frame " + mNameAdd;
	fPzrPze = MakeH2<TH2I> (hname, htitle, "anl_ions_hist_plong_bins", "anl_ions_hist_plong_min", "anl_ions_hist_plong_max", "anl_electrons_hist_plong_bins", "anl_electrons_hist_plong_min", "anl_electrons_hist_plong_max", folder, "Pr_z [a.u.]", "Pe_z [a.u.]");
	
	hname = "Pion" + mNameAdd;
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
	
	hname = "Ker" + mNameAdd;
	htitle = "Kinetic energy release " + mNameAdd;
	fKer = MakeH1<TH1I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max, folder + "/KER", "KER [eV]");
	
	hname = "KER_En1" + mNameAdd;
	htitle = "Kinetic energy release vs electron 1 energy" + mNameAdd;
	fKer_En1 = MakeH2<TH2I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max,hist_esum_bins, hist_esum_min, hist_esum_max, folder + "/KER", "KER [eV]","En e1 [eV]");
	
	hname = "KER_En2" + mNameAdd;
	htitle = "Kinetic energy release vs electron 1 energy" + mNameAdd;
	fKer_En2 = MakeH2<TH2I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max,hist_esum_bins, hist_esum_min, hist_esum_max, folder + "/KER", "KER [eV]","En e2 [eV]");
	
	hname = "KER_esum" + mNameAdd;
	htitle = "Kinetic energy release vs energy sum" + mNameAdd;
	fKer_esum = MakeH2<TH2I> (hname, htitle, hist_ker_bins, hist_ker_min, hist_ker_max,hist_esum_bins, hist_esum_min, hist_esum_max, folder + "/KER", "KER [eV]","esum [eV]");
	
	hname = "Theta_mol" + mNameAdd;
	htitle = "Theta angle of molecular axis " + mNameAdd;
	fMolTheta = MakeSinusoidalH1<TH1I> (hname, htitle, hist_theta_bins, 0, 180, folder + "/Theta", "Theta [deg.]");
	
	hname = "Theta_molW" + mNameAdd;
	htitle = "Cos Theta angle of molecular axis - weighted " + mNameAdd;
	fMolThetaW = MakeH1<TH1F> (hname, htitle, "anl_hist_cos_theta_bins", "anl_hist_cos_theta_min", "anl_hist_cos_theta_max", folder + "/Theta", "Cos(Theta)");
	
	hname = "KER_Theta" + mNameAdd;
	htitle = "Kinetic energy release vs cos(ion theta)" + mNameAdd;
	fKerTheta = MakeH2<TH2F> (hname, htitle, "anl_hist_cos_theta_bins", "anl_hist_cos_theta_min", "anl_hist_cos_theta_max", "anl_hist_ker_bins", "anl_hist_ker_min", "anl_hist_ker_max", folder + "/KER","Cos(Theta)","KER [eV]");
	
	fEn_wKER = std::vector<TH1I*> (mNumElec);
	feTheta = std::vector<TH1I*> (mNumElec);
	feThetaMol = std::vector<TH1I*> (mNumElec);
	for(Long_t i=0;i<mNumElec;i++){
		hname = "En_KERcond" + mNameAdd + (i+1);
		htitle = "electron 1 energy w KER condition" + mNameAdd;
		fEn_wKER[i] = MakeH1<TH1I> (hname, htitle, hist_esum_bins, hist_esum_min, hist_esum_max, folder,"En [eV]");
		
		hname = "Theta_e" + mNameAdd  + (i+1);
		htitle = "Theta angle of electron " + mNameAdd;
		feTheta[i] = MakeSinusoidalH1<TH1I> (hname, htitle, hist_theta_bins, 0, 180, folder + "/Theta", "Theta [deg.]");
		
		hname = "Theta_e_mol" + mNameAdd + (i+1);
		htitle = "Theta angle of electron " + mNameAdd;
		feThetaMol[i] = MakeSinusoidalH1<TH1I> (hname, htitle, hist_theta_bins, 0, 180, folder + "/Theta", "Theta [deg.]");
	}
	//-------------------//
	// Create conditions //
	//-------------------//
	
	fcon_ker = MakeWinCon("c_KER", "KER condition for theta mol", 0, hist_ptrans_max, "Ker", "Calc");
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
	Int_t i;

	Pr_original = Pr[0];
	Pq = Po;
	DissEsum = 0;
	Pzsum = 0;
	for (i=0; i<mNumElec; i++)
	{
		Pq -= Pe[i]; // Pq becomes the projectile momentum minus all electron momenta, i.e. the momentum transfer to the molecular core
		DissEsum += Pe[i].Energy();
	}
	for (i=0; i<mNumIons; i++)
	{
		Pzsum += Pr[i].Z();
	}

	if(mNumIons==1)
		Pr[0] -= (Pq * mMASS_RATIO);  // only the fraction of Pq corresponding to its mass ratio is transmitted on the ion
	
	Double_t KER = Pr[0].Energy(fParaMomIon->MASS);
	Double_t Theta = Pr[0].Theta();
	Double_t weight = 1/TMath::Abs(TMath::Sin(Theta*TMath::DegToRad()));
	if(weight>20) weight=20;
	// Fill some histograms
	fPzi_sum->Fill(Pzsum);
	
	fPz_i->Fill(Pr[0].Z());
	fPxy_i->Fill(Pr[0].X(), Pr[0].Y());
	fPlongPtrans_i->Fill(Pr[0].Z(), Pr[0].Rho());
	fPion_esum->Fill(DissEsum, Pr[0].Length());
	fPzrPze->Fill(Pr[0].Z(), Pe[0].Z());
	fKer->Fill(KER);
	fPion->Fill(Pr[0].Length());
	fKer_En1->Fill(KER,Pe[0].Energy());
	fKer_En2->Fill(KER,Pe[1].Energy());
	fKer_esum->Fill(KER,DissEsum);
	fKerTheta->Fill(TMath::Cos(TMath::DegToRad()*Theta),KER);
	if(fcon_ker->Test(KER)){
		fMolTheta->Fill(Theta);
		fMolThetaW->Fill(TMath::Cos(TMath::DegToRad()*Theta));
		for(i=0;i<mNumElec;i++){
			fEn_wKER[i]->Fill(Pe[i].Energy());
			if(fcon_en[i]->Test(Pe[i].Energy()))
			{
				if(fcon_thetamol->Test(Pr[0].Theta()))
				{
					feThetaMol[i]->Fill(Pe[i].Theta());
				}
				feTheta[i]->Fill(Pr[0].Angle(Pe[i]));
			}
		}
	}
}

ClassImp(TRemiCalcProcDiss);
