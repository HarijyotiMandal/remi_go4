#ifndef HITFINDER_H
#define HITFINDER_H

#include <vector>
#include "Rtypes.h"

std::vector<Double_t> HitFinder_Extrema(Short_t* data, UInt_t ni, Double_t baseline, Double_t threshold);

#endif // HITFINDER_H
