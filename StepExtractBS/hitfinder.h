#ifndef GUARD_HITFINDER_H
#define GUARD_HITFINDER_H

#include <vector>
#include "Rtypes.h"

std::vector<Double_t> HitFinder_Extrema(Short_t* data, UInt_t ni, Double_t baseline, Double_t threshold);

#endif // GUARD_HITFINDER_H
