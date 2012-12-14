//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This is the main processing file for the ExtractMBS step
//----------------------------------------------------------------
#include "TRemiFelPulseProc.h"

#include "TMath.h"
#include "TClass.h"

#define FEMTO 1e-15
#define HZ2EV 4.13567e-15

/**
 * \brief Default constructor. Not usable!
 */
TRemiFelPulseProc::TRemiFelPulseProc ()
: TGo4EventProcessor()
{
}

/**
 * \brief Constructor to be used
 */
TRemiFelPulseProc::TRemiFelPulseProc(const char* name)
: TGo4EventProcessor(name), TRemiIncludeFunctions("cFelPulse.conf")
{
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//
	
	mNumPoints = fConfigFile->read("num_input_points", 10);
	mAcOrder = fConfigFile->read("autocorrelation_order", 2);
	input_points_frequency_diff = fConfigFile->read("input_points_frequency_diff", 1.) / HZ2EV;
// 	input_points_frequency_center = fConfigFile->read("input_points_frequency_center", 0.) / HZ2EV;
	input_points_time_center = fConfigFile->read("input_points_time_center", 0.);
	input_points_time_diff = 1 / ( mNumPoints * input_points_frequency_diff);
	
	mTauMin = fConfigFile->read("tau_min", -1);
	mTauMax = fConfigFile->read("tau_max", 1);
	Int_t hist_tau_bins = fConfigFile->read("hist_tau_bins", 100);
	
	//-------------------//
	// Create histograms //
	//-------------------//
	
	
	//-------------------//
	// Create parameters //
	//-------------------//
	fParaInput = MakeParam<TRemiGaussParameter>("Par Input Gauss", "");
	fParaTimeFilter = MakeParam<TRemiGaussParameter>("Par Time Filter", "");
	fDelayParameter = MakeParam<TRemiDelayParameter>("Par delay", "");
	
	//----------------------//
	// Create other objects //
	//----------------------//
	
	fRandom = TRandom3(0);
	fFourierBack = TVirtualFFT::FFT(1, &mNumPoints, "C2CFORWARD");
// 	fFourier = new TFFTComplex(mNumPoints, kFALSE);
// 	fFourier->Init("ES", -1, 0);
	fFourier = TVirtualFFT::FFT(1, &mNumPoints, "C2CBACKWARD");
	
	mFrequencyAxis = std::vector<Double_t>(mNumPoints);
	mTimeAxis = std::vector<Double_t>(mNumPoints);
	mSpectralIntensity = std::vector<Double_t>(mNumPoints);
	mSpectralEfield = std::vector<TComplex>(mNumPoints);
	mTemporalEfield = std::vector<TComplex>(mNumPoints);
	mDelayedTemporalEfield = std::vector<TComplex>(mNumPoints);
	mTimeFilter = std:: vector<Double_t>(mNumPoints);
	mDelayedTimeFilter = std:: vector<Double_t>(mNumPoints);
	for (Int_t i =0; i<mNumPoints; i++)
	{
		mFrequencyAxis[i] = (static_cast<Double_t>(i) * input_points_frequency_diff) * HZ2EV;
		mTimeAxis[i] = (input_points_time_center + static_cast<Double_t>(i - mNumPoints/2) * input_points_time_diff) / FEMTO;
	}
	
	fPicGraphs = MakePicture("PicGraphs", "Graphs changed during each event", "", 2, 3);
	
	fGraphInput = MakeGraph("Input", "Input Spectrum", mNumPoints, &mFrequencyAxis[0], &mSpectralIntensity[0]);
	AddGraphToPicture(fGraphInput, fPicGraphs, 0, 0);
	fPicGraphs->Pic(0, 0)->SetDrawOption("AL");
	fGraphInputCheck = MakeGraph("InputC", "Input Check", mNumPoints);
	AddGraphToPicture(fGraphInputCheck, fPicGraphs, 0, 0);
	fPicGraphs->Pic(0, 0)->SetDrawOption("AL");
	fPicGraphs->Pic(0, 0)->SetLineAtt(2, 1, 1);
	fGraphSpectralFieldReal = MakeGraph("SField Real", "Real part of initial spectral E-field", mNumPoints, &mFrequencyAxis[0], &mSpectralIntensity[0]);
	AddGraphToPicture(fGraphSpectralFieldReal, fPicGraphs, 0, 1);
	fPicGraphs->Pic(0, 1)->SetDrawOption("AL");
	fGraphSpectralFieldImaginary = MakeGraph("SField Im", "Imaginary part of initial spectral E-field", mNumPoints, &mFrequencyAxis[0], &mSpectralIntensity[0]);
	AddGraphToPicture(fGraphSpectralFieldImaginary, fPicGraphs, 0, 1);
	fPicGraphs->Pic(0, 1)->SetDrawOption("AL");
	fPicGraphs->Pic(0, 1)->SetLineAtt(2,1,1);
	
	fGraphTemporalFieldReal = MakeGraph("TField Real", "Real part of initial temporal E-field", mNumPoints, &mTimeAxis[0], &mTimeFilter[0]);
	AddGraphToPicture(fGraphTemporalFieldReal, fPicGraphs, 0, 2);
	fPicGraphs->Pic(0, 2)->SetDrawOption("AL");
	fGraphTemporalFieldImaginary = MakeGraph("TField Im", "Imaginary part of initial temporal E-field", mNumPoints, &mTimeAxis[0], &mTimeFilter[0]);
	AddGraphToPicture(fGraphTemporalFieldImaginary, fPicGraphs, 0, 2);
	fPicGraphs->Pic(0, 2)->SetLineAtt(2,1,1);
	fPicGraphs->Pic(0, 2)->SetDrawOption("AL");
	
	fGraphTimeFilter = MakeGraph("Time filter", "Time filter", mNumPoints);
	AddGraphToPicture(fGraphTimeFilter, fPicGraphs, 1, 0);
	fPicGraphs->Pic(1, 0)->SetDrawOption("AL");
	fGraphFinalTemporalIntensity = MakeGraph("TIntensity Final", "Resulting temporal intensity", mNumPoints);
	AddGraphToPicture(fGraphFinalTemporalIntensity, fPicGraphs, 1, 1);
	fPicGraphs->Pic(1, 1)->SetDrawOption("AL");
	fGraphFinalSpectralIntensity = MakeGraph("SIntensity Final", "Resulting spectral intensity", mNumPoints);
	AddGraphToPicture(fGraphFinalSpectralIntensity, fPicGraphs, 1, 2);
	fPicGraphs->Pic(1, 2)->SetDrawOption("AL");
	
	fGraphFinalSpectralFieldReal = MakeGraph("SField Final Real", "Real part of resulting spectral E-field", mNumPoints, &mFrequencyAxis[0], &mSpectralIntensity[0]);
	fGraphFinalSpectralFieldImaginary = MakeGraph("SField Final Im", "Imaginary part of resulting spectral E-field", mNumPoints, &mFrequencyAxis[0], &mSpectralIntensity[0]);
	fGraphFinalSpectralPhase= MakeGraph("SField Final Phase", "Phase of resulting spectral E-field", mNumPoints, &mFrequencyAxis[0], &mSpectralIntensity[0]);
	
	fGraphFinalTemporalFieldReal = MakeGraph("TField Final Real", "Real part of resulting temporal E-field", mNumPoints, &mTimeAxis[0], &mSpectralIntensity[0]);
	fGraphFinalTemporalFieldImaginary = MakeGraph("TField Final Im", "Imaginary part of resulting temporal E-field", mNumPoints, &mTimeAxis[0], &mSpectralIntensity[0]);
	fGraphFinalTemporalPhase= MakeGraph("TField Final Phase", "Phase of resulting temporal E-field", mNumPoints, &mTimeAxis[0], &mSpectralIntensity[0]);
	fGraphFinalTemporalPhaseDiff= MakeGraph("TField Final PhaseDiff", "Differential phase of resulting temporal E-field", mNumPoints-1, &mTimeAxis[0], &mSpectralIntensity[0]);
	
	fHistSpectralIntensity = MakeH1<TH1F>("AvSpecIntensity", "Spectral intensity averaged over all shots", mNumPoints, (input_points_frequency_center - .5 * mNumPoints * input_points_frequency_diff) * HZ2EV, (input_points_frequency_center + .5 * mNumPoints * input_points_frequency_diff) * HZ2EV );
	
	fHistTemporalIntensity = MakeH1<TH1F>("AvTempIntensity", "Temporal intensity averaged over all shots", mNumPoints, (input_points_time_center - .5 * mNumPoints * input_points_time_diff) / FEMTO, (input_points_time_center + .5 * mNumPoints * input_points_time_diff) / FEMTO);
	
	fGraphAutocorr = MakeGraph("GAutocorr","Autcorr for one shot", mNumPoints);
	mTauHistMin = (input_points_time_center + mTauMin * input_points_time_diff) / FEMTO;
	mTauHistMax = (input_points_time_center + mTauMax * input_points_time_diff) / FEMTO;
	mTauSteps = (mTauHistMax - mTauHistMin) / static_cast<Double_t> (mTauMax - mTauMin);
	fHistAutocorrCalc = MakeH1<TH1F>("AvAutocorrCalc", "Averaged autocorrelation signal calculated for each shot", hist_tau_bins, mTauHistMin, mTauHistMax);
	fHistAutocorr = MakeH1<TH1F>("AvAutocorr", "Averaged autocorrelation signal", hist_tau_bins, mTauHistMin, mTauHistMax);
	
	gROOT->ProcessLine(".x conpar_online.C()");
}

/**
 * \brief Destructor
 */
TRemiFelPulseProc::~TRemiFelPulseProc ()
{
}

/**
* \brief Check Event Class
*/
Bool_t TRemiFelPulseProc::CheckEventClass(TClass* ul)
{
	return ul->InheritsFrom(TRemiExtractEvent::Class());
}


/**
 * \brief Main processing function: Extract the raw data from the MBS event
 *
 * NOTE: This is not universal but the matched counterpart of the f_user.c program running on the MBS stream servers for reaction microscope data acquisition
 */
Bool_t TRemiFelPulseProc::BuildEvent(TGo4EventElement* dest)
{

	fInput = dynamic_cast<TGo4MbsEvent*> (GetInputEvent());
	
	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	
	Double_t phi;
	
	for (Int_t i=0; i<mNumPoints; i++)
	{
		mSpectralIntensity[i] = fParaInput->Amplitude * TMath::Exp( -.5 * TMath::Power( (mFrequencyAxis[i] - fParaInput->Center ) / (fParaInput->Sigma ), 2)  );
		fGraphInput->SetPoint(i, mFrequencyAxis[i], mSpectralIntensity[i]);
		phi = (fRandom.Rndm() - .5) * TMath::Pi() * 2;
		mSpectralEfield[i] = TComplex::Exp(TComplex::I() * phi) * TMath::Sqrt(mSpectralIntensity[i]);
		fGraphSpectralFieldReal->SetPoint(i, mFrequencyAxis[i], mSpectralEfield[i].Re());
		fGraphSpectralFieldImaginary->SetPoint(i, mFrequencyAxis[i], mSpectralEfield[i].Im());
		fGraphInputCheck->SetPoint(i, mFrequencyAxis[i], mSpectralEfield[i].Rho2());
		
		fFourier->SetPointComplex(i, mSpectralEfield[i]);
	}
	
	// Do Fourier Transform
	fFourier->Transform();
	
	// 
	Double_t re, im;
	for (Int_t i=0; i<mNumPoints; i++)
	{
		fFourier->GetPointComplex(i, re, im);
		mTemporalEfield[i] = TComplex(re, im);
		fGraphTemporalFieldReal->SetPoint(i, mTimeAxis[i], re);
		fGraphTemporalFieldImaginary->SetPoint(i, mTimeAxis[i], im);
		mTimeFilter[i] = fParaTimeFilter->Amplitude * TMath::Exp( -.5 * TMath::Power( (mTimeAxis[i] - fParaTimeFilter->Center) / (fParaTimeFilter->Sigma * TMath::Sqrt2()), 2) );
		mDelayedTimeFilter[i] = fParaTimeFilter->Amplitude * TMath::Exp( -.5 * TMath::Power( (mTimeAxis[i] - fParaTimeFilter->Center + fDelayParameter->Delay ) / (fParaTimeFilter->Sigma * TMath::Sqrt2()), 2) );
		fGraphTimeFilter->SetPoint(i, mTimeAxis[i], mTimeFilter[i]);
		mDelayedTemporalEfield[i] = mDelayedTimeFilter[i] * mTemporalEfield[i];
		mTemporalEfield[i] *= mTimeFilter[i]; // Apply time filter on fourier-transformed pulse
		fGraphFinalTemporalIntensity->SetPoint(i, mTimeAxis[i], mTemporalEfield[i].Rho2());
		fGraphFinalTemporalFieldReal->SetPoint(i, mTimeAxis[i], mTemporalEfield[i].Re());
		fGraphFinalTemporalFieldImaginary->SetPoint(i, mTimeAxis[i], mTemporalEfield[i].Im());
		fGraphFinalTemporalPhase->SetPoint(i, mTimeAxis[i], mTemporalEfield[i].Theta());
		if (i) 
		fGraphFinalTemporalPhaseDiff->SetPoint(i, mTimeAxis[i], fmod(mTemporalEfield[i].Theta() - mTemporalEfield[i-1].Theta() + TMath::TwoPi(), TMath::TwoPi()) );
		fHistTemporalIntensity->Fill(mTimeAxis[i] + (fRandom.Rndm()-.5) * input_points_time_diff / FEMTO, mTemporalEfield[i].Rho2());
		
		fFourierBack->SetPointComplex(i, mTemporalEfield[i]);
	}
	
	fFourierBack->Transform();
	
	Double_t AutoCorr = 0.;
	Int_t tau = static_cast<Int_t>( fRandom.Rndm() * (mTauMax-mTauMin)) + mTauMin;
	TComplex help;
	
	for (Int_t i=0; i<mNumPoints; i++)
	{
		fFourierBack->GetPointComplex(i, re, im);
		mSpectralEfield[i] = TComplex(re, im);
		fGraphFinalSpectralIntensity->SetPoint(i, mFrequencyAxis[i], mSpectralEfield[i].Rho2());
		fGraphFinalSpectralFieldReal->SetPoint(i, mFrequencyAxis[i], mSpectralEfield[i].Re());
		fGraphFinalSpectralFieldImaginary->SetPoint(i, mFrequencyAxis[i], mSpectralEfield[i].Im());
		fGraphFinalSpectralPhase->SetPoint(i, mFrequencyAxis[i], mSpectralEfield[i].Theta());
		fHistSpectralIntensity->Fill(mFrequencyAxis[i] + (fRandom.Rndm()-.5) * input_points_frequency_diff * HZ2EV, mSpectralEfield[i].Rho2());
		
	}
	
	for (Int_t i=mTauMax; i<mNumPoints+mTauMin; i++)
	{
/*		help = TComplex::Power(mTemporalEfield[i] + mTemporalEfield[i-tau], 2);
		AutoCorr += help.Rho2();*/
		for (Int_t k=1; k<mAcOrder; k++)
			AutoCorr += TMath::Binomial(mAcOrder, k) * TMath::Power(mTemporalEfield[i].Rho2(), mAcOrder-k) * TMath::Power(mDelayedTemporalEfield[i-tau].Rho2(), k);
	}
	
	fHistAutocorr->Fill( (input_points_time_center + (static_cast<Double_t>(tau) + fRandom.Rndm() - .5 ) * input_points_time_diff)/FEMTO , AutoCorr);
	
	Double_t Tau;
	// Single shot autocorrelation
	for (Int_t j=0; j<(mTauMax-mTauMin); j++)
	{
		Tau = mTauHistMin + mTauSteps * (static_cast<Double_t>(j)+.5);
		tau = j + mTauMin;
		AutoCorr = 0;
		for (Int_t i=mTauMax; i<mNumPoints+mTauMin; i++)
			for (Int_t k=1; k<mAcOrder; k++)
				AutoCorr += TMath::Binomial(mAcOrder, k) * TMath::Power(mTemporalEfield[i].Rho2(), mAcOrder-k) * TMath::Power(mDelayedTemporalEfield[i-tau].Rho2(), k);
		fGraphAutocorr->SetPoint(j, Tau, AutoCorr);
		fHistAutocorrCalc->Fill(Tau, AutoCorr);
	}
	
	return 1;
}

