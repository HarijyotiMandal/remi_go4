#include "TRemiBSFileEventSource.h"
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


TRemiBSFileEventSource::TRemiBSFileEventSource(TGo4UserSourceParameter* ParUserSource)
: TRemiBSEventSource(ParUserSource)
{
	std::cout << "**** TRemiBSFileEventSource constructor: " << ParUserSource->GetName() << std::endl;

	//TODO: add error handling
	auto file = H5Fopen(ParUserSource->GetName(), H5F_ACC_RDONLY, H5P_DEFAULT);
	auto dset = H5Dopen2(file, "SATES21-GES1:PR1_SPIKES/data", H5P_DEFAULT);
	auto space = H5Dget_space(dset);

	hsize_t dims[2];
	H5Sget_simple_extent_dims(space, dims, NULL);
	std::cout << "**** TRemiBSFileEventSource: read data of shape: " << dims[0] << "x" << dims[1] << std::endl;
	h5data = std::make_unique<float[]>(dims[0] * dims[1]);
	H5Dread(dset, H5T_NATIVE_FLOAT, H5S_ALL, H5S_ALL, H5P_DEFAULT, h5data.get());

	H5Sclose(space);
	H5Dclose(dset);
	H5Fclose(file);

	i_pulse = 0;
	n_pulses  = dims[0];
	data_size = dims[1];
}


Bool_t TRemiBSFileEventSource::BuildEvent(TGo4EventElement* dest)
{
	std::cout << "**** TRemiBSFileEventSource::BuildEvent" << std::endl;

	mValidOutputEvent = kTRUE;

	fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
	if (fOutput==0) {
		std::cout << "XXX: output is 0" << std::endl;
		return kFALSE;
	}

	fOutput->CheckSizes(mNumAdcChan, mNumTdcChan);
	fOutput->Clear();


	unsigned int n_recvd;
	unsigned int n_found;
	unsigned int arr_size;

	unsigned int offset = 0;
	unsigned int header_length = 3;
	unsigned int entry_length = 2;


	if (i_pulse >= n_pulses) {
		ThrowEOF(1, 1, Form("read all data (#pulses: %i)", n_pulses));
	}

	unsigned int index = i_pulse * data_size;
	float* data = &h5data[index];
	i_pulse++;


	for (UInt_t i=0; i<mNumTdcChan; i++) {

		n_recvd  = (int) data[offset + 0];
		n_found  = (int) data[offset + 1];
		arr_size = (int) data[offset + 2];

		std::cout << i << " " << offset << " " << arr_size << " " << n_recvd << std::endl;

		if (n_found * entry_length > arr_size - header_length) {
			std::cout << "warning: number of found hits (" << n_found << ") exceeded array size on the IOC(" << arr_size - header_length << ")" << std::endl;
		}

		if (n_recvd > mNumTdcHits) {
			std::cout << "warning: number of received hits (" << n_recvd << ") exceedes array size for the output event(" << mNumTdcHits << ")" << std::endl;
		}

		fHistTdcChanHitCount->Fill(i, n_found); // or n_recvd ?

		n_recvd = std::min(n_recvd, mNumTdcHits);

		for (UInt_t j=0; j<n_recvd; j++) {
			int index = offset + header_length + j * entry_length;
			double x = data[index + 0];
			double y = data[index + 1];
			fOutput->AddTdcHit(i, x);

			fHistTdcAll[i]->Fill(x);
			fHistTdcAllVsHeight[i]->Fill(x, y);
			fHistTdcHits[i][j]->Fill(x);
		}

		offset += 100; //arr_size; //TODO: this is a workaround: empty channels from the generated test data have array_size = 0;
	}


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


ClassImp(TRemiBSFileEventSource);

