#include "TRemiRollingParameter.h"

#include "TGo4Parameter.h"
#include "TObjArray.h"
#include "TGo4ParameterMember.h"

/**
 * \brief Default constructor
 */
TRemiRollingParameter::TRemiRollingParameter() : TGo4Parameter("TRemiRollingParameter")
{
}

/**
 * \brief Constructor with name
 */
TRemiRollingParameter::TRemiRollingParameter(const char* name) : TGo4Parameter(name)
{
}

/**
 * \brief Destructor
 */
TRemiRollingParameter::~TRemiRollingParameter()
{
}

/**
 * \brief Set parameter name to value (will be overwritten if macro produced by ExportSettings.C is called)
 */
void TRemiRollingParameter::SetParameter(TString name, TString value)
{
	TObjArray * DataMembers = new TObjArray();
	DataMembers->SetOwner(kTRUE);
	GetMemberValues(DataMembers);

	TGo4ParameterMember * member = dynamic_cast<TGo4ParameterMember*>(DataMembers->FindObject(name));
	if (member) {
		member->SetStrValue(value);
		SetMemberValues(DataMembers);
	}

	delete DataMembers;
}


ClassImp(TRemiRollingParameter);

