#include "SortedEvent.h"

#include <vector>

#include "TRemiAcqirisSortedVals.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisDetector.h"


//________________________________________________________________________________________________________________________________________________________________
void SortedEvent::write(TRemiAcqirisArchive &ar)
{	
	// Header
		long nbrMinibunches = get_NbrMinibunches();
		
		ar  << (long)idDet			// to decide how many and which detectors are written to file
			<< (double)delay		// Delay
			<< (long)nbrMinibunches; // Nbr of Minibunches needed as size for the Intensity vectors

		double *tmp = new double[nbrMinibunches];
		for(int i=0;i<nbrMinibunches;i++)
			tmp[i]=Int_analog[i];
		ar.writeArray(tmp,nbrMinibunches*sizeof(double));

		for(int i=0;i<nbrMinibunches;i++)
			tmp[i]=Int_digital[i];
		ar.writeArray(tmp,nbrMinibunches*sizeof(double));

		delete []tmp;

	// Ions
	if(idDet == kIon || idDet == kIonElec) {
		long nbrIons = get_NIonHits();
		ar << (long)nbrIons;
		for(int i=0;i<nbrIons;i++)
			get_IonHit(i)->write(ar);
	}
	// Electrons
	if(idDet == kElec || idDet == kIonElec) {
		long nbrElecs = get_NElecHits();
		ar << (long)nbrElecs;
		for(int i=0;i<nbrElecs;i++)
			get_ElecHit(i)->write(ar);
	}

}
//________________________________________________________________________________________________________________________________________________________________
void SortedEvent::read(TRemiAcqirisArchive &ar)
{
	// Header
		long nbrMinibunches;	
		
		ar	>> (long)idDet
			>> (double)delay
			>> (long)nbrMinibunches;

	double *tmp = new double[nbrMinibunches];
	ar.readArray(tmp,nbrMinibunches*sizeof(double));
	Int_analog.resize(nbrMinibunches);
	for(int i=0;i<nbrMinibunches;i++)
		Int_analog[i]=tmp[i];

	ar.readArray(tmp,nbrMinibunches*sizeof(double));
	Int_digital.resize(nbrMinibunches);
	for(int i=0;i<nbrMinibunches;i++)
		Int_digital[i]=tmp[i];

	delete tmp;

	// Ions
	if(idDet == kIon || idDet == kIonElec) {
		long nbrIons;
		ar >> (long)nbrIons;
		ionHits.resize(nbrIons);
		for(int i=0;i<nbrIons;i++)
			ionHits[i].read(ar);
	}
	// Electrons
	if(idDet == kElec || idDet == kIonElec) {
		long nbrElecs;
		ar >> (long)nbrElecs;
		elecHits.resize(nbrElecs);
		for(int i=0;i<nbrElecs;i++)
			elecHits[i].read(ar);
	}
}
//________________________________________________________________________________________________________________________________________________________________
void SortedEvent::set_DetHits(TRemiAcqirisDetector *det)
{
	if(det->getDetectorType() == kIon)
		set_IonHits(det->SortedValsVector());
	else if(det->getDetectorType() == kElec)
		set_ElecHits(det->SortedValsVector());
	else {
		std::cout<<"Something went wrong setting the detector hits!"<<std::endl;
		exit(1);
	}
	
	set_Int_analog(det->Int_analog_vec());
	set_Int_digital(det->Int_digital_vec());
	set_Delay(det->Delay());

	set_IdDet(det);
}
//________________________________________________________________________________________________________________________________________________________________
void SortedEvent::set_IdDet(TRemiAcqirisDetector *det)
{
	
	if(idDet == kIon) // falls die bisherige Einstellung kIon ist
	{
		if(det->getDetectorType() == kElec) // und der jetzige Detektor ein Elektronendetektor ist
			idDet = kIonElec;					// dann haben wir beide Detektoren
	}
	else if(idDet == kElec)
	{
		if(det->getDetectorType() == kIon)
			idDet = kIonElec;
	}
	else
		idDet = det->getDetectorType();
}