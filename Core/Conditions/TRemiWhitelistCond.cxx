#include "TRemiWhitelistCond.h"


TRemiWhitelistCond::TRemiWhitelistCond() :
	TGo4Condition(), num(0), values(NULL)
{
}

TRemiWhitelistCond::TRemiWhitelistCond(const char* name, const char* title, const Int_t num, const Int_t * input) :
	TGo4Condition(name, title), num(num)
{
	values = (Int_t *) malloc(sizeof(*values) * num);
	memcpy(values, input, sizeof(*values) * num);
}

TRemiWhitelistCond::TRemiWhitelistCond(const char * name, const char * title, const Int_t start, const Int_t stop, const Int_t step) :
	TGo4Condition(name, title)
{
	num = (stop - start) / step;

	if (num <= 0) {
		num = 0;
	}

	num += 1;
	values = (Int_t *) malloc(sizeof(*values) * num);
	for (int i=0; i<num; ++i) {
		values[i] = start + i * step;
	}
}

TRemiWhitelistCond::~TRemiWhitelistCond()
{
	free(values);
	values = NULL;
}

Bool_t TRemiWhitelistCond::Test(Int_t value)
{
	IncCounts();

	for (int i=0; i<num; ++i) {
		if (value == values[i]) {
//			std::cout << i << " " << values[i] << " " << value << std::endl;
			IncTrueCounts();
			return kTRUE;
		}
	}

	return kFALSE;
}

void TRemiWhitelistCond::PrintCondition(Bool_t full)
{
	TGo4Condition::PrintCondition();
	PrintValues();
}

void TRemiWhitelistCond::PrintValues()
{
	std::cout << "values[" << num << "]: {";

	if (num > 0) {
		std::cout << values[0];

		for (int i=1; i < num; ++i) {
			std::cout << ", " << values[i];
		}
	}

	std::cout << "}" << std::endl;
}

Bool_t TRemiWhitelistCond::UpdateFrom(TGo4Condition * cond, Bool_t counts)
{
	return (TGo4Condition::UpdateFrom(cond, counts));
}



