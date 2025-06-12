//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This contains the actual momentum calculation class
//----------------------------------------------------------------
#include "TRemiCalcProcMomentum.h"

#include "Parameters/TRemiMomentumParameter.h"

#include "TGo4PolyCond.h"
#include "TGo4WinCond.h"

#include "TH1.h"
#include "TH2.h"
#include "TH3.h"
#include "TMath.h"


// non-integer static consts cannot be defined in header
const Double_t TRemiCalcProcMomentum::mEMASS   = 9.10938215e-31;
const Double_t TRemiCalcProcMomentum::mECHARGE = 1.602176487e-19;
const Double_t TRemiCalcProcMomentum::mAUP     = 1.99285179e-24;
const Double_t TRemiCalcProcMomentum::mNANO    = 1e-9;
const Double_t TRemiCalcProcMomentum::mMILLI   = 1e-3;
const Double_t TRemiCalcProcMomentum::mGS2T    = 1e-4;


/**
 * \brief Principal constructor using configuration file
 * \param CalcConf ConfigFile object of the Analysis step
 * \param Particle String to identify particle group (electron or ion) in configuration file
 * \param MassMultiplier (Optional, default=1) Fixed mass multiplier for all species in a group of particles
 * \param Index (Optional, default = 0) No. to identify a species within a group of particles
 * \param HistTof (Optional) Pointer to a input histogram with the particles' time-of-flight
 */
TRemiCalcProcMomentum::TRemiCalcProcMomentum(ConfigFile *CalcConf, TString Particle, Short_t Index, TH1I* HistTof,  UInt_t ParticleID) :
	TRemiIncludeFunctions(CalcConf)
{
	TString fieldname, basename="calc_", hname, htitle, folder, basefolder = "Calc/Mom", cname, ctitle, hxtitle, hytitle, paraname;
	
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	basename = basename + Particle + "_";
	
	fieldname = basename + "massfactor";
	mMassMultiplier = fConfigFile->read(fieldname.Data(), 1.);
	fieldname = basename + "acceldirection";
	mAccelDirection = fConfigFile->read(fieldname.Data(), 1);
	mAccelDirection = TMath::Sign(1, mAccelDirection); // fix mAccelDirection o +/- 1

	mNumCases = 1;
	mCase_LaserOn_FELOn = -1;
	mCase_LaserOff_FELOn = -1;
	mCase_LaserOn_FELOff = -1;
	mCase_LaserOff_FELOff = -1;

	fieldname = "calc_use_laser_and_fel_only";
	Bool_t use_laserOn_felOn = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOn_felOn)
	{
		mCase_LaserOn_FELOn = mNumCases;
		mNumCases += 1;
	}
	fieldname = "calc_use_fel_only";
	Bool_t use_laserOff_felOn = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOff_felOn)
	{
		mCase_LaserOff_FELOn = mNumCases;
		mNumCases += 1;
	}
	fieldname = "calc_use_laser_only";
	Bool_t use_laserOn_felOff = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOn_felOff)
	{
		mCase_LaserOn_FELOff = mNumCases;
		mNumCases += 1;
	}
	fieldname = "calc_use_no_laser_no_fel";
	Bool_t use_laserOff_felOff = fConfigFile->read(fieldname.Data(), false);
	if (use_laserOff_felOff)
	{
		mCase_LaserOff_FELOff = mNumCases;
		mNumCases += 1;
	}
	
	Short_t configindex = Index / mNumCases;

	fieldname.Form( basename + "species_%i_shortname", configindex);
	mShortName = CalcConf->read (fieldname.Data(), Particle(0, 1) + TString::Format("%i", configindex));
	fieldname.Form( basename + "species_%i_longname", configindex);
	mLongName = CalcConf->read (fieldname.Data(), Particle + TString::Format("%i", configindex));
	fieldname.Form( basename + "species_%i_mass", configindex);
	mMass = CalcConf->read (fieldname.Data(), 1.);
	fieldname.Form( basename + "species_%i_charge", configindex);
	mCharge = CalcConf->read (fieldname.Data(), 1.);

	mShortNameRaw = mShortName;
	mLongNameRaw = mLongName;
	mShortNameCommon = mShortNameRaw + "Fulltrain";

	if ( (Index % mNumCases) == 0 )
	{
		mShortName += "Fulltrain";
		mLongName += " Full Bunchtrain";
	}
	else if ( (Index % mNumCases) == mCase_LaserOn_FELOn )
	{
		mShortName += "LaserOnFELOn";
		mLongName += " Laser On FEL On";
	}
	else if ( (Index % mNumCases) == mCase_LaserOff_FELOn )
	{
		mShortName += "LaserOffFELOn";
		mLongName += " Laser Off FEL On";
	}
	else if ( (Index % mNumCases) == mCase_LaserOn_FELOff )
	{
		mShortName += "LaserOnFELOff";
		mLongName += " Laser On FEL Off";
	}
	else if ( (Index % mNumCases) == mCase_LaserOff_FELOff )
	{
		mShortName += "LaserOffFELOff";
		mLongName += " Laser Off FEL Off";
	}


	//< Convert mass and charge to SI units
	mMass = mEMASS * mMass * mMassMultiplier;
	mCharge = mECHARGE * mCharge;
	mAbsCharge = TMath::Abs(mCharge);
	
	// Set identifier for this momentum calculator
	mIdentifier = ParticleID;
	
	fieldname = basename + "hist_mom_min";
	Double_t hist_mom_min = CalcConf->read(fieldname.Data(), -1.);
	fieldname = basename + "hist_mom_max";
	Double_t hist_mom_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_mom_bins";
	Int_t hist_mom_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_energy_min";
	Double_t hist_energy_min = CalcConf->read(fieldname.Data(), 0.);
	fieldname = basename + "hist_energy_max";
	Double_t hist_energy_max = CalcConf->read(fieldname.Data(), 1.);
	fieldname = basename + "hist_energy_bins";
	Int_t hist_energy_bins = CalcConf->read(fieldname.Data(), 100);

	fieldname = basename + "hist_newton_bins";
	Int_t hist_newton_bins = CalcConf->read(fieldname.Data(), 21);
	fieldname = basename + "hist_phi_bins";
	Int_t hist_phi_bins = fConfigFile->read(fieldname.Data(), 360);
	fieldname = basename + "hist_theta_bins";
	Int_t hist_theta_bins = fConfigFile->read(fieldname.Data(), 180);
	
	fieldname = basename + "hist_alpha_min";
	Double_t hist_alpha_min = CalcConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_alpha_max";
	Double_t hist_alpha_max = CalcConf->read (fieldname.Data(), 1.);
	fieldname = basename + "hist_alpha_bins";
	Int_t hist_alpha_bins = CalcConf->read (fieldname.Data(), 100);
	
	fieldname = basename + "hist_xy_min";
	Double_t hist_xy_min = CalcConf->read (fieldname.Data(), -0.);
	fieldname = basename + "hist_xy_max";
	Double_t hist_xy_max = CalcConf->read (fieldname.Data(), 1.);
	fieldname = basename + "hist_xy_bins";
	Int_t hist_xy_bins = CalcConf->read (fieldname.Data(), 100);
	
	fieldname = basename + "hist_tof_min";
	Double_t hist_tof_min = CalcConf->read (fieldname.Data(), 0.);
	fieldname = basename + "hist_tof_max";
	Double_t hist_tof_max = CalcConf->read (fieldname.Data(), 1.);
	fieldname = basename + "hist_tof_bins";
	Double_t hist_tof_bins = CalcConf->read (fieldname.Data(), 100);
	
	
	Int_t HistNumBins = CalcConf->read("calc_hist_num_bins", 50);
	
	Double_t xPol = CalcConf->read ("calc_polarization_x", 0.);
	Double_t yPol = CalcConf->read ("calc_polarization_y", 0.);
	Double_t zPol = CalcConf->read ("calc_polarization_z", 0.);
	mPolarizationAxis = TRemiPxyz (xPol, yPol, zPol);
	
	
	//-----------------//
	// Make Parameters //
	//-----------------//
	folder = basefolder;

	if (mAccelDirection == +1)
		paraname = "Par momentum global upwards";
	else if (mAccelDirection == -1)
		paraname = "Par momentum global downwards";
	else
		std::cout << "Divide by cucumber! acceldirection not unitary!!! Not using global parameters for this..." << std::endl;
	fParaMomGlobal = MakeParam<TRemiMomentumParameter> (paraname, folder);

       folder = basefolder + "/" + mShortNameRaw;
	paraname = "Par " + mShortNameRaw + " momentum";
	fParaMom = MakeParam<TRemiMomentumParameter> (paraname, folder);

	//-------------------//
	// Create histograms //
	//-------------------//

	folder = basefolder + "/" + mShortNameRaw + "/" + mShortName + "/";

	hname = "Ptrans_x_" + mShortName;
	htitle = "Transverse (x) momentum " + mLongName;
	fPtransX = MakeH1<TH1I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, folder, "P_x [a.u.]");

	hname = "Ptrans_y_" + mShortName;
	htitle = "Transverse (y) momentum " + mLongName;
	fPtransY = MakeH1<TH1I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, folder, "P_y [a.u.]");

	hname = "Plong_" + mShortName;
	htitle = "Longitudinal (z) momentum " + mLongName;
	fPlong = MakeH1<TH1I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, folder, "P_z [a.u.]");

	hname = "Ptrans_" + mShortName;
	htitle = "Transverse momentum " + mLongName ;
	fPxy = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_mom_bins, hist_mom_min, hist_mom_max, folder, "P_x [a.u.]", "P_y [a.u.]");

	hname = "Pxz_" + mShortName;
	htitle = "Momentum x vs z " + mLongName ;
	fPxz = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_mom_bins, hist_mom_min, hist_mom_max, folder, "P_x [a.u.]", "P_z [a.u.]");

	hname = "Pyz_" + mShortName;
	htitle = "Momentum y vs z " + mLongName ;
	fPyz = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_mom_bins, hist_mom_min, hist_mom_max, folder, "P_y [a.u.]", "P_z [a.u.]");

	hname = "PlongPtrans_" + mShortName;
	htitle = "Transverse (radial) momentum vs. longitudinal momentum " + mLongName;
	fPlongPtrans = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_mom_bins/2, 0, hist_mom_max, folder, "P_z [a.u.]", "P_r [a.u.]");

	hname = "Energy_" + mShortName;
	htitle = "Energy of " + mLongName;
	fEnergy = MakeH1<TH1I>(hname, htitle, hist_energy_bins, hist_energy_min, hist_energy_max, folder, "Energy [eV]");

	hname = "AnglePol_" + mShortName;
	htitle = "Angle between" + mLongName + " and polarization axis";
	fAnglePolarization = MakeSinusoidalH1<TH1I>(hname, htitle, hist_theta_bins, 0, 180, folder, "(deg)");

	hname = "Ptrans_alpha_" + mShortName;
	htitle = "Transverse (radial) momentum vs. moved portion of cyclotron trajectory of " + mLongName;
	hxtitle = "Tof_" + mShortName + " / T_c = alpha / (2 Pi)";
	hytitle = "P_r [a.u.]";
	fPtrans_alpha = MakeH2<TH2I>(hname, htitle, hist_alpha_bins, hist_alpha_min, hist_alpha_max, hist_mom_bins, 0, hist_mom_max, folder, hxtitle, hytitle);
	
	
	folder += "check/";
	
	hname = "PtotalPz_" + mShortName;
	htitle = "Total momentum vs. z momentum " + mLongName;
	fPtotalPlong = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_mom_bins, 0, hist_mom_max, folder, "P_z [a.u.]", "P_total [a.u.]");

	hname = "PtotalPx_" + mShortName;
	htitle = "Total momentum vs. x momentum " + mLongName;
	fPtotalPx = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_mom_bins, 0, hist_mom_max, folder, "P_x [a.u.]", "P_total [a.u.]");

	hname = "PtotalPy_" + mShortName;
	htitle = "Total momentum vs. y momentum " + mLongName;
	fPtotalPy = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_mom_bins, 0, hist_mom_max, folder, "P_y [a.u.]", "P_total [a.u.]");
	
	hname = "NewtonI_" + mShortName;
	htitle = "Newton iterations to get " + mLongName + " longitudinal momentum";
	fNewtonI = MakeH1<TH1I> (hname, htitle, hist_newton_bins, 0, hist_newton_bins-1, folder);
	
	folder += "input/";
	
	hname = "Num_" + mShortName;
	htitle = "Number of particles selected for momentum calculation as " + mLongName;
	fNumParticles = MakeH1<TH1I>(hname, htitle, HistNumBins, -0.5, static_cast<Double_t>(HistNumBins)-0.5, folder);
	
	hname = "XY_ConTof_" + mShortName;
	htitle = "Position with Tof condition for " + mLongName + " input";
	fXY_ConTof = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "XY_shifted_" + mShortName;
	htitle = "Position after shifting and scaling for " + mLongName + " input";
	fXY_shifted = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "Radius_" + mShortName;
	htitle = "Radius after shifting and scaling for " + mLongName + " input";
	fRadius = MakeH1<TH1I>(hname, htitle, hist_xy_bins/2, 0, hist_xy_max, folder, "Radius [mm]");
	
	hname = "XY_ConRad_" + mShortName;
	htitle = "Position after shifting and scaling for " + mLongName + " input with radius condition";
	fXY_ConRad = MakeH2<TH2I>(hname, htitle, hist_xy_bins, hist_xy_min, hist_xy_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "X [mm]", "Y [mm]");
	
	hname = "XY_Centering_" + mShortName;
	htitle = "Position after shifting and scaling for " + mLongName + " input with radius condition";
	fXY_centering = MakeH2<TH2I>(hname, htitle, 1, -1., 1., 1, -1., 1., folder, "X", "Y");
	
	hname = "Tof_" + mShortName;
	htitle = "Time of flight " + mLongName;
	fTOF = MakeH1<TH1I>(hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, folder, "TOF[ns]");
	
	hname = "X_Tof_" + mShortName;
	htitle = "X vs. Time of flight " + mLongName;
	fX_TOF = MakeH2<TH2I>(hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "TOF[ns]","X[mm]");

	hname = "Y_Tof_" + mShortName;
	htitle = "Y vs. Time of flight " + mLongName;
	fY_TOF = MakeH2<TH2I>(hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, "TOF[ns]","Y[mm]");	
	
	hname = "X_alpha_" + mShortName;
	htitle = "X-position vs. moved portion of cyclotron trajectory of " + mLongName;
	hxtitle = "Tof_" + mShortName + " / T_c = alpha / (2 Pi)";
	hytitle = "X_" + mShortName + " [mm]";
	fX_alpha = MakeH2<TH2I> (hname, htitle, hist_alpha_bins, hist_alpha_min, hist_alpha_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);

	hname = "Y_alpha_" + mShortName;
	htitle = "Y-position vs. moved portion of cyclotron trajectory of " + mLongName;
	hxtitle = "Tof_" + mShortName + " / T_c = alpha / (2 Pi)";
	hytitle = "Y_" + mShortName + " [mm]";
	fY_alpha = MakeH2<TH2I> (hname, htitle, hist_alpha_bins, hist_alpha_min, hist_alpha_max, hist_xy_bins, hist_xy_min, hist_xy_max, folder, hxtitle, hytitle);

	hname = "Rad_alpha_" + mShortName;
	htitle = "Radius vs. moved portion of cyclotron trajectory of " + mLongName;
	hxtitle = "Tof_" + mShortName + " / T_c = alpha / (2 Pi)";
	hytitle = "Rad_" + mShortName + " [mm]";
	fRad_alpha = MakeH2<TH2I> (hname, htitle, hist_alpha_bins, hist_alpha_min, hist_alpha_max, hist_xy_bins, 0, hist_xy_max, folder, hxtitle, hytitle);

	hname = "R_Tof_" + mShortName;
	htitle = "Radius vs. Time of flight " + mLongName;
	fR_TOF = MakeH2<TH2I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, hist_xy_bins, 0, hist_xy_max, folder, "TOF[ns]", "Radius [mm]");

	hname = "R_Pz_" + mShortName;
	htitle = "Radius vs. longitudinal momentum " + mLongName;
	fR_Pz = MakeH2<TH2I> (hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_xy_bins, 0, hist_xy_max, folder, "P_z [a.u.]", "Radius [mm]");

	hname = "Ptrans_Tof_" + mShortName;
	htitle = "Transverse momentum vs. Time of flight " + mLongName;
	fPtrans_TOF = MakeH2<TH2I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, hist_mom_bins, 0, hist_mom_max, folder, "TOF[ns]", "P_r [a.u.]");

	hname = "Ptrans_R_" + mShortName;
	htitle = "Transverse momentum vs. Radius " + mLongName;
	fPtrans_R = MakeH2<TH2I> (hname, htitle, hist_xy_bins, 0, hist_xy_max, hist_mom_bins, 0, hist_mom_max, folder, "Radius [mm]", "P_r [a.u.]");

	hname = "Pz_Tof_" + mShortName;
	htitle = "Longitudinal momentum vs. Time of flight " + mLongName;
	fPz_TOF = MakeH2<TH2I> (hname, htitle, hist_tof_bins, hist_tof_min, hist_tof_max, hist_mom_bins, hist_mom_min, hist_mom_max, folder, "TOF[ns]", "P_z [a.u.]");

	hname = "XYTof_" + mShortName;
	htitle = "3D Position and Time of flight" + mLongName;
	fFull3DPos = MakeH3<TH3I>(hname, htitle, hist_xy_bins/4, hist_xy_min, hist_xy_max, hist_xy_bins/4, hist_xy_min, hist_xy_max, hist_tof_bins/4, hist_tof_min, hist_tof_max, folder, "X [mm]", "Y [mm]", "Tof [ns]");

	folder = basefolder + "/" + mShortNameRaw + "/" + mShortName + "/check";
	
	hname = "PxPyPz_" + mShortName;
	htitle = "3D Momentum " + mLongName;
	fFull3DMomentum = MakeH3<TH3I>(hname, htitle, hist_mom_bins/4, hist_mom_min, hist_mom_max, hist_mom_bins/4, hist_mom_min, hist_mom_max, hist_mom_bins/4, hist_mom_min, hist_mom_max, folder, "P_x [a.u.]", "P_y [a.u.]", "P_z [a.u.]");
	
	folder = basefolder + "/" + mShortNameRaw + "/" + mShortName + "/check/energy";
	
	hname = "EnergyPz_" + mShortName;
	htitle = "Energy vs. z momentum " + mLongName;
	fEnergyPlong = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_energy_bins, hist_energy_min, hist_energy_max, folder, "P_z [a.u.]", "Energy [eV]");
	
	hname = "EnergyPx_" + mShortName;
	htitle = "Energy vs. x momentum " + mLongName;
	fEnergyPx = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_energy_bins, hist_energy_min, hist_energy_max, folder, "P_x [a.u.]", "Energy [eV]");
	
	hname = "EnergyPy_" + mShortName;
	htitle = "Energy vs. y momentum " + mLongName;
	fEnergyPy = MakeH2<TH2I>(hname, htitle, hist_mom_bins, hist_mom_min, hist_mom_max, hist_energy_bins, hist_energy_min, hist_energy_max, folder, "P_y [a.u.]", "Energy [eV]");
	
	hname = "EnergyPhi_" + mShortName;
	htitle = "Energy vs. momentum azimuthal angle " + mLongName;
	fEnergyPhi = MakeH2<TH2I>(hname, htitle, hist_phi_bins, 0, 360, hist_energy_bins, hist_energy_min, hist_energy_max, folder, "Phi [degrees]", "Energy [eV]");
	
	hname = "EnergyTheta_" + mShortName;
	htitle = "Energy vs. momentum polar angle " + mLongName;
	fEnergyTheta = MakeH2<TH2I>(hname, htitle, hist_theta_bins, 0, 180, hist_energy_bins, hist_energy_min, hist_energy_max, folder, "Theta [degrees]", "Energy [eV]");
	
	hname = "EnergyCosTh_" + mShortName;
	htitle = "Energy vs. cosine of momentum polar angle " + mLongName;
	fEnergyCosTheta = MakeH2<TH2I>(hname, htitle, hist_theta_bins, -1, 1, hist_energy_bins, hist_energy_min, hist_energy_max, folder, "cos (Theta)", "Energy [eV]");
	
	
	//-------------------//
	// Create conditions //
	//-------------------//
	// create only if the Common Name is created
	if (mShortName == mShortNameCommon)
	{
		folder = basefolder + "/" + mShortNameRaw;
		cname = "c_Tof_" + mShortNameRaw;
		ctitle = "Time-of-flight condition to select " + mLongNameRaw;
		if (HistTof)
			fConTof = MakeWinCon(cname, ctitle, HistTof->GetName(), folder);
		else 
			fConTof = MakeWinCon(cname, ctitle, hist_tof_min, hist_tof_max, "", folder);
	
		cname = "c_Pos_" + mShortNameRaw;
		ctitle = "Position condition to select " + mLongNameRaw;
		hname = "XY_ConTof_" + mShortNameCommon;
		fConPos = MakePolyCon(cname, ctitle, hname, folder);

		cname = "c_Rad_" + mShortNameRaw;
		ctitle = "Position radius condition for centering histograms" + mLongNameRaw;
		hname = "Radius_" + mShortNameCommon;
		fConRad = MakeWinCon(cname, ctitle, hname, folder);
	
		cname = "c_Energy_" + mShortNameRaw;
		ctitle = "Condition on Energy of " + mLongNameRaw;
		hname = "Energy_" + mShortNameCommon;
		fConEnergy = MakeWinCon(cname, ctitle, hname, folder);
	
		cname = "c_AnglePol_" + mShortNameRaw;
		ctitle = "Angle between Polarization and " + mLongNameRaw +  "condition";
		hname = "AnglePol_" + mShortNameCommon;
		fConAnglePol = MakeWinCon(cname, ctitle, hname, folder);
	
		cname = "c_Px_" + mShortNameRaw;
		ctitle = "Condition on X-Momentum of " + mLongNameRaw;
		hname = "Ptrans_x_" + mShortNameCommon;
		fConPx = MakeWinCon(cname, ctitle, hname, folder);
	
		cname = "c_Py_" + mShortNameRaw;
		ctitle = "Condition on Y-Momentum of " + mLongNameRaw;
		hname = "Ptrans_y_" + mShortNameCommon;
		fConPy = MakeWinCon(cname, ctitle, hname, folder);
	
		cname = "c_Pz_" + mShortNameRaw;
		ctitle = "Condition on Z-Momentum of " + mLongNameRaw;
		hname = "Plong_" + mShortNameCommon;
		fConPz = MakeWinCon(cname, ctitle, hname, folder);
	}
	else // only reload conditions
	{
		cname = "c_Tof_" + mShortNameRaw;
		fConTof = MakeWinCon(cname);
		cname = "c_Pos_" + mShortNameRaw;
		fConPos = MakePolyCon(cname);
		cname = "c_Rad_" + mShortNameRaw;
		fConRad = MakeWinCon(cname);
		cname = "c_Energy_" + mShortNameRaw;
		fConEnergy = MakeWinCon(cname);
		cname = "c_AnglePol_" + mShortNameRaw;
		fConAnglePol = MakeWinCon(cname);
		cname = "c_Px_" + mShortNameRaw;
		fConPx = MakeWinCon(cname);
		cname = "c_Py_" + mShortNameRaw;
		fConPy = MakeWinCon(cname);
		cname = "c_Pz_" + mShortNameRaw;
		fConPz = MakeWinCon(cname);
	}
}

/**
 * \brief Default constructor. Not to be used.
 */
TRemiCalcProcMomentum::TRemiCalcProcMomentum()
{
}


TRemiCalcProcMomentum::~TRemiCalcProcMomentum()
{
}

/**
 * \brief Clears internal variables for momentum calculation
 */
void TRemiCalcProcMomentum::Clear()
{
	mCalculatedParticles.clear();
}


/**
 * \brief Calculates momentum
 * \param Particles (Output) list of calculated particles
 * \param Hits list of detector hits to start calculation with
 *
 * For the longitudinal momentum the iterative Newton method is used. Its performance can be controlled by the three parameter elements NewtonPo, NewtonEpsilon and NewtonMaxI in the fParaMom parameter element for this kind of particle. If the drift length of the spectrometer is set to zero, the longitudinal momentum is calculated analytically. In this case the Newton parameter elements have no effect.
 * Both the Newton method and the analytic calculation requires a absolute time-of-flight. If this has not been set properly during the unpack step, the additional parameter element shiftT in fParaMom can be used. For further calibration, scaleT and scalePz scale the time-of-flight and the longitudinal momentum, respectively.
 *
 * The transverse momentum is calculated including the magnetic field and the cyclotron movement as described for electrons in Fischer's PhD thesis (2003). However, if the parameter element MagneticField is set to 0, the linear approximation described for ions is used.
 */
void TRemiCalcProcMomentum::CalculateMomentum(std::map<Int_t, TRemiParticle> &Particles, std::vector<TRemiDetectorHit> &Hits)
{
	// Variables used in Newton algorithm
	Float_t n_epsilon, n_tof, n_dtof, n_tof_input, n_pz, n_arg, n_sqrtarg, scalePall, n_dm, n_twoam, n_twomq;
	Int_t n_i;

	// Variables for transverse momentum
	Float_t omega, alpha, pr, phi, b_field, PtransConst;
	
	Float_t MagneticField = fParaMomGlobal->MagneticField + fParaMom->MagneticField;
	Float_t drift = fParaMomGlobal->drift + fParaMom->drift;
	Float_t accel = fParaMomGlobal->accel + fParaMom->accel;
	Float_t voltage = fParaMomGlobal->u + fParaMom->u;
	
	Float_t shiftT = fParaMomGlobal->shiftT + fParaMom->shiftT;
	Float_t shiftX = fParaMomGlobal->shiftX + fParaMom->shiftX;
	Float_t shiftY = fParaMomGlobal->shiftY + fParaMom->shiftY;
	
	Float_t lincorshiftX = fParaMomGlobal->lincorshiftX + fParaMom->lincorshiftX;
	Float_t lincorshiftY = fParaMomGlobal->lincorshiftY + fParaMom->lincorshiftY;
	
	Float_t detector_shift = fParaMomGlobal->detector_shift_tof_pz + fParaMom->detector_shift_tof_pz;
	
	Float_t shiftVx = fParaMomGlobal->shiftVx + fParaMom->shiftVx;
	Float_t shiftVy = fParaMomGlobal->shiftVy + fParaMom->shiftVy;
	
	Float_t scaleT = fParaMomGlobal->scaleT * fParaMom->scaleT;
	Float_t scaleX = fParaMomGlobal->scaleX * fParaMom->scaleX;
	Float_t scaleY = fParaMomGlobal->scaleY * fParaMom->scaleY;
	
	Float_t scalePx = fParaMomGlobal->scalePx * fParaMom->scalePx;
	Float_t scalePy = fParaMomGlobal->scalePy * fParaMom->scalePy;
	Float_t scalePz = fParaMomGlobal->scalePz * fParaMom->scalePz;
	Float_t scaleEn = fParaMomGlobal->scaleEn * fParaMom->scaleEn;
	
	Float_t rotatePhi = fParaMomGlobal->rotatePhi + fParaMom->rotatePhi;
	
//	Float_t NewtonEpsilon = fParaMomGlobal->NewtonEpsilon + fParaMom->NewtonEpsilon;
	Float_t NewtonEpsilon = fParaMomGlobal->NewtonEpsilon;
//	Float_t NewtonEpsilon = fParaMom->NewtonEpsilon;
	
//	Float_t NewtonPo = fParaMomGlobal->NewtonPo + fParaMom->NewtonPo;
	Float_t NewtonPo = fParaMomGlobal->NewtonPo;
//	Float_t NewtonPo = fParaMom->NewtonPo;
	
//	Float_t NewtonMaxI = fParaMomGlobal->NewtonMaxI + fParaMom->NewtonMaxI;
	Float_t NewtonMaxI = fParaMomGlobal->NewtonMaxI;
//	Float_t NewtonMaxI = fParaMom->NewtonMaxI;
	
	// Constant for transverse momentum
	PtransConst = 0;
	if (MagneticField)
		PtransConst = mAbsCharge * mMILLI / (2 * mAUP);

	// Constants for Newton algorithm
	n_dm = 0;
	n_twoam = 0;
	n_twomq = 0;
	if (drift)
	{
		n_dm = drift * static_cast<Float_t> (mMass / mNANO / mAUP);
		n_twoam = 2 * accel * static_cast<Float_t> (mMass / mNANO / mAUP);
		n_twomq = 2 * TMath::Abs(voltage) * static_cast<Float_t> (mMass * mAbsCharge / (mAUP*mAUP) );
	}


	for(std::vector<TRemiDetectorHit>::iterator HitsIt = Hits.begin(); HitsIt != Hits.end(); ++HitsIt)
	{
		if ( fConTof->Test(HitsIt->Tof()) ) 
		{
			// Fill Position histogram with Tof condition
			fXY_ConTof->Fill(HitsIt->X(), HitsIt->Y());
			
			if (fConPos->Test(HitsIt->X(), HitsIt->Y()))
			{
				mNewParticle = *HitsIt;
				mNewParticle.SetIdentifier(mIdentifier);
				mNewParticle.SetMass(mMass / mEMASS);
				mNewParticle.SetMassMultiplier(mMassMultiplier);
				mNewParticle.SetCharge(mCharge/mECHARGE);
				
				// Scaling and shifting of input values
				mNewParticle.SetTof( mNewParticle.Tof() - shiftT );
				mNewParticle.SetX( (mNewParticle.X() - shiftX + lincorshiftX * mNewParticle.Tof()) * scaleX );
				mNewParticle.SetY( (mNewParticle.Y() - shiftY + lincorshiftY * mNewParticle.Tof()) * scaleY );
				
				// Apply radius condition
				if (!fConRad->Test(mNewParticle.Length()))
					continue;

				n_i = 0; // initialize here, so that it is also initialized if drift == 0.

				// Longitudinal momentum in au
				n_tof_input = mNewParticle.Tof() * scaleT - detector_shift * sqrt( (mMass / mEMASS / mMassMultiplier) / (mCharge / mECHARGE));

				if (drift == 0.)
				{ // if drift length is 0, calculate momentum analytically
					n_pz = -mAccelDirection * ( n_tof_input*mNANO*n_tof_input*mNANO * TMath::Abs(voltage*mCharge) - 2*mMass*accel*accel ) / (2*n_tof_input*mNANO*accel) / mAUP;
				}
				else
				{ // use Newton iteration
					n_epsilon = n_tof_input * NewtonEpsilon; // threshold value at which the equation should be fulfille
					n_pz = NewtonPo; // set momentum to start value;
					n_arg = n_pz*n_pz + n_twomq;
					n_sqrtarg = sqrt(n_arg);
					n_tof = - n_tof_input + n_dm / n_sqrtarg + n_twoam / ( mAccelDirection * n_pz + n_sqrtarg ); // value of the function tof at initial pz
					while ( (n_i < NewtonMaxI) && (n_epsilon < fabs(n_tof) ) )
					{
						n_dtof = - n_dm * n_pz / pow(n_arg, 1.5) - mAccelDirection * n_twoam / (n_arg + mAccelDirection * n_pz * n_sqrtarg); // value of the derivative dtof/dpz at current pz
						n_pz = n_pz - n_tof / n_dtof; // Newton step to get new pz
						n_i++;
						n_arg = n_pz*n_pz + n_twomq;
						n_sqrtarg = sqrt(n_arg);
						n_tof = - n_tof_input + n_dm / n_sqrtarg + n_twoam / ( mAccelDirection * n_pz + n_sqrtarg ); // value of the funktion tof at current pz
					}
					fNewtonI->Fill(n_i); // iterations spectrum
				}

				// Transverse momentum in au
				if (MagneticField == 0.) // don't use magnetic field -> linear approximation
				{
					pr = mNewParticle.R() / mNewParticle.Tof() * static_cast<Float_t>( mMILLI * mMass / (mNANO * mAUP) );
					phi = mNewParticle.Phi(); // phi is in degrees
				}
				else // full calculation using magnetic field
				{
					b_field = TMath::Abs(mGS2T * MagneticField); // get absolute value of magnetic field in Tesla
					omega = mAbsCharge * b_field / mMass;	// Cyclotron angular frequency
					alpha = mNewParticle.Tof() * mNANO * omega;	// moved angular portion of cyclotron trajectory
					alpha = fmod(alpha, static_cast<Float_t>(TMath::TwoPi()) ); // NOTE: Alpha is in radians
					if (alpha == 0.) alpha = 0.001;
					pr = PtransConst * b_field * mNewParticle.R() / ( TMath::Abs(TMath::Sin(0.5*alpha)) );
					phi = fmod(mNewParticle.Phi() +  TMath::RadToDeg() * TMath::Sign( alpha / 2,  MagneticField * static_cast<Float_t>(mMass) ), 360); // calculation of phi (in degrees). The sign in front of alpha/2 is determined by the rotational direction of the cyclotron trajectory, which we derive from the product of B * q
				}
				mNewParticle.Mom().SetRhoPhiZ(pr, phi, n_pz);

				// Before adding the particle, check if we actually calculated momentum values
				
				if ( !TMath::IsNaN(mNewParticle.Mom().X()) && !TMath::IsNaN(mNewParticle.Mom().Y()) && !TMath::IsNaN(mNewParticle.Mom().Z()) && (n_i != NewtonMaxI) )
				{
					// Final scaling of momenta
					scalePall = TMath::Sqrt(scaleEn);
					mNewParticle.Mom().SetXYZ(mNewParticle.Mom().X() * scalePx * scalePall - shiftVx * mMass/mEMASS, mNewParticle.Mom().Y() * scalePy * scalePall - shiftVy * mMass/mEMASS, mNewParticle.Mom().Z() * scalePz * scalePall);
					mNewParticle.Mom().RotateZ(rotatePhi);
					
					// Check energy, momentum, and angle conditions and add new particle to list
					if (fConEnergy->Test(mNewParticle.Energy()) &&
						fConPx->Test(mNewParticle.Mom().X()) &&
						fConPy->Test(mNewParticle.Mom().Y()) &&
						fConPz->Test(mNewParticle.Mom().Z()) &&
						fConAnglePol->Test(mNewParticle.Mom().Angle(mPolarizationAxis)))
					{
						UInt_t particle_index = Particles.size();
						Particles[particle_index] = mNewParticle;
						mCalculatedParticles.push_back(&Particles[particle_index]);
					}
				}
			}
		}
	}

}

/**
 * \brief Fills momentum related histograms
 */
void TRemiCalcProcMomentum::FillMomentumHistograms()
{
	Int_t NumParticles = 0;
	for (std::vector<TRemiParticle*>::iterator PartIt = mCalculatedParticles.begin(), End = mCalculatedParticles.end(); PartIt != End; ++PartIt)
	{
		fPtransX->Fill((*PartIt)->Mom().X());
		fPtransY->Fill((*PartIt)->Mom().Y());
		fPlong->Fill((*PartIt)->Mom().Z());
		fPlongPtrans->Fill((*PartIt)->Mom().Z(), (*PartIt)->Mom().Rho());
		fPxy->Fill((*PartIt)->Mom().X(), (*PartIt)->Mom().Y());
		fPxz->Fill((*PartIt)->Mom().X(), (*PartIt)->Mom().Z());
		fPyz->Fill((*PartIt)->Mom().Y(), (*PartIt)->Mom().Z());
		fEnergy->Fill( (*PartIt)->Energy() );
		fEnergyPlong->Fill( (*PartIt)->Mom().Z(), (*PartIt)->Energy());
		fEnergyPx->Fill( (*PartIt)->Mom().X(), (*PartIt)->Energy());
		fEnergyPy->Fill( (*PartIt)->Mom().Y(), (*PartIt)->Energy());
		fEnergyPhi->Fill( (*PartIt)->Mom().Phi(), (*PartIt)->Energy());
		fEnergyTheta->Fill( (*PartIt)->Mom().Theta(), (*PartIt)->Energy());
		fEnergyCosTheta->Fill( (*PartIt)->Mom().Z()/(*PartIt)->Mom().Length(), (*PartIt)->Energy());
		fPtotalPlong->Fill( (*PartIt)->Mom().Z(), (*PartIt)->Mom().Length());
		fPtotalPx->Fill( (*PartIt)->Mom().X(), (*PartIt)->Mom().Length());
		fPtotalPy->Fill( (*PartIt)->Mom().Y(), (*PartIt)->Mom().Length()); 
		fAnglePolarization->Fill( (*PartIt)->Mom().Angle(mPolarizationAxis) );
		
		fFull3DMomentum->Fill( (*PartIt)->Mom().X(), (*PartIt)->Mom().Y(), (*PartIt)->Mom().Z() );

		// Also fill some check histograms with the scaled and shifted position values
		Float_t MagneticField = fParaMomGlobal->MagneticField + fParaMom->MagneticField;
		Float_t alpha = ((*PartIt)->Tof()  * mNANO * mAbsCharge * TMath::Abs(mGS2T * MagneticField))/TMath::TwoPi() / mMass;
		fX_alpha->Fill(alpha, (*PartIt)->X() );
		fY_alpha->Fill(alpha, (*PartIt)->Y() );
		fRad_alpha->Fill(alpha, (*PartIt)->R() );
		fPtrans_alpha->Fill(alpha, (*PartIt)->Mom().Rho() );

		fR_TOF->Fill( (*PartIt)->Tof(), (*PartIt)->R() );
		fXY_shifted->Fill( (*PartIt)->X(), (*PartIt)->Y() );
		fFull3DPos->Fill( (*PartIt)->X(), (*PartIt)->Y(), (*PartIt)->Tof() );
		
		fR_Pz->Fill( (*PartIt)->Mom().Z(), (*PartIt)->R() );
		fPtrans_TOF->Fill( (*PartIt)->Tof(), (*PartIt)->Mom().Rho() );
		fPtrans_R->Fill( (*PartIt)->R(), (*PartIt)->Mom().Rho());
		fPz_TOF->Fill((*PartIt)->Tof(), (*PartIt)->Mom().Z());
		
		// check histograms for LinCor correction of electron wiggles
		fTOF->Fill( (*PartIt)->Tof() );
		fX_TOF->Fill( (*PartIt)->Tof() , (*PartIt)->X() );
		fY_TOF->Fill( (*PartIt)->Tof() , (*PartIt)->Y() );
		
		// Centering histograms
		fRadius->Fill( (*PartIt)->Length() );
		fXY_ConRad->Fill( (*PartIt)->X(), (*PartIt)->Y() );
		fXY_centering->Fill( (*PartIt)->X(), (*PartIt)->Y() );
		
		
		
		NumParticles++;
	}
	fNumParticles->Fill(NumParticles);
}



ClassImp(TRemiCalcProcMomentum);
