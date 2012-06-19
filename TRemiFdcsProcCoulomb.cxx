#include "TRemiFdcsProcCoulomb.h"

#include "TRemiPxyz.h"
#include "TRemiFdcsParameter.h"

#include "TString.h"

/**
 * \brief Default constructor
 */
TRemiFdcsProcCoulomb::TRemiFdcsProcCoulomb() :TRemiIncludeFunctions("Fdcs.conf")
{
	ConfigFile *FdcsConfig = new ConfigFile ("Fdcs.conf");
	Init(FdcsConfig);
}

/**
 * \brief Constructor with a ConfigFile object being transmitted
 */
TRemiFdcsProcCoulomb::TRemiFdcsProcCoulomb(ConfigFile *FdcsConfig) :TRemiIncludeFunctions("Fdcs.conf")
{
	Init(FdcsConfig);
}

/**
 * \brief Destructor
 */
TRemiFdcsProcCoulomb::~TRemiFdcsProcCoulomb()
{
}

/**
 * \brief Initialise member objects
 */
void TRemiFdcsProcCoulomb::Init (ConfigFile *FdcsConfig)
{
	//-----------------------//
	// Load member constants //
	//-----------------------//

	mNumScat = FdcsConfig->read ("coulomb_num_scat_ang", 1);
	mNumThetaM = FdcsConfig->read ("coulomb_num_phi_mol", 1);
	mNumKer = FdcsConfig->read ("coulomb_num_ker_mol", 1);
	mNumEn1 = FdcsConfig->read ("coulomb_num_en1", 1);

	//-----------------------------------//
	// Load constants for initialisation //
	//-----------------------------------//
	Double_t hist_scat_min = FdcsConfig->read ("coulomb_hist_scat_min", 0.); // minimum scattering angle to plot
	Double_t hist_scat_max = FdcsConfig->read ("coulomb_hist_scat_max", 45.); // maximum scattering angle to plot
	Int_t hist_scat_bins = FdcsConfig->read ("coulomb_hist_scat_bins", 90); // number of bins in scattering angle histograms

	Double_t hist_en1_min = FdcsConfig->read ("coulomb_hist_en1_min", 0.); // minimum first electron energy to plot
	Double_t hist_en1_max = FdcsConfig->read ("coulomb_hist_en1_max", 200.); // maximum first electron energy to plot
	Int_t hist_en1_bins = FdcsConfig->read("coulomb_hist_en1_bins", 50); // number of bins in first electron energy histograms

	Double_t hist_thetaM_min = FdcsConfig->read ("coulomb_hist_thetaM_min", 0.); // minimum polar angle of mol. axis to plot
	Double_t hist_thetaM_max = FdcsConfig->read ("coulomb_hist_thetaM_max", 90.); // maximum polar angle of mol. axis to plot
	Int_t hist_thetaM_bins = FdcsConfig->read ("coulomb_hist_thetaM_bins", 90); // number of bins in polar angle of mol. axis histograms

	Double_t hist_phiM_min = FdcsConfig->read ("coulomb_hist_PhiM_min", 0.); // minimum azimuthal angle of mol. axis to plot
	Double_t hist_phiM_max = FdcsConfig->read ("coulomb_hist_PhiM_max", 180.); // maximum azimuthal angle of mol. axis to plot
	Int_t hist_phiM_bins = FdcsConfig->read ("coulomb_hist_PhiM_bins", 90); // number of bins in azimuthal angle of mol. axis histograms

	Double_t hist_3d_thetaM_min = FdcsConfig->read ("coulomb_3d_hist_thetaM_min", 0.); // minimum polar angle of mol. axis to plot in 3d plots
	Double_t hist_3d_thetaM_max = FdcsConfig->read ("coulomb_3d_hist_thetaM_max", 180.); // maximum polar angle of mol. axis to plot in 3d plots
	Int_t hist_3d_thetaM_bins = FdcsConfig->read ("coulomb_3d_hist_thetaM_bins", 16); // number of bins in polar angle of mol. axis histograms  in 3d plots

	Double_t hist_3d_phiM_min = FdcsConfig->read ("coulomb_3d_hist_phiM_min", 0.); // minimum azimuthal angle of mol. axis to plot in 3d plots
	Double_t hist_3d_phiM_max = FdcsConfig->read ("coulomb_3d_hist_phiM_max", 360.); // maximum azimuthal angle of mol. axis to plot in 3d plots
	Int_t hist_3d_phiM_bins = FdcsConfig->read ("coulomb_3d_hist_phiM_bins", 30); // number of bins in azimuthal angle of mol. axis histograms in 3d plots

	mNumCoulomb = FdcsConfig->read ("coulomb_num_coulombments", 0);	
	mIonMass = 1823 * FdcsConfig->read("coulomb_ion_mass_amu", 1);	// mass of the ion

	//-------------------//
	// Create histograms //
	//-------------------//

	TString basefolder, folder, name, title, axisname;
	Long_t i,j; // loop variables, have to be Long_t because TString additions will fail with Int_t

	basefolder = "Fdcs/Coul";

	// Histograms averaged over all phi angles
	fTheta_KER = std::vector< std::vector<TH1F*> > (mNumEn1);
	fTheta_Scat = std::vector< std::vector<TH1F*> > (mNumEn1);
	fMol_Scat = std::vector< std::vector<TH2F*> > (mNumEn1);
	fMol_KER = std::vector< std::vector<TH2F*> > (mNumEn1);
	fTheta_e1_KER = std::vector< std::vector<TH1F*> > (mNumEn1);
	fTheta_e1_Mol = std::vector< std::vector<TH1F*> > (mNumEn1);
	fQTheta = std::vector< std::vector<TH1F*> > (mNumEn1);
	fQMag = std::vector< std::vector<TH1F*> > (mNumEn1);
	
	for(j=0; j<mNumEn1; j++)
	{
		fTheta_KER[j] = std::vector<TH1F*> (mNumKer);
		fTheta_Scat[j] = std::vector<TH1F*> (mNumScat);
		fMol_Scat[j] = std::vector<TH2F*> (mNumScat);
		fMol_KER[j] = std::vector<TH2F*> (mNumKer);
		fTheta_e1_KER[j] = std::vector<TH1F*> (mNumKer);
		fTheta_e1_Mol[j] = std::vector<TH1F*> (mNumKer);
		fQTheta[j] = std::vector<TH1F*> (mNumKer);
		fQMag[j] = std::vector<TH1F*> (mNumKer);
		
		folder = basefolder + "/mol/Ker";
		for(i=0; i<mNumKer; i++)
		{
			name = "C_Mol_thetaK_"; name += j; name += i;
			title = "Molecular angle for KER condition "; title+= i;
			fTheta_KER[j][i] = MakeSinusoidalH1<TH1F> (name, title, "coulomb_hist_ThetaM_bins", "coulomb_hist_ThetaM_min", "coulomb_hist_ThetaM_max", folder);
			
			name = "C_Mol_axisK_"; name += j; name += i;
			title = "Molecular axis map for KER condition "; title+= i;
			fMol_KER[j][i] = MakeSphericalH2<TH2F> (name, title, "coulomb_hist_ThetaM_bins", "coulomb_hist_ThetaM_min", "coulomb_hist_ThetaM_max", "coulomb_hist_PhiM_bins", "coulomb_hist_PhiM_min", "coulomb_hist_PhiM_max", folder, "Theta_M", "Phi_M");
			
			name = "C_e1_thetaK_"; name += j; name += i;
			title = "Theta e1 in molecular frame "; title+= i;
			fTheta_e1_KER[j][i] = MakeSinusoidalH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder+"/e1");
			
			name = "C_e1M_thetaK_"; name += j; name += i;
			title = "Theta e1 in molecular frame "; title+= i;
			fTheta_e1_Mol[j][i] = MakeSinusoidalH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder+"/e1");
			
			name = "C_q_thetaK_"; name += j; name += i;
			title = "q Theta for different KER "; title+= i;
			fQTheta[j][i] = MakeSinusoidalH1<TH1F> (name, title, "fdcs_hist_scat_bins", "fdcs_hist_scat_min", "fdcs_hist_scat_max", folder+"/q", "Theta q [deg.]");
			
			name = "C_q_magK_"; name += j; name += i;
			title = "q magnitude for different KER "; title+= i;
			fQMag[j][i] = MakeH1<TH1F> (name, title, "fdcs_hist_kk_bins", "fdcs_hist_kk_min", "fdcs_hist_kk_max", folder+"/q", "|q| [a.u.]");
		}

		folder = basefolder + "/mol/Scat";
		for(i=0; i<mNumScat; i++)
		{
			name = "C_Mol_thetaS_"; name += j; name += i;
			title = "Molecular angle for scat. angle condition "; title+= i;
			fTheta_Scat[j][i] = MakeSinusoidalH1<TH1F> (name, title, "coulomb_hist_ThetaM_bins", "coulomb_hist_ThetaM_min", "coulomb_hist_ThetaM_max", folder);
			
			name = "C_Mol_axisS_"; name += j; name += i;
			title = "Molecular axis map for scat. angle condition "; title+= i;
			fMol_Scat[j][i] = MakeSphericalH2<TH2F> (name, title, "coulomb_hist_ThetaM_bins", "coulomb_hist_ThetaM_min", "coulomb_hist_ThetaM_max", "coulomb_hist_PhiM_bins", "coulomb_hist_PhiM_min", "coulomb_hist_PhiM_max", folder, "Theta_M", "Phi_M");
		}
	}
	
	//-------------------------------------------------------------------//
	// Histograms for analysis of molecular axis depending on kinematics //
	//-------------------------------------------------------------------//
	folder = basefolder + "/mol";

	fMol_Theta_all = MakeSinusoidalH1<TH1F> ("O_MolTheta", "Polar angle of molecular axis", hist_thetaM_bins, hist_thetaM_min, hist_thetaM_max, folder);
	fMol_Phi_all = MakeH1<TH1F> ("O_MolPhi", "Azimuthal angle of molecular axis", hist_phiM_bins, hist_phiM_min, hist_phiM_max, folder);
	fMol_all = MakeSphericalH2<TH2F> ("O_MolAxis", "Molecular axis", hist_3d_thetaM_bins, hist_3d_thetaM_min, hist_3d_thetaM_max, hist_3d_phiM_bins, hist_3d_phiM_min, hist_3d_phiM_max, folder, "Theta_M", "Phi_M");
	fMol_Qangle_all = MakeSinusoidalH1<TH1F> ("O_Mol_Qangle", "Angle between molecular axis and q", hist_thetaM_bins, hist_thetaM_min, 2*hist_thetaM_max, folder);
	fMol_QangleSym_all = MakeSinusoidalH1<TH1F> ("O_Mol_QangleS", "Angle between molecular axis and q", hist_thetaM_bins/2, hist_thetaM_min, hist_thetaM_max, folder);

	//--------------------------------------------------------------//
	// Histograms and constants for aligned molecular axis analysis //
	//--------------------------------------------------------------//
	if (mNumCoulomb>0)
	{
		TString fieldname, basename="align_";
		mCoulombPhi = std::vector<Double_t> (mNumCoulomb);
		mCoulombTheta = std::vector<Double_t> (mNumCoulomb);
		fThetaE1_Coulomb = std::vector<TH1F*> (mNumCoulomb);
		fEnE1_Coulomb = std::vector<TH1F*> (mNumCoulomb);
		for (i=0; i<mNumCoulomb; i++) // loop over alignments
		{
			// Read current phi an theta angle from config file
			fieldname = basename + "mol_phi_" + i;
			mCoulombPhi[i] = FdcsConfig->read(fieldname.Data(), 0.);
			fieldname = basename + "mol_theta_" + i;
			mCoulombTheta[i] = FdcsConfig->read(fieldname.Data(), 0.);

			// make histograms
			folder = basefolder + "/align/" + i + "/other";

			name = "A_Scat_"; name += i;
			title = "Scattering angle for phi_M="; title += mCoulombPhi[i]; title += " theta_M="; title += mCoulombTheta[i];
			fThetaE1_Coulomb[i] = MakeSinusoidalH1<TH1F> (name, title, hist_scat_bins, hist_scat_min, hist_scat_max, folder);

			name = "A_EnE1_"; name += i;
			title = "First electron energy for phi_M="; title += mCoulombPhi[i]; title += " theta_M="; title += mCoulombTheta[i];
			fEnE1_Coulomb[i] = MakeH1<TH1F> (name, title, hist_en1_bins, hist_en1_min, hist_en1_max, folder);
		}
	}


	// momentum transfer histograms
	folder = basefolder + "/q";
	fQ = MakeH1<TH1F> ("C_q", "Momentum transfer", "fdcs_hist_kk_bins", "fdcs_hist_kk_min", "fdcs_hist_kk_max", folder, "|q| [a.u.]");
	fQ_Theta = MakeSinusoidalH1<TH1F> ("C_Theta_q", "Momentum transfer polar angle", "fdcs_hist_scat_bins", "fdcs_hist_scat_min", "fdcs_hist_scat_max", folder, "Theta q [deg.]");
	fQ_KER = MakeH2<TH2F> ("C_q_KER", "Momentum transfer vs. KER", "fdcs_hist_kk_bins", "fdcs_hist_kk_min", "fdcs_hist_kk_max", "coulomb_hist_KER_bins", "coulomb_hist_KER_min", "coulomb_hist_KER_max", folder, "|q| [a.u.]", "KER [eV]");

	// additional histograms
	folder = basefolder + "/other";
	fMomM = MakeH1<TH1F> ("C_IonMom", "Momentum of the fragment ion", "coulomb_hist_mom_bins", "coulomb_hist_mom_min", "coulomb_hist_mom_max", folder, "|p| [a.u.]");
	fEn_E1 = MakeH1<TH1F> ("C_En1", "Energy electron 1", "fdcs_hist_en1_bins", "fdcs_hist_en1_min", "fdcs_hist_en1_max", folder, "E_e1 [eV]");
	fKER = MakeH1<TH1F> ("C_IonKER", "KER of the fragment ion", "coulomb_hist_KER_bins", "coulomb_hist_KER_min", "coulomb_hist_KER_max", folder, "KER [eV]");
	fPhiM = MakeH1<TH1F> ("C_PhiM", "Azimuthal angle of mol. axis", "coulomb_hist_phiM_bins", "coulomb_hist_phiM_min", "coulomb_hist_phiM_max", folder);
	fScat_C = MakeSinusoidalH1<TH1F> ("C_Scat", "Polar angle of 1st electron", "fdcs_hist_scat_bins", "fdcs_hist_scat_min", "fdcs_hist_scat_max", folder);
	fThetaM = MakeSinusoidalH1<TH1F> ("C_ThetaM", "Polar angle of mol. axis", "coulomb_hist_ThetaM_bins", "coulomb_hist_ThetaM_min", "coulomb_hist_ThetaM_max", folder, "Theta mol. [deg.]");
	fThetaM_Scat = MakeH2<TH2F> ("C_ThetaM_Scat", "Mol. Theta vs. e1 scat. angle", "fdcs_hist_scat_bins", "fdcs_hist_scat_min", "fdcs_hist_scat_max", "coulomb_hist_ThetaM_bins", "coulomb_hist_ThetaM_min", "coulomb_hist_ThetaM_max", folder, "Theta e1", "Theta mol.");

	cout << "**** TRemiFdcsProcCoulomb: Created Histograms" << endl;

	//-------------------//
	// Create conditions //
	//-------------------//

	Double_t thetaM_values[mNumThetaM+1];
	for (i=0; i<=mNumThetaM; i++)
		thetaM_values[i] = 0;
	fconar_theta_m = MakeIncWinCondArray("C_c_thetaM", mNumThetaM, thetaM_values, "C_ThetaM", basefolder);

	Double_t en1_values[mNumEn1+1];
	for (i=0; i<=mNumEn1; i++)
		en1_values[i] = 0;
	fconar_en_e1 = MakeIncWinCondArray("C_c_en1", mNumEn1, en1_values, "C_En1", basefolder);
	
	Double_t scat_values[mNumScat+1];
	for (i=0; i<=mNumScat; i++)
		scat_values[i] = 0;
	fconar_scat = MakeIncWinCondArray("C_c_scat", mNumScat, scat_values, "C_Scat", basefolder);
	
	Double_t ker_values[mNumKer+1];
	for (i=0; i<=mNumKer; i++)
		ker_values[i] = 0;
	fconar_KER = MakeIncWinCondArray("C_c_KER", mNumKer, scat_values, "C_IonKER", basefolder);

	cout << "**** TRemiFdcsProcCoulomb: Created conditions" << endl;
	
	//-------------------//
	//  Create pictures  //
	//-------------------//
	TString picname, pictitle;
	
	fPic_Mol_Theta = std::vector<TGo4Picture*> (mNumEn1);
	fPic_Mol_AxisS = std::vector<TGo4Picture*> (mNumEn1);
	fPic_Mol_Ker = std::vector<TGo4Picture*> (mNumEn1);
	fPic_Mol_AxisK = std::vector<TGo4Picture*> (mNumEn1);
	
	for(j=0; j<mNumEn1; j++)
	{
		picname = "Theta_Scat_"; picname += j;
	  pictitle = "Molecular polar angle pic for condition En_e1 "; pictitle += j;
	  fPic_Mol_Theta[j] = MakePicture(picname, pictitle, "Fdcs/Coul/En1/Scat", (mNumEn1-1)/3+1, 3);
		
		picname = "Theta_AxisS_"; picname += j;
	  pictitle = "Molecular axis pic for condition En_e1 "; pictitle += j;
	  fPic_Mol_AxisS[j] = MakePicture(picname, pictitle, "Fdcs/Coul/En1/Scat", (mNumEn1-1)/3+1, 3);
		
		picname = "Theta_Ker_"; picname += j;
	  pictitle = "Molecular polar angle pic for condition En_e1 "; pictitle += j;
	  fPic_Mol_Ker[j] = MakePicture(picname, pictitle, "Fdcs/Coul/En1/KER", (mNumEn1-1)/3+1, 3);
		
		picname = "Theta_AxisK_"; picname += j;
	  pictitle = "Molecular axis pic for condition En_e1 "; pictitle += j;
	  fPic_Mol_AxisK[j] = MakePicture(picname, pictitle, "Fdcs/Coul/En1/KER", (mNumEn1-1)/3+1, 3);
		
		for(i=0; i<mNumScat; i++)
		{
			AddHistToPicture(fTheta_Scat[j][i], fPic_Mol_Theta[j], i/3, i%3);
			AddHistToPicture(fMol_Scat[j][i], fPic_Mol_AxisS[j], i/3, i%3);
		}
		for(i=0; i<mNumKer; i++)
		{
			AddHistToPicture(fTheta_KER[j][i], fPic_Mol_Ker[j], i/3, i%3);
			AddHistToPicture(fMol_KER[j][i], fPic_Mol_AxisK[j], i/3, i%3);
		}
	}
	
	cout << "**** TRemiFdcsProcCoulomb: Created pictures" << endl;
}

/**
 * \brief Runs the analysis on an event with oriented molecule information
 * \param Mol Momentum information on a ionic fragment in the molecular frame
 * \param Pe1 First electron momentum vector
 * \param Pq Momentum transfer vector
 * \param ParaFdcs Parameter object of the Fdcs step
 * \param scale_current Current Fdcs scale factor for event
 */
void TRemiFdcsProcCoulomb::AnalyseEvent(TRemiPxyz *Mol, TRemiPxyz *Pe1, TRemiPxyz *Pq, TRemiFdcsParameter *ParaFdcs, Float_t scale_current)
{
	Long_t i,j;
	Pini = new TRemiPxyz (0, 0, ParaFdcs->P_Proj, kTRUE);
	
	// fill general spectra
	Double_t KER = 2*Mol->Energy(mIonMass);
	fKER->Fill(KER, scale_current);
	fEn_E1->Fill(Pe1->Energy());
	fScat_C->Fill(Pe1->Theta(), scale_current);
	fMomM->Fill(Mol->Length(), scale_current);
	fPhiM->Fill(Mol->PhiSym(), scale_current);
	fThetaM->Fill(Mol->Theta(), scale_current);
	fThetaM_Scat->Fill(Pe1->Theta(), Mol->Theta(), scale_current);
	
	// rotate momenta
	Mol->RotateZ( -1*(Pq->Phi()) );
	Pe1->RotateZ( -1*(Pq->Phi()) );
	
	// mometum transfer
	//*Pq = *Pini - *Pe1;
	fQ->Fill(Pq->Length());
	fQ_Theta->Fill(Pq->Theta());
	fQ_KER->Fill(Pq->Length(), KER);
	
	for(j=0; j<mNumEn1; j++)
	{
		if( (fconar_en_e1->At(j))->Test(Pe1->Energy()) )
		{
			// molecula theta angle for different ker
			for(i=0; i<mNumKer; i++)
			{
				if( (fconar_KER->At(i))->Test(KER) )
				{
					fTheta_KER[j][i]->Fill(Mol->Theta());
					fTheta_e1_KER[j][i]->Fill(TMath::Abs(Pe1->Theta() - Mol->Theta()));
					fMol_KER[j][i]->Fill(Mol->Theta(), Mol->Phi());
					if( fconar_theta_m->At(0)->Test(Mol->Theta()) )
						fTheta_e1_Mol[j][i]->Fill(Pe1->Theta());
					fQTheta[j][i]->Fill(Pq->Theta());
					fQMag[j][i]->Fill(Pq->Length());
				}
			}
			// molecula theta angle for different scattering angles
			for(i=0; i<mNumScat; i++)
			{
				if( (fconar_scat->At(i))->Test(Pe1->Theta()) )
				{
					fTheta_Scat[j][i]->Fill(Mol->Theta());
					fMol_Scat[j][i]->Fill(Mol->Theta(), Mol->Phi());
				}
			}
			
			Double_t qangle = Mol->Angle(*Pq);
			Double_t qangle_sym = (qangle<90) ? qangle : 180-qangle;
			
			fMol_Phi_all->Fill(Mol->PhiSym(), scale_current);
			fMol_Theta_all->Fill(Mol->ThetaSym(), scale_current);
			fMol_all->Fill(Mol->Theta(), Mol->Phi(), scale_current);
			fMol_Qangle_all->Fill(qangle, scale_current);
			fMol_QangleSym_all->Fill(qangle_sym, scale_current);
		}//if 'fconar_en_e1'
	}//for 'mNumEn1'
}

ClassImp(TRemiFdcsProcCoulomb);

