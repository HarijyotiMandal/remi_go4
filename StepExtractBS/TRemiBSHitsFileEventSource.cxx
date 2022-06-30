#include "TRemiBSHitsFileEventSource.h"
#include "TRemiBSEventSource.h"

#include "TRemiExtractBSProc.h"
#include "../EventElement/TRemiExtractEvent.h"

#include "TGo4UserSourceParameter.h"

#include "TH1.h"
#include "TH2.h"
#include "Riostream.h"
#include "Rtypes.h"

#include <algorithm>

#include "hdf5.h"


TRemiBSHitsFileEventSource::TRemiBSHitsFileEventSource(TGo4UserSourceParameter* ParUserSource)
: TRemiBSEventSource(ParUserSource)
{
	std::cout << "**** TRemiBSHitsFileEventSource constructor: " << ParUserSource->GetName() << std::endl;

	//TODO: add error handling
	auto file = H5Fopen(ParUserSource->GetName(), H5F_ACC_RDONLY, H5P_DEFAULT);
	auto dset = H5Dopen2(file, mChNameHits + "/data", H5P_DEFAULT);
	auto space = H5Dget_space(dset);

	hsize_t dims[2];
	H5Sget_simple_extent_dims(space, dims, NULL);
	std::cout << "**** TRemiBSHitsFileEventSource: read data of shape: " << dims[0] << "x" << dims[1] << std::endl;
	h5data = std::make_unique<double[]>(dims[0] * dims[1]);
	H5Dread(dset, H5T_NATIVE_DOUBLE, H5S_ALL, H5S_ALL, H5P_DEFAULT, h5data.get());

	H5Sclose(space);
	H5Dclose(dset);
	H5Fclose(file);

	i_pulse = 0;
	n_pulses  = dims[0];
	data_size = dims[1];
}


Bool_t TRemiBSHitsFileEventSource::BuildEvent(TGo4EventElement* dest)
{
	if (mDebug) {
		std::cout << "**** TRemiBSHitsFileEventSource::BuildEvent" << std::endl;
	}

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "**** TRemiBSHitsFileEventSource: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	if (i_pulse >= n_pulses) {
		ThrowEOF(1, 1, Form("read all data (#pulses: %i)", n_pulses));
	}

	unsigned int index = i_pulse * data_size;
	double* data = &h5data[index];
	i_pulse++;


	ExtractHits(data);


	for (UInt_t i=0; i<mNumAdcChan; i++) {
		fOutput->fiADC[i] = 0;
	}


	fOutput->fiDelay          = 0;
	fOutput->fiIntensity      = 0;
	fOutput->fiMinibunchIndex = 0;
	fOutput->fiPulseID        = 0;
	fOutput->fiPulseIDdirect  = 0;
	fOutput->fiPhotonEnergy   = 0;


	// following both must be kTRUE to save output event
	fOutput->SetValid(kTRUE);
	return kTRUE;
}


ClassImp(TRemiBSHitsFileEventSource);

