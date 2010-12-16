#include "TRemiAcqirisSoftTdc.h"
#include "TRemiAcqirisEvent.h"
#include "TRemiAcqirisPuls.h"
#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisChannel.h"

#include "TMath.h"
#include "TString.h"

#include "Riostream.h"

/** \brief Default constructor. Not to be used */
TRemiAcqirisSoftTdc::TRemiAcqirisSoftTdc()
{

}


/** \brief Principal constructor */
TRemiAcqirisSoftTdc::TRemiAcqirisSoftTdc(ConfigFile *AcqConf)
{
	if (!AcqConf)
	{
		cout << "**** TRemiAcqirisSoftTdc: No pointer to Config File";
		return;
	}
		
	Long_t i,j;
	
	// Read Information from Config File
	mNumAcqChan = AcqConf->read("num_acq_chan", 10);
	vector<Int_t> Method = vector<Int_t> (mNumAcqChan);
	TString fieldname;
	for (i=0; i<mNumAcqChan; i++)
	{
		fieldname = "acq_chan_"; fieldname = fieldname + (i+1) + "_tdc_method";
		Method[i] = AcqConf->read<Int_t> (fieldname.Data(), kNone);
	}
	
	TString paraname, basefolder="Acq", hname, htitle;
	
	// create vector of parameters
	TString folder = basefolder + "/TDC";
	fParaSoftTdc = std::vector<TGo4Parameter*> (mNumAcqChan);
	for (i=0; i<mNumAcqChan; i++)
	{
		paraname.Form ("Par Chan %i Acq", (i+1));
		switch (Method[i])
		{
			case 1 :	// CoM
				paraname += "CoM";
				break;
				
			case 2 :	// CFD
				paraname += "CFD";
				fParaSoftTdc[i] = MakeParam<TRemiAcqirisCfdParameter>(paraname, folder);
				break;
				
			case 3 :	// Rising Edge
				paraname += "RisE";
				break;
				
			case 4 :	// SearchHighRes
				paraname += "HighR";
				break;
				
			case 0 : 
			default :
				break;
			
		}
	}
	
	// Create histograms to show contents of each channel
	Double_t hist_raw_min = AcqConf->read("acq_hist_raw_min", 0.);
	Double_t hist_raw_max = AcqConf->read("acq_hist_raw_max", 10000.);
	Int_t	 hist_raw_bins = AcqConf->read("acq_hist_raw_bins", 1000);
	fHistRawPeaks = std::vector<TH1I*> (mNumAcqChan);
	folder = basefolder + "/raw";
	for (i=0; i<mNumAcqChan; i++)
	{
		if (Method[i] != 0)
		{
			hname.Form("Acq_%2i", (i+1));
			htitle.Form("Peaks in Acqiris channel %i", (i+1));
			fHistRawPeaks[i] = MakeH1<TH1I>(hname, htitle, hist_raw_bins, hist_raw_min, hist_raw_max, folder);
		}
	}

	
	// Initialise Watchmode if requested
	mWatchMode = AcqConf->read("acq_use_tdc_watchmode", false);
	
	if (mWatchMode)
	{
		mNumPulseGraphColumns = AcqConf->read("acq_tdc_watchmode_num_columns", 3);
		TString picname, pictitle, gname;
		
		mNumPulseGraphs = AcqConf->read("acq_tdc_watchmode_num_pulses", 5);
		
		mGraphX = TArrayF(0);
		mGraphY = TArrayF(0);
		resizeGraphs(1);
		
		fPulseGraph = std::vector< std::vector<TGraph*> > (mNumAcqChan);
		fPicGraphs = std::vector<TGo4Picture*> (mNumAcqChan);
		for (i=0; i<mNumAcqChan; i++)
			if (Method[i] != 0)
			{
				picname.Form("PicTdcChan%i", (i+1));
				pictitle.Form("Watching Tdc performance for channel %i", (i+1));
				folder = basefolder + "/TDCwatch";
				fPicGraphs[i] = MakePicture(picname, pictitle, folder, ((mNumPulseGraphs-1)/mNumPulseGraphColumns)+1, mNumPulseGraphColumns);
				
				fPulseGraph[i] = std::vector<TGraph*> (mNumPulseGraphs);
				for (j=0; j<mNumPulseGraphs; j++)
				{
					fPulseGraph[i][j] = new TGraph (mGraphX.GetSize(), mGraphX.fArray, mGraphY.fArray); // Create a graph for each pulse and add it to the picture of this channel
					gname.Form("PulseGraph_%i_%i", i+1, j);
					fPulseGraph[i][j]->SetName(gname);
					TGo4Analysis::Instance()->AddObject(fPulseGraph[i][j]);
					AddGraphToPicture(fPulseGraph[i][j], fPicGraphs[i], j/mNumPulseGraphColumns, j%mNumPulseGraphColumns);
					fPicGraphs[i]->Pic(j/mNumPulseGraphColumns, j%mNumPulseGraphColumns)->SetLineAtt(1, 1, 1);
				}
			}
	}
	
	// Testing
	TGraph* graphtest = new TGraph (fHistRawPeaks[0]);
	TGo4Analysis::Instance()->AddObject(graphtest);
	TGo4Picture* pictest = MakePicture("test", "testing away");
	AddGraphToPicture(graphtest, pictest);
}


//______________________________fwhm________________________________________________________________________________________
template <typename T>
void TRemiAcqirisSoftTdc::fwhm(TRemiAcqirisPeak * p)
{
	Double_t baseline = p->getParentPuls()->getParentChannel()->getBaseline(); // vorher Long_t
	Double_t threshold = p->getParentPuls()->getParentChannel()->getNoise(); // vorher Long_t
// 	Long_t timestamp = p->getParentPuls()->getTimestamp();
	threshold = p->getParentPuls()->getParentChannel()->getNoise();
		//threshold = p->getParentPuls()->getParentChannel()->getCFDSettings()->getThreshold(timestamp);	//this is in mV			// habe die folgenden 3 Zeilen auskommentiert zum einen weils den CFD nicht mehr gibt und zum anderen weil horpos nirgendwo verwendet wird -- Moritz 9.1.09 --
		//threshold /= p->getParentPuls()->getParentChannel()->getVertGain();								//now it is in ADC Bytes
		//Double_t horpos = p->getParentPuls()->getParentChannel()->getParentEvent()->getHorpos()*1.e9;

	T * Data = (T *) p->getParentPuls()->getData();

	//--get peak fwhm--//
	Long_t fwhm_l = 0;
	Long_t fwhm_r = 0;
	Double_t HalfMax = 0.5*p->getMaximum();
	//--go from right towards extrapoint until 0.5*height--//
	for (Int_t i = p->getStartPos(); i <= p->getMaxPos();++i)
	{
		if (TMath::Abs(Data[i]-baseline) > (HalfMax))
		{
			fwhm_l = i;
			break;
		}
				
	}

	//--go from right towards extrpoint until 0.5*height--//
	for (Int_t i = p->getStopPos(); i >= p->getMaxPos();--i)
	{
		if (TMath::Abs(Data[i]-baseline) > (HalfMax))
		{
			fwhm_r = i;
			break;
		}
	}

	//--if the threshold was too high then the start of the puls is already higher than the half of the puls--//
	//--the same is true for the end of the puls--//
	if ((fwhm_r == p->getStopPos()) || (fwhm_l == p->getStartPos()))
	{p->setFWHM(-1.); return;}
	// falls garnix getan wurde und noch die Ausgangswerte drin stehen setze die Halbwertsbreite auf einen negativen Wert und gehe zur�ck
	if ( !fwhm_r || !fwhm_l)
	{p->setFWHM(-2.); return;}

	//--if we found a right side and a left side, then--//
	//--compute the fwhm with a linear interpolation--//
	//--between the points that are left and right from--//
	//--where the fwhm is, else return here--//
	

	Double_t lx1=fwhm_l-1;
	Double_t ly1=TMath::Abs(Data[fwhm_l-1]-baseline);
	Double_t ly2=TMath::Abs(Data[fwhm_l]-baseline);

	Double_t rx1=fwhm_r;
	Double_t ry1=TMath::Abs(Data[fwhm_r]-baseline);
	Double_t ry2=TMath::Abs(Data[fwhm_r+1]-baseline);

	Double_t fwhm_L = (HalfMax-ly1)/(ly2-ly1) + lx1;
	Double_t fwhm_R = (HalfMax-ry1)/(ry2-ry1) + rx1;

	Double_t FWHM = fwhm_R - fwhm_L;
	p->setFWHM(FWHM);
	
	
	//------------------------ ganzen Teil auskommentiert und wieder auf die urspr�ngliche Variante zur�ckgegangen, die nur anhand von zwei Punkten (statt 4) auf jeder Flanke die FWHM extrapoliert -- Moritz 9.1.09 --
	//Double_t lx[4];
	//Double_t ly[4];
	//lx[0] = fwhm_l-2;	ly[0] = TMath::Abs(Data[fwhm_l-2]-baseline);
	//lx[1] = fwhm_l-1;	ly[1] = TMath::Abs(Data[fwhm_l-1]-baseline);
	//lx[2] = fwhm_l-0;	ly[2] = TMath::Abs(Data[fwhm_l-0]-baseline);
	//lx[3] = fwhm_l+1;	ly[3] = TMath::Abs(Data[fwhm_l+1]-baseline);

	//Double_t rx[4];
	//Double_t ry[4];
	//rx[0] = fwhm_r-1;	ry[0] = TMath::Abs(Data[fwhm_r-1]-baseline);
	//rx[1] = fwhm_r-0;	ry[1] = TMath::Abs(Data[fwhm_r-0]-baseline);
	//rx[2] = fwhm_r+1;	ry[2] = TMath::Abs(Data[fwhm_r+1]-baseline);
	//rx[3] = fwhm_r+2;	ry[3] = TMath::Abs(Data[fwhm_r+2]-baseline);

	//Double_t mLeft,cLeft,mRight,cRight;
	//linearRegression(4,lx,ly,mLeft,cLeft);
	//linearRegression(4,rx,ry,mRight,cRight);

	////y = m*x+c => x = (y-c)/m;
	//Double_t fwhm_L = (HalfMax-cLeft)/mLeft;
	//Double_t fwhm_R = (HalfMax-cRight)/mRight;

	//Double_t fwhm = fwhm_R-fwhm_L;
	////--set all found parameters--//
	//p->setFWHM(fwhm);
	//p->setWidth(p->getStopPos()-p->getStartPos());
	//p->setPosHalfLeft(fwhm_L);
	//p->setPosHalfRight(fwhm_R);

}

//__________________________________________Center of Mass_______________________________________
template <typename T>
		void TRemiAcqirisSoftTdc::com(TRemiAcqirisPeak * p)
{
	T * Data = (T *) p->getParentPuls()->getData();
	Long_t baseline = p->getParentPuls()->getParentChannel()->getBaseline();
	Long_t threshold = p->getParentPuls()->getParentChannel()->getNoise();
	Long_t timestamp = p->getParentPuls()->getTimestamp();
	Double_t horpos = p->getParentPuls()->getParentChannel()->getParentEvent()->getHorpos()*1.e9;

	//--this function goes through the puls from start to stop and finds the center of mass--//
	Double_t integral = 0;
	Double_t wichtung = 0;
	Int_t start = p->getStartPos();
	Int_t stop = p->getStopPos();
	
	for (Int_t i = start; i<=stop;++i)
	{
		integral +=  (TMath::Abs( (Double_t)(Data[i]-baseline) )-threshold);			//calc integral
		wichtung += ((TMath::Abs( (Double_t)(Data[i]-baseline) )-threshold)*i);		//calc weight
	}
	p->setPosition(wichtung/integral + timestamp + horpos);
}



//______________________________________find start and stop of pulse___________________________________________
template <typename T>
		void TRemiAcqirisSoftTdc::startstop(TRemiAcqirisPeak * p)
{
	//--this function will find the start and the stop of the peak--//
	T * Data = (T *) p->getParentPuls()->getData();
	Long_t baseline = p->getParentPuls()->getParentChannel()->getBaseline();
	Long_t threshold = p->getParentPuls()->getParentChannel()->getNoise();
	Long_t timestamp = p->getParentPuls()->getTimestamp();
	Double_t horpos = p->getParentPuls()->getParentChannel()->getParentEvent()->getHorpos()*1.e9;

	Long_t pulslength = p->getParentPuls()->getLength();
	Double_t center = (p->getPosition() - timestamp - horpos); // vorher Long_t
	

	//go left from center until either i == 0, or the datapoint is inside the noise
	//or we go from the previous one (i+1) to the actual one (i) through the baseline
	Int_t i;
	for (i = center; i>=0; --i)				
		if ((TMath::Abs(Data[i]-baseline) < threshold) || (((Data[i]-baseline) * (Data[i+1]-baseline)) < 0) )
			break;
	Int_t start = i;

	//go right form center until either i < pulslength, or the datapoint is inside the noise
	//or we go from the previous one (i-1) to the actual one (i) through the baseline
	for (i = center; i< pulslength; ++i)				
		if ((TMath::Abs(Data[i]-baseline) < threshold) || (((Data[i]-baseline) * (Data[i-1]-baseline)) < 0) )
			break;
	Int_t stop = i;


	p->setStartPos(start);
	p->setStopPos(stop);

}


//___________________________________find Maximum of puls and calcs the height_____________________________________________
template <typename T>
		void TRemiAcqirisSoftTdc::maximum(TRemiAcqirisPeak * p)
{
	//--this function will find the maximum of the peak and its position--//
	T * Data = (T *) p->getParentPuls()->getData();
	Long_t baseline = p->getParentPuls()->getParentChannel()->getBaseline();
	Int_t start = p->getStartPos();
	Int_t stop = p->getStopPos();
// 	Double_t verticalGain = p->getParentPuls()->getParentChannel()->getVertGain();
	Long_t maximum=0;
	Int_t maxpos = 0;

	for (Int_t i = start; i<=stop;++i)
	{
		if (TMath::Abs(Data[i]-baseline) > maximum)
		{
			maximum = TMath::Abs(Data[i]-baseline);
			maxpos = i;
		}
	}
	p->setMaxPos(maxpos);
	p->setMaximum(maximum);
}


/** 
 * \brief Fits a linear model into a range of points
 * \param Slope Output value: Slope of the resulting linear functions
 * \param Offset Output value: y-axis offset of the resulting linear functions
 * \param nbrPoints No. of points in the fitting range
 * \param x List of x values
 * \param y List of y values
 * 
 * getting a line that follows the form: y(x) = Slope * x + Offset--//
 */
void TRemiAcqirisSoftTdc::linearRegression(Double_t &Slope, Double_t &Offset, Int_t nbrPoints, Double_t *x, Double_t *y)
{
	Double_t MeanX = TMath::Mean(nbrPoints, x);
	Double_t MeanY = TMath::Mean(nbrPoints, y);
	
	Double_t VarianceX = 0., CovarianceXY = 0., DeltaX=0;
	for (Int_t i=0;i<nbrPoints;++i)
	{
		DeltaX = x[i] - MeanX;
		VarianceX += DeltaX * DeltaX;
		CovarianceXY += DeltaX * (y[i] - MeanY);
	}
	
	Slope = CovarianceXY / VarianceX;
	Offset = MeanY - Slope * MeanX;
}

/**
 * \brief Plots the raw spectrum for each channel
 */
void TRemiAcqirisSoftTdc::fillRawSpectra(TRemiAcqirisEvent &Event)
{
	std::vector<TRemiAcqirisPeak*>::iterator thispeak;
	for (Int_t chan=0; chan<mNumAcqChan; chan++)
		if (fHistRawPeaks[chan])
		{
			thispeak = Event.getChannel(chan)->getPeaks()->begin();
			while (thispeak != Event.getChannel(chan)->getPeaks()->end())
			{
				fHistRawPeaks[chan]->Fill((*thispeak)->getPosition());
				++thispeak;
			}
		}
}


/** 
* \brief General function to call to find all peaks in a given event
* 
* Actually passes the call ti search_for_Peaks_template() with the correct template argument
*/
void TRemiAcqirisSoftTdc::search_for_Peaks(TRemiAcqirisEvent &Event)
{
	Short_t nbrOfBits = Event.getNbrBits();
	if(nbrOfBits==TRemiAcqirisSoftTdc::k8Bit)
		search_for_Peaks_template<Char_t>(Event);
	else if(nbrOfBits==TRemiAcqirisSoftTdc::k16Bit)
		search_for_Peaks_template<Short_t>(Event);
}


/** 
* \brief Internally used function to find all peaks in a given event
* \tparam T Data type
* Goes through all channels of the data and finds the peaks with the specified function
*/
template<class T> void TRemiAcqirisSoftTdc::search_for_Peaks_template(TRemiAcqirisEvent &Event)
{
	for (Int_t chan=0; chan<mNumAcqChan; chan++) // Go through all channels
	{
		if(Event.getUsedChannels() & (0x1<<chan)) // Check if channel is used by acqisition
		{
			switch(Event.getChannel(chan)->getTdcMethod())
			{
				case TRemiAcqirisSoftTdc::kCoM : 
					findPeaks_CoM<T>(Event, chan);
					break;
					
				case TRemiAcqirisSoftTdc::kCFD : 
					findPeaks_CFD<T>(Event, chan);
					break;	
			}
		}
	}
	// Fill spectra
	fillRawSpectra(Event);
	
	// create graphs to watch TDC performance
	if (mWatchMode)
		watchMode<T> (Event);
}

/**
 * \brief Find peak position by its center of mass
 * \param Event Data object to perform the analysis on
 * \tparam T Type of the raw data values
 * 
 * Peaks are identified by a rising edge
 * NOTE: Added noise in rising edge consideration 2010-12-03
 */
template<class T> void TRemiAcqirisSoftTdc::findPeaks_CoM(TRemiAcqirisEvent &Event, Int_t chan)
{
	Bool_t risingEdge=false;
	Bool_t firsttime=true;
	Long_t startpos=-1;

	//--go through all channels--//
	Double_t threshold = Event.getChannel(chan)->getNoise();			
	Double_t baseli = Event.getChannel(chan)->getBaseline(); // vorher Long_t

	//--go through all pulses--//
	for (Int_t puls=0; puls < Event.getChannel(chan)->getNbrPulses();puls++)
	{
		T * Data = (T*) Event.getChannel(chan)->getPuls(puls)->getData();
// 				Long_t timestamp = Event.getChannel(chan)->getPuls(puls)->getTimestamp();
		risingEdge=false;
		
		//--go through the puls--//
		for (Int_t i=3; i<Event.getChannel(chan)->getPuls(puls)->getLength();i++)
			if (   (TMath::Abs(Data[i] - baseli) <= threshold)							//checking for inside noise
			|| ( i == Event.getChannel(chan)->getPuls(puls)->getLength()-1)	//check if we are at the second to last index
			|| ( ( (Double_t)(Data[i]-baseli)*(Double_t)(Data[i-1]-baseli) ) < 0.))				//check wether we go through the zero
			{
				if (risingEdge)			//if we had a rising edge before we know that it was a real peak
				{
					TRemiAcqirisPeak * Peak = Event.getChannel(chan)->getPuls(puls)->addPeak();
					Peak->setStartPos(startpos);
					Peak->setStopPos(i-1);
					//--height stuff--//
					maximum<T>(Peak);
					//--fwhm stuff--//
					fwhm<T>(Peak);
					//--center of mass stuff--//
					com<T>(Peak);

					//--check the polarity--//
					if (Data[Peak->getMaxPos()]-baseli == Peak->getMaximum())		//positive
						Peak->setPolarity(kPositive);
					else if (Data[Peak->getMaxPos()]-baseli == -Peak->getMaximum())	//negative
						Peak->setPolarity(kNegative);
					else															//error: polarity found
						Peak->setPolarity(kBad);				
				}
				risingEdge = false;
				firsttime=true;
			}
			else		//if the above is not true then we are outside the noise
			{
				if(firsttime)	//if it is the firsttime we are outside the noise
				{
					firsttime = false;
					startpos= i;			//remember the position
				}
				//--if we haven't found a risingEdge before check if we have--//
				if (!risingEdge)
					if ((TMath::Abs(Data[i-3]-baseli) < TMath::Abs(Data[i-2]-baseli) + threshold) && 
						(TMath::Abs(Data[i-2]-baseli) < TMath::Abs(Data[i-1]-baseli) + threshold) && 
						(TMath::Abs(Data[i-1]-baseli) < TMath::Abs(Data[i  ]-baseli) + threshold)  )
					
							risingEdge=true;
			}
	}

}
//______________________________________________________________________________________________________________________
template<class T> void TRemiAcqirisSoftTdc::findPeaks_CFD(TRemiAcqirisEvent &Event, Int_t chan)
{
	Double_t baseline = Event.getChannel(chan)->getBaseline();
	//--get the right cfd settings--//
	TRemiAcqirisCfdParameter* CfdParameter = dynamic_cast<TRemiAcqirisCfdParameter*> (fParaSoftTdc[chan]);
	Int_t delay = CfdParameter->Delay;
	Double_t walk = CfdParameter->Walk;
	walk/=Event.getChannel(chan)->getVertGain();
	Double_t threshold = CfdParameter->Threshold;
	threshold/=Event.getChannel(chan)->getVertGain();
	Double_t fraction = CfdParameter->Fraction;

	//--go through the pulses--//
	for(Int_t puls=0; puls<Event.getChannel(chan)->getNbrPulses();puls++)
		for(Int_t i=(Int_t)delay+1; i<Event.getChannel(chan)->getPuls(puls)->getLength()-2;i++)
		{
			T * data = (T*) Event.getChannel(chan)->getPuls(puls)->getData();

			Double_t fx  = (Double_t)data[i] - baseline;		//the original Point at i
			Double_t fxd = (Double_t)data[i-delay] - baseline;	//the delayed Point	at i 
			Double_t fsx = -fx*fraction + fxd;		//the calculated CFPoint at i

			Double_t fx_1  = (Double_t)data[i+1] - baseline;		//original Point at i+1
			Double_t fxd_1 = (Double_t)data[i+1-delay] - baseline;	//delayed Point at i+1
			Double_t fsx_1 = -fx_1*fraction + fxd_1;		//calculated CFPoint at i+1

			//check whether the criteria for a Peak are fullfilled
			if (((fsx-walk) * (fsx_1-walk)) <= 0 )	//one point above one below the walk
			if (fabs(fx) > threshold)			//original point above the threshold
			{
				// tests for cases where (fsx-walk)*(fsx_1-walk) == 0
				if (fabs(fsx-fsx_1) < 1e-8)	//both points are on the walk	-> not a Signal
					continue;
				else if ((fsx-walk) == 0)	//only first is on walk			-> Signal
					;
				else if ((fsx_1-walk) == 0)	//only second is on walk		-> might be a Signal but at a later point in time
					continue;
	
				// check if polarity of the signal and the value of the original puls fit together
				Long_t polarity=0;
				if (fsx > fsx_1) {		//neg polarity
					if (data[i] > baseline)	//but pos Puls .. skip
						continue;
					polarity=kNegative;
				}
				if (fsx < fsx_1) {		//pos polarity
					if (data[i] < baseline)	//but neg Puls .. skip
						continue;
					polarity=kPositive;			
				}

				//--later we need two more points, create them here--//
				Double_t fx_m1 = data[i-1] - baseline;		//the original Point at i-1
				Double_t fxd_m1 = data[i-1-delay] - baseline;	    //the delayed Point	at i-1 
				Double_t fsx_m1 = -fx_m1*fraction + fxd_m1;			//the calculated CFPoint at i-1

				Double_t fx_2 = data[i+2] - baseline;			//original Point at i+2
				Double_t fxd_2 = data[i+2-delay] - baseline;		//delayed Point at i+2
				Double_t fsx_2 = -fx_2*fraction + fxd_2;				//calculated CFPoint at i+2

				//--find x with a linear interpolation between the two points--//
				Double_t m = fsx_1-fsx;					//(fsx-fsx_1)/(i-(i+1));
				Double_t xLin = i + (walk - fsx)/m;		//PSF fx = (x - i)*m + cfs[i]

				//--make a linear regression to find the slope of the leading edge--//
				//Double_t mslope,cslope;
				//const Double_t xslope[3] = {i-delay,i+1-delay,i+2-delay};
				//const Double_t yslope[3] = {fxd,fxd_1,fxd_2};
				//linearRegression(3,xslope,yslope,mslope,cslope);

				//--find x with a cubic polynomial interpolation between four points--//
				//--do this with the Newtons interpolation Polynomial--//
				Double_t x[4] = {i-1,i,i+1,i+2};				//x vector
				Double_t y[4] = {fsx_m1,fsx,fsx_1,fsx_2};		//y vector
				Double_t coeff[4] = {0,0,0,0};				//Newton coeff vector
				createNewtonPolynomial(x,y,coeff);

				//--numericaly solve the Newton Polynomial--//
				Double_t xPoly = findXForGivenY(x,coeff,walk,xLin);
				Double_t pos = xPoly + static_cast<Double_t>(Event.getChannel(chan)->getPuls(puls)->getTimestamp()) + Event.getHorpos();
				// Add Peak
				TRemiAcqirisPeak * Peak = Event.getChannel(chan)->getPuls(puls)->addPeak();
				Peak->setPosition(pos);
				Peak->setPolarity(polarity);
				startstop<T>(Peak);
				maximum<T>(Peak);
				fwhm<T>(Peak);

				// to prevent the same Signal to be found twice increase the index i by the value of delay
				i+=delay;
			}

		}
	
}

/**
 * \brief Find peaks using a "numerical" CFD approach that considers only the rising edge of a signal
 */
template <class T> void TRemiAcqirisSoftTdc::findPeaks_RisE(TRemiAcqirisEvent& Event, Int_t chan)
{
	TRemiAcqirisRisEParameter* RisEParameter = dynamic_cast<TRemiAcqirisRisEParameter*> (fParaSoftTdc[chan]);
	T* data;
	TRemiAcqirisChannel* Channel = Event.getChannel(chan);
	Short_t polarity = 0;
	Short_t noise = ( RisEParameter->Noise > 0 ) ? RisEParameter->Noise : Channel->getNoise();
	Short_t length = 0; // Length of the rising edge
	
	for(Int_t puls=0; puls<Channel->getNbrPulses(); puls++)
	{
		TRemiAcqirisPuls* Pulse = Channel->getPuls(puls);
		data = (T*) Pulse->getData();
		for(Int_t i=1; i<Pulse->getLength()-2; i++)
		{
			if (polarity==0) // no previous edge existant
			{
				polarity = TMath::Sign(data[i]-data[i-1]);
			}
			else if ( ((polarity < 0) && (data[i] < data[i-1] + noise)) || ((polarity > 0) && (data[i] + noise > data[i-1])) ) // continued edge
			{
				length++;
			}
		}
	}
}


//_______________________________________________________________________________________________________________________
void TRemiAcqirisSoftTdc::createNewtonPolynomial(Double_t * x, Double_t * y, Double_t * coeff)
{
	//**this function creates the coefficients for Newton interpolating Polynomials	**//
	//**Newton Polynomial are Created from n Points and have the form				**//
	//**p(x) = c0 + c1(x-x0) + c2(x-x0)(x-x1)+...+c_(n-1)(x-x0)(x-x1)...(x-x_(n-2))	**//
	//**given that you have n Points (x0,y0), (x1,y1), ..., (x_(n-1),y_(n-1))		**//

	Double_t f_x0_x1 = (y[1]-y[0]) / (x[1]-x[0]);
	Double_t f_x1_x2 = (y[2]-y[1]) / (x[2]-x[1]);
	Double_t f_x2_x3 = (y[3]-y[2]) / (x[3]-x[2]);

	Double_t f_x0_x1_x2 = (f_x1_x2 - f_x0_x1) / (x[2]-x[0]);
	Double_t f_x1_x2_x3 = (f_x2_x3 - f_x1_x2) / (x[3]-x[1]);

	Double_t f_x0_x1_x2_x3 = (f_x1_x2_x3 - f_x0_x1_x2) / (x[3]-x[0]);

	coeff[0] = y[0];
	coeff[1] = f_x0_x1;
	coeff[2] = f_x0_x1_x2;
	coeff[3] = f_x0_x1_x2_x3;
}
//_________________________________evaluate Newton Polynomial____________________________
Double_t TRemiAcqirisSoftTdc::evalNewtonPolynomial(Double_t * x,Double_t * coeff, Double_t X)
{
	//**this function evaluates the Newton Polynomial that was created from n Points**//
	//** (x0,y0),..., (x(n-1),y(n-1)) with coefficients (c0,...,c(n-1))				**//
	//**using Horner's Rule															**//

	Double_t returnValue = coeff[3];
	returnValue = returnValue * (X - x[2]) + coeff[2];
	returnValue = returnValue * (X - x[1]) + coeff[1];
	returnValue = returnValue * (X - x[0]) + coeff[0];

	return returnValue;
}
//_________________________________Achims Numerical Approximation______________________
Double_t TRemiAcqirisSoftTdc::findXForGivenY(Double_t * x, Double_t * coeff, Double_t Y, Double_t Start)
{
	//initialisiere die Grenzen//
	TRemiAcqirisPunkt Low(x[1], evalNewtonPolynomial(x,coeff,x[1]));
	TRemiAcqirisPunkt Up (x[2], evalNewtonPolynomial(x,coeff,x[2]));

	//initialisiere den iterierenden Punkt mit dem Startwert//
	TRemiAcqirisPunkt p (Start, evalNewtonPolynomial(x,coeff,Start));
	
	//ist der Startpunkt schon der richtige Punkt//
	//liefere den dazugeh�rigen x-Wert zur�ck//
	if (p.y() == Y)
		return p.x();

	//finde heraus ob es ein positiver oder ein negativer Durchgang ist//
	Bool_t Neg = (Low.y() > Up.y())?true:false;

	//der Startpunkt soll die richtige neue Grenze bilden//
	if (Neg)	//wenn es ein negativer Druchgang ist
	{
		if (p.y() > Y)		//ist der y-Wert gr�sser als der gewollte
			Low = p;		//bildet der Punkt die neue untere Grenze
		else if (p.y() < Y)	//ist der y-Wert ist kleiner als der gewollte
			Up = p;			//bildet der Punkt die neue obere Grenze
		else				//ist der Punkt genau getroffen
			return p.x();	//liefer den dazugeh�rigen x-Wert zur�ck
	}
	else		//wenn es ein positiver Druchgang ist
	{
		if (p.y() > Y)		//und der y-Wert gr�sser als der gewollte
			Up = p;			//bildet der Punkt die neue obere Grenze
		else if (p.y() < Y)	//und y-Wert ist kleiner als der gewollte
			Low = p;		//bildet der Punkt die neue untere Grenze
		else				//ist der Punkt genau getroffen
			return p.x();	//liefer den dazugeh�rigen x-Wert zur�ck
	}


	while((Up.x()-Low.x()) > 0.005) //iteriere solange bis der Abstand zwischen den x-Werten
								//kleiner als 0.005
	{
		//bilde das arithmetische Mittel zwischen beiden Grenzen//
		//das ist der neue x-Wert unseres Punktes//
		p.x() = 0.5 * (Up.x()+Low.x());
		//finde den dazugeh�rigen y-Wert//
		p.y() = evalNewtonPolynomial(x,coeff,p.x());
	
		if (Neg)	//wenn es ein negativer Druchgang ist
		{
			if (p.y() > Y)		//und der y-Wert gr�sser als der gewollte
				Low = p;		//bildet der Punkt die neue untere Grenze
			else if (p.y() < Y)	//und der y-Wert ist kleiner als der gewollte
				Up = p;			//bildet der Punkt die neue obere Grenze
			else				//ist der Punkt genau getroffen
				return p.x();		//liefer den dazugeh�rigen x-Wert zur�ck
		}
		else		//wenn es ein positiver Druchgang ist
		{
			if (p.y() > Y)		//und der y-Wert gr�sser als der gewollte
				Up = p;			//bildet der Punkt die neue obere Grenze
			else if (p.y() < Y)	//und y-Wert ist kleiner als der gewollte
				Low = p;		//bildet der Punkt die neue untere Grenze
			else				//ist der Punkt genau getroffen
				return p.x();		//liefer den dazugeh�rigen x-Wert zur�ck
		}
		//std::cout<<"("<<Low.x<<","<<Low.y<<")   ("<<p.x<<","<<p.y<<")   ("<<Up.x<<","<<Up.y<<") "<<Y<<std::endl;
	}
	return ((Up.x() + Low.x())*0.5);
}


/**
 * \brief Creates graphs to watch TDC performance
 */
template<class T> void TRemiAcqirisSoftTdc::watchMode(TRemiAcqirisEvent& Event)
{
	TRemiAcqirisChannel* Channel;
	TRemiAcqirisPuls* Pulse;
	TRemiAcqirisPeak* ThisPeak;
	Int_t psize, ymin, ymax, row, column;
	Double_t pos, begin, end;
	for (Int_t chan=0; chan<mNumAcqChan; chan++)
		if (Event.getUsedChannels() & (0x1<<chan))
		{
			Channel = Event.getChannel(chan);
			if (Channel->getTdcMethod() != kNone)
				for (Int_t puls=0; puls<mNumPulseGraphs; puls++)
					if (puls < Channel->getNbrPulses())
					{
						Pulse = Channel->getPuls(puls);
						T * Data = (T*) Pulse->getData();
						
						// Create graph of pulse
						psize = Pulse->getLength();
						resizeGraphs(psize);
						for (Int_t i=0; i<psize; i++)
						{
							mGraphX.fArray[i] = Event.getSampleInterval() * 1e9 * (Event.getHorpos() + static_cast<Float_t>( Pulse->getTimestamp() + i));
							mGraphY.fArray[i] = Data[i];
						}
						TGo4Analysis::Instance()->RemoveObject(fPulseGraph[chan][puls]->GetName());
						fPulseGraph[chan][puls] = new TGraph(psize, mGraphX.fArray, mGraphY.fArray);
						fPulseGraph[chan][puls]->SetName(Form("PulseGraph_%i_%i", chan+1, puls));
						fPulseGraph[chan][puls]->SetMarkerStyle(1);
						TGo4Analysis::Instance()->AddObject(fPulseGraph[chan][puls]);
						
						// Create peak markers
						ymin = Channel->getBaseline();
						row = puls / mNumPulseGraphColumns;
						column = puls % mNumPulseGraphColumns;
						ClearPicture(fPicGraphs[chan], row, column);
						begin = mGraphX[0];
						end = mGraphX[psize-1];
						
						for (Int_t peak=0; peak<Pulse->getNbrPeaks(); peak++)
						{
							ThisPeak = Pulse->getPeak(peak);
							ymax = ThisPeak->getMaximum();
							pos = ThisPeak->getPosition();
							AddLineToPicture(pos, ymin, pos, ymax, fPicGraphs[chan], row , column, 2);
						}
					}
			
		}
}

/** 
 * \brief Resizes the array of X values for the pulse graphs
 */
void TRemiAcqirisSoftTdc::resizeGraphs(Int_t size)
{
	if (size > mGraphX.GetSize())
	{
		Int_t newsize = size+1000;
		mGraphX.Set(newsize);
		mGraphY.Set(newsize);
	}
}








