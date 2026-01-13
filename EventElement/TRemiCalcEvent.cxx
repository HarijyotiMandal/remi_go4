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
	fiCharge_vector.clear();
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
    
	fiShortname_in_Coincidence_vector.clear();
	fiMass_in_Coincidence_vector.clear();
	fiCharge_in_Coincidence_vector.clear();
	fiEnergy_in_Coincidence_vector.clear();
	fiPx_in_Coincidence_vector.clear();
	fiPy_in_Coincidence_vector.clear();
	fiPz_in_Coincidence_vector.clear();
	fiX_in_Coincidence_vector.clear();
	fiY_in_Coincidence_vector.clear();
	fiTof_in_Coincidence_vector.clear();
	fiAngle_in_Coincidence_vector.clear();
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
	TRemiParticle* this_particle;
	for (UInt_t i=0; i<fOutputMomCalc->GetCalculatedParticles().size(); i++)
	{
		this_particle = fOutputMomCalc->GetCalculatedParticles()[i];

		fiShortname_vector.push_back(fOutputMomCalc->GetShortName());
		fiMass_vector.push_back(this_particle->GetMass());
		fiCharge_vector.push_back(this_particle->GetCharge());
		fiEnergy_vector.push_back(this_particle->Energy());
		fiPx_vector.push_back(this_particle->Mom().X());
		fiPy_vector.push_back(this_particle->Mom().Y());
		fiPz_vector.push_back(this_particle->Mom().Z());
		fiX_vector.push_back(this_particle->X());
		fiY_vector.push_back(this_particle->Y());
		fiTof_vector.push_back(this_particle->Tof());
	}
}

/**
* \brief Add a coincidence to the event
* \param NewCoinc TRemiCoincidence object to add
*/
void TRemiCalcEvent::AddCoincidenceVector(TRemiCalcProcCoincidences* fOutputCoincHandler)
{
	TRemiCoincidence* this_coincidence;
	TRemiParticle* this_particle;
	TRemiParticle* next_particle;
	for (UInt_t i=0; i<fOutputCoincHandler->GetFoundCoincidences().size(); i++)
	{
		this_coincidence = fOutputCoincHandler->GetFoundCoincidences()[i];

		fiCoincidenceShortnameVector.push_back(fOutputCoincHandler->GetShortName());
		fiKerVector.push_back(this_coincidence->GetKer());
		fiPxSumVector.push_back(this_coincidence->GetMomentumSum().X());
		fiPySumVector.push_back(this_coincidence->GetMomentumSum().Y());
		fiPzSumVector.push_back(this_coincidence->GetMomentumSum().Z());

		UInt_t coincidence_size = this_coincidence->GetSize();
		std::vector< TString > particle_shortnames (coincidence_size);
		std::vector< Float_t > particle_masses (coincidence_size);
		std::vector< Float_t > particle_charges (coincidence_size);
		std::vector< Float_t > particle_energies (coincidence_size);
		std::vector< Float_t > particles_px (coincidence_size);
		std::vector< Float_t > particles_py (coincidence_size);
		std::vector< Float_t > particles_pz (coincidence_size);
		std::vector< Float_t > particles_X (coincidence_size);
		std::vector< Float_t > particles_Y (coincidence_size);
		std::vector< Float_t > particles_tof (coincidence_size);
		std::vector< Float_t > particles_angle (coincidence_size);

		for (UInt_t j=0; j<coincidence_size; j++)
		{
			particle_shortnames[j] = fOutputCoincHandler->GetParticleName(j);

			this_particle = &(this_coincidence->GetParticle(j));
			particle_masses[j] = this_particle->GetMass();
			particle_charges[j] = this_particle->GetCharge();
			particle_energies[j] = this_particle->Energy();
			particles_px[j] = this_particle->Mom().X();
			particles_py[j] = this_particle->Mom().Y();
			particles_pz[j] = this_particle->Mom().Z();
			particles_X[j] = this_particle->X();
			particles_Y[j] = this_particle->Y();
			particles_tof[j] = this_particle->Tof();

			next_particle = &(this_coincidence->GetParticle( (j+1) % coincidence_size ) );
			particles_angle[j] = this_particle->Mom().Angle( next_particle->Mom() );
		}
		fiShortname_in_Coincidence_vector.push_back(particle_shortnames);
		fiMass_in_Coincidence_vector.push_back(particle_masses);
		fiCharge_in_Coincidence_vector.push_back(particle_charges);
		fiEnergy_in_Coincidence_vector.push_back(particle_energies);
		fiPx_in_Coincidence_vector.push_back(particles_px);
		fiPy_in_Coincidence_vector.push_back(particles_py);
		fiPz_in_Coincidence_vector.push_back(particles_pz);
		fiX_in_Coincidence_vector.push_back(particles_X);
		fiY_in_Coincidence_vector.push_back(particles_Y);
		fiTof_in_Coincidence_vector.push_back(particles_tof);
		fiAngle_in_Coincidence_vector.push_back(particles_angle);
	}
}


//----------------------------END OF GO4 SOURCE FILE ---------------------

