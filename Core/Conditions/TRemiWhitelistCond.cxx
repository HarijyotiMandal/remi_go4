#include "TRemiWhitelistCond.h"


TRemiWhitelistCond::TRemiWhitelistCond() :
	TGo4Condition(), num(0), indices(NULL)
{
}

TRemiWhitelistCond::TRemiWhitelistCond(const char* name, const char* title, const Int_t num, const Int_t * input) :
	TGo4Condition(name, title), num(num)
{
	indices = (Int_t *) malloc(sizeof(*indices) * num);
	memcpy(indices, input, sizeof(*indices) * num);
}

TRemiWhitelistCond::TRemiWhitelistCond(const char * name, const char * title, const Int_t start, const Int_t stop, const Int_t step) :
	TGo4Condition(name, title)
{
	num = (stop - start) / step;

	if (num <= 0) {
		num = 0;
	}

	num += 1;
	indices = (Int_t *) malloc(sizeof(*indices) * num);
	for (int n=0; n<num; ++n) {
		indices[n] = start + n * step;
	}
}

TRemiWhitelistCond::~TRemiWhitelistCond()
{
	free(indices);
	indices = NULL;
}

Bool_t TRemiWhitelistCond::Test(Int_t index)
{
	IncCounts();

	for (int n=0; n<num; ++n) {
		if (index == indices[n]) {
//			std::cout << n << " " << indices[n] << " " << index << std::endl;
			IncTrueCounts();
			return kTRUE;
		}
	}

	return kFALSE;
}

void TRemiWhitelistCond::PrintCondition(Bool_t full)
{
	TGo4Condition::PrintCondition();
	PrintIndices();
}

void TRemiWhitelistCond::PrintIndices()
{
	std::cout << "indices[" << num << "]: {";

	if (num > 0) {
		std::cout << indices[0];

		for (int n=1; n < num; ++n) {
			std::cout << ", " << indices[n];
		}
	}

	std::cout << "}" << std::endl;
}

Bool_t TRemiWhitelistCond::UpdateFrom(TGo4Condition * cond, Bool_t counts)
{
	return (TGo4Condition::UpdateFrom(cond, counts));
}



