#include "TRemiAcqirisSortedVals.h"
#include "TRemiAcqirisArchive.h"

//________________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisSortedVals::write(TRemiAcqirisArchive &ar)
{
		ar  << (double) x_raw
			<< (double) y_raw
			<< (double) tof
			<< (long)   minibunchIndex
			<< (short)	reconstruction_number;

}
//________________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisSortedVals::read(TRemiAcqirisArchive &ar)
{
	ar  >> (double) x_raw
		>> (double) y_raw
		>> (double) tof
		>> (long) minibunchIndex
		>> (short) reconstruction_number;
}
//________________________________________________________________________________________________________________________________________________________________
bool TRemiAcqirisSortedVals::operator <(TRemiAcqirisSortedVals &b)
{
	TRemiAcqirisSortedVals &a(*this);
	double t_a = a.get_Tof()+ a.get_MBIndex()*9969.;
	double t_b = b.get_Tof()+ b.get_MBIndex()*9969.;
	return (t_a < t_b);
}