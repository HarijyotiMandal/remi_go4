#include "hitfinder.h"

#include <math.h>
#include "Rtypes.h"
#include "Math/Interpolator.h"
//#include "../StepExtractAcq/TRemiAcqirisPeak.h" // for EPolarity


std::vector<Double_t> HitFinder_Extrema(short* data, unsigned int ni)
{
	//TODO: make parameters
	const Double_t threshold = 2000;
	const Double_t baseline = 0;

	std::vector<Double_t> hits;

	// feed the data into the interpolator
	Double_t xi[ni], yi[ni];

	for ( UInt_t i = 0; i < ni; ++i )
	{
		xi[i] = (Double_t) i;
		yi[i] = (Double_t) data[i] - baseline;
	}

	ROOT::Math::Interpolator * inter = new ROOT::Math::Interpolator(ni, ROOT::Math::Interpolation::kLINEAR);
	inter->SetData(ni, xi, yi);

	// get the derivative
	Double_t di[ni];

	for ( UInt_t i = 0; i < ni; ++i )
	{
		di[i] = inter->Deriv(xi[i]);
	}

	// find the zero crossings of the derivative
	Double_t d, d2, x, x2, y, y2;
//	Int_t polarity;
	Double_t pos, m;

	for ( UInt_t i = 0; i < ni-1; ++i )
	{
		d  = di[i];
		d2 = di[i+1];

		x  = xi[i];
		x2 = xi[i+1];

		y  = yi[i];
		y2 = yi[i+1];

		// test wether the current point should be skipped
		// every point that gets through these tests is a signal

		// this is noise
		if ((fabs(y) < threshold) && (fabs(y2) < threshold))
			continue;

		// a and b have the same sign -> not a crossing
		if (d * d2 > 0)
			continue;

		// a and b are equal -> slope is constant
		if (fabs(d - d2) < 1e-8)
			continue;

		// second point is the crossing, will find it in the next iteration
		if ((d != 0) && (d2 == 0))
			continue;

		// ignore maxima (minima) in the negative (positive)
//		polarity = 0;
		if (d > d2) { // maximum
			if (y < 0) // below zero
				continue;
//			polarity = kPositive;
		}
		if (d < d2) { // minimum
			if (y > 0) // above zero
				continue;
//			polarity = kNegative;
		}

		// calculate the crossing
		m = d2 / (d - d2);
		pos = x2 - (x - x2) * m;

//		// convert the position from indices to time
//		pos = pos * fParentChannel->getSampDistNs() + Pulse->getTimestamp();

		hits.push_back(pos);
	}

	// clean up
	delete inter;

	return hits;
}



