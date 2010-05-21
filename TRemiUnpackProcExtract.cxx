/*
GENERiC analysis code for Reaction Microscopes

Implementation file for class TRemiUnpackProcExtract
*/
#include "TRemiUnpackProcExtract.h"


/**
 * \brief Default constructor. Not usable!
 */
TRemiUnpackProcExtract::TRemiUnpackProcExtract ()
{
}

/**
 * \brief Constructor to be used
 */
TRemiUnpackProcExtract::TRemiUnpackProcExtract(ConfigFile* UnpackConf)
{
	//------------------------------------------//
	// Read information from configuration file //
	//------------------------------------------//

	mNumAdcChan = UnpackConf->read ("num_adc_chan", 16);
	mNumTdcChan = UnpackConf->read ("num_tdc_chan", 16);
	mNumTdcHits = UnpackConf->read ("num_tdc_hits", 10);

	Double_t hist_raw_tdc_min = UnpackConf->read ("unp_hist_raw_tdc_min", 1);
	Double_t hist_raw_tdc_max = UnpackConf->read ("unp_hist_raw_tdc_max", 5000);
	Int_t hist_raw_tdc_bins = UnpackConf->read ("unp_hist_raw_tdc_bins", 1000);

	Double_t hist_raw_adc_min = UnpackConf->read ("unp_hist_raw_adc_min", 1);
	Double_t hist_raw_adc_max = UnpackConf->read ("unp_hist_raw_adc_max", 1<<21);
	Int_t hist_raw_adc_bins = UnpackConf->read ("unp_hist_raw_adc_bins", 1<<12);

	TString condname_tstart = UnpackConf->read<std::string> ("unp_condname_tdc", "c_tpulser");

	mTdcChanPulser = UnpackConf->read("unp_pulser_tdc", 0);

	//-------------------//
	// Create histograms //
	//-------------------//

	TString hname, htitle, folder, basefolder = "raw";

	fADCraw = std::vector<TH1I*> (mNumAdcChan);
	folder = basefolder + "/ADC";
	for (Long_t i=0; i<mNumAdcChan; i++)
	{
		hname = "Adc_"; hname += i;
		htitle = "ADC channel "; htitle += i;
		fADCraw[i] = MakeH1<TH1I> (hname, htitle, hist_raw_adc_bins, hist_raw_adc_min, hist_raw_adc_max, folder);
	}

	fTDCraw = std::vector< std::vector<TH1I*> > (mNumTdcChan);
	for (Long_t i=0; i<mNumTdcChan; i++)
		fTDCraw[i] = std::vector<TH1I*> (mNumTdcHits);
	for (Long_t j=0; j<mNumTdcHits; j++)
	{
		folder = basefolder + "/TDC/Hit_" + (j+1);
		for (Long_t i=0; i<mNumTdcChan; i++)
		{
			hname = "Tdc_"; hname = hname + i + "_" + (j+1);
			htitle = "Tdc channel "; htitle = htitle + i + " hit " + (j+1);
			fTDCraw[i][j] = MakeH1<TH1I> (hname, htitle, hist_raw_tdc_bins, hist_raw_tdc_min, hist_raw_tdc_max, folder);
		}
	}

	folder = basefolder + "/TDC";
	fCounter = MakeH1<TH1I>("PulseCount", "Hit of the Pulser", 10, 0, 10, folder);

	//-------------------//
	// Create conditions //
	//-------------------//

	fcon_tpulser = MakeWinCon(condname_tstart, "Time window for the pulser", 0, 2200000, "Tdc_0_1", "Unpack/TDC"); // takes the tstart condition formerly created in TRemiUnpackProc or creates a new condition if it is not existing
}

/**
 * \brief Destructor
 */
TRemiUnpackProcExtract::~TRemiUnpackProcExtract ()
{
}

/**
 * \brief Extract the raw data from the MBS event
 *
 * Consists of a almost unchanged piece of code from the original e2e source code. Up to now it is uncertain if this is VME-specific or working with any MBS event file
 */
void TRemiUnpackProcExtract::Extract(TGo4MbsEvent* Input, TRemiExtracted* Output)
{
	Int_t value=0, channel=0;
	Int_t lwords,i,j,k, test, temp;
	Int_t *pdata;
	Int_t hit[mNumTdcChan];
	Int_t data;

	// ****** VME-Module declarations ******
	Int_t adc_c=0,tdc_c=0;
	Int_t *TDCEvent, *ADCEvent;
// 	Int_t TDCEvent[mNumTdcHits*mNumTdcChan],ADCEvent[mNumAdcChan+4];
	TDCEvent = (Int_t*) malloc (mNumTdcHits*mNumTdcChan*sizeof(Int_t));
	ADCEvent = (Int_t*) malloc ((mNumAdcChan+4)*sizeof(Int_t));

	for (Int_t i=0; i<mNumAdcChan; i++)
		Output->ADC[i] = -1;

	if(Input == 0)
	{
		cout << "AnlProc: no input event !"<< endl;
		return;
	}
	if(Input->GetTrigger() > mNumTdcHits+1)
	{
		cout << "**** TRemiUnpackProc: Skip trigger event"<<endl;
		return;
	}

	Input->ResetIterator();

	while((fSubevt = Input->NextSubEvent()) != 0) // loop over subevents
	{
		// get pointer to data field
		pdata = fSubevt->GetDataField();

		// get number of 32bit words in the data field
		lwords = fSubevt->GetIntLen();

		if(fSubevt->GetSubcrate() == 0)
		{
			adc_c=0;
			tdc_c=0;
			i = 0;

			for(i=0; i<lwords; i++) // loop over words
			{
				data = fSubevt->Data(i); // Get data for current position in the data field
				switch(data >> 27) // sorting via GEO-adress (TDC: 1, ADC: 2)
				{
					case 0: TDCEvent[tdc_c] = data;
					tdc_c++;
					break;

					case 1:	ADCEvent[adc_c] = data;
					adc_c++;
					break;

					default: cout << "no valid data " << endl;
					break;
				} // switch(data >> 27)
			}
		} // if(fSubevt->GetSubcrate() == 0)
	} // while((fSubevt = Input->NextSubEvent()) != 0)

	for(i = 0; i<adc_c; i++)
	{
		value	=  ADCEvent[i]&0xfff;   		// first 12 bit are data
		channel = (ADCEvent[i]>>17)&0xf; 		// these 5 bits are channel number

		if( ADCEvent[i]&0x00001000 ) 	value = 0xffffffff; // ADC overflow p. 41
		if( value < 200 )		value = 0xffffffff;

		// ADC values are written into the Output object
		Output->ADC[channel]=value;
	}

	// Fill ADC histograms
	for (i=0; i<mNumAdcChan;i++)
	{
		fADCraw[i]->Fill(Output->ADC[i]);
	}

	/***** Sorting of TDC Multihit-Data**********/
	for(i=0; i<mNumTdcChan; i++)
	{
		for(j=0; j<mNumTdcHits; j++)
			Output->TDC[i][j] = -1;
		hit[i]=0;
	}

	for(i = 0; i<tdc_c; i++)
	{
		value	=  TDCEvent[i]&0x1fffff;   		// first 21 bit are data
		channel = (TDCEvent[i]>>21)&0x1f; 		// next 5 bit are channelnumber

		if((channel < mNumTdcChan) && (value < (1<<21)) && (value >= 0) && (hit[channel]<mNumTdcHits) )
		{
			Output->TDC[channel][hit[channel]]=value;
			hit[channel]++;
		}
		if (hit[channel]>mNumTdcHits) hit[channel]=mNumTdcHits;
	} // for(i = 0; i<tdc_c; i++)

	// bubblesort to arrange TDC hits in increasing order
	for(i=0; i<mNumTdcChan; i++)
	{
		k=0;
		while(k<(hit[i]-1))
		{
			test=Output->TDC[i][k];
			for(j=k+1; j<hit[i]; j++)
				if(test>Output->TDC[i][j])
				{
					temp=test;
					test=Output->TDC[i][j];
					Output->TDC[i][j]=temp;
				}
			Output->TDC[i][k]=test;
			k++;
		}
	}

	// Fill TDC histograms
	for (j=0; j<mNumTdcHits; j++)
		for (i=0; i<mNumTdcChan; i++)
			fTDCraw[i][j]->Fill(Output->TDC[i][j]);
	/***** END Sorting of TDC Multihit-Data END ******/

	// Find the proper time of the pulser
	i=0;
	while(i<mNumTdcHits && fcon_tpulser->Test(Output->TDC[mTdcChanPulser][i]))
		i++;
	if (i<1) 
		i=1;
	Output->PulserTime = Output->TDC[mTdcChanPulser][i-1];
	fCounter->Fill(i); // Fill puls counter histogram
	
	free (TDCEvent);
	free (ADCEvent);
}


/**
 * \brief Write simulated ADC data to ADC object
 *
 * Overloads Extract function to accept integer pointer from charge array
 */
void TRemiUnpackProcExtract::Extract(Int_t* Input, TRemiExtracted* Output, Bool_t ideal)
{
	if(ideal){
		Output->ADC[0] = Input[0];
		Output->ADC[1] = Input[1];
		Output->ADC[2] = Input[2];
	}else{
		Output->ADC[0] = Input[0];
		Output->ADC[1] = Input[1];
		Output->ADC[2] = Input[2] + Input[3];
	}
	
	// Fill ADC histograms
	for (Int_t i=0; i<mNumAdcChan;i++)
	{
		fADCraw[i]->Fill(Output->ADC[i]);
	}
}

ClassImp(TRemiUnpackProcExtract);
