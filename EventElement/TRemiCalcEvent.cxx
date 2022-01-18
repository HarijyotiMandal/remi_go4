//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		This class describes the interface between the Calc and the finish step
//----------------------------------------------------------------
#include "TRemiCalcEvent.h"



/** \brief Default constructor */
TRemiCalcEvent::TRemiCalcEvent() 
  :TRemiEventElement(),
  fParticles(),
  fCoincidences()
{ 
}

/** \brief Constructor with object name */
TRemiCalcEvent::TRemiCalcEvent(const char* name) 
  :TRemiEventElement(name),
  fParticles(),
  fCoincidences()
{ 
}
//***********************************************************
TRemiCalcEvent::~TRemiCalcEvent() 
{ 
}

/**
* \brief Clear event contents
*/
void TRemiCalcEvent::Clear(Option_t *t)
{ 
	TRemiEventElement::Clear();
	fParticles.clear();
	fCoincidences.clear();
	fiShortname_vector.clear();
	fiMass_vector.clear();
	fiEnergy_vector.clear();
	fiPx_vector.clear();
	fiPy_vector.clear();
	fiPz_vector.clear();
	fiX_vector.clear();
	fiY_vector.clear();
	fiTof_vector.clear();

	fiCoincidenceShortnameVector.clear();
	fiKerVector.clear();
	fiPxSumVector.clear();
	fiPySumVector.clear();
	fiPzSumVector.clear();
}

/** 
* \brief Check sizes of data arrays
* \param numPart Number of particles to store
*/
void TRemiCalcEvent::CheckSizes ( UInt_t numPart, UInt_t numCoinc)
{
	fParticles.resize(numPart);
	fCoincidences.resize(numCoinc);
}

/**
* \brief Add a particle to the event
* \param NewPart TRemiParticle object to add
*/
void TRemiCalcEvent::AddParticle(const TRemiParticle& NewPart)
{
	fParticles.push_back(NewPart);
}

/**
* \brief Add a coincidence to the event
* \param NewCoinc TRemiCoincidence object to add
*/
void TRemiCalcEvent::AddCoincidence(const TRemiCoincidence& NewCoinc)
{
	fCoincidences.push_back(NewCoinc);
}

/**
* \brief Add a particle to the event
* \param NewPart TRemiParticle object to add
*/
void TRemiCalcEvent::AddParticleVector(TRemiCalcProcMomentum* fOutputMomCalc)
{
	TRemiParticle* this_one;
	for (UInt_t i=0; i<fOutputMomCalc->GetCalculatedParticles().size(); i++)
	{
		this_one = fOutputMomCalc->GetCalculatedParticles()[i];

		fiShortname_vector.push_back(fOutputMomCalc->GetShortName());
		fiMass_vector.push_back(this_one->GetMass());
		fiEnergy_vector.push_back(this_one->Energy());
		fiPx_vector.push_back(this_one->Mom().X());
		fiPy_vector.push_back(this_one->Mom().Y());
		fiPz_vector.push_back(this_one->Mom().Z());
		fiX_vector.push_back(this_one->X());
		fiY_vector.push_back(this_one->Y());
		fiTof_vector.push_back(this_one->Tof());
	}
}

/**
* \brief Add a coincidence to the event
* \param NewCoinc TRemiCoincidence object to add
*/
void TRemiCalcEvent::AddCoincidenceVector(TRemiCalcProcCoincidences* fOutputCoincHandler)
{
	TRemiCoincidence* this_one;
	for (UInt_t i=0; i<fOutputCoincHandler->GetFoundCoincidences().size(); i++)
	{
		this_one = fOutputCoincHandler->GetFoundCoincidences()[i];

		fiCoincidenceShortnameVector.push_back(fOutputCoincHandler->GetShortName());
		fiKerVector.push_back(this_one->GetKer());
		fiPxSumVector.push_back(this_one->GetMomentumSum().X());
		fiPySumVector.push_back(this_one->GetMomentumSum().Y());
		fiPzSumVector.push_back(this_one->GetMomentumSum().Z());
	}
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

