#ifndef TREMIWHITELISTCOND_H
#define TREMIWHITELISTCOND_H

#include "TGo4Condition.h"


class TRemiWhitelistCond : public TGo4Condition {
	public:
		TRemiWhitelistCond();
		TRemiWhitelistCond(const char * name, const char * title, const Int_t num, const Int_t * indices);
		TRemiWhitelistCond(const char * name, const char * title, const Int_t min, const Int_t max, const Int_t step);
		virtual ~TRemiWhitelistCond();

		virtual void SetValues() {} //TODO
		virtual Bool_t Test(Int_t index);

		void PrintCondition(Bool_t full = kFALSE);
		void PrintIndices();

		Bool_t UpdateFrom(TGo4Condition * cond, Bool_t counts);

	private:
		Int_t num;
		Int_t * indices;

	ClassDef(TRemiWhitelistCond, 1);
};

#endif // TREMIWHITELISTCOND_H
