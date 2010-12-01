#ifndef _MYDETECTOR_H__
#define _MYDETECTOR_H__



#include <vector>

#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisSortedVals.h"

#include "TRandom2.h"

#define PI 3.1415926536

class TRemiAcqirisEvent;
class TRemiAcqirisChannel;
class TRemiAcqirisSettings;

enum E_identDets{kIon=1, kElec=2, kIonElec=3};


typedef std::vector<TRemiAcqirisPeak*> pVec;
typedef std::vector<TRemiAcqirisSortedVals> spVec;


class TRemiAcqirisDetector
{
public:
	TRemiAcqirisDetector()									{}
	~TRemiAcqirisDetector()									{}

protected:
	TRemiAcqirisDetector& operator=(const TRemiAcqirisDetector& in)	{return *this;}
	TRemiAcqirisDetector(const TRemiAcqirisDetector& in)				{}

public:
	
	// ------------------------------- METHODS -----------------------------------------------------------
	void submit(TRemiAcqirisEvent *);
	template<class T> double integrate_over_Puls(TRemiAcqirisPuls *puls, int step_back_samples, int integration_length);
	
	// ------------------------------- SETTERS ------------------------------------------------------------
	void setDetectorType(long in)		{detType=in;}
	
	void setIntegrationLength(int in)	{integration_length = in;}
	void setStepBackSamples(int in)		{step_back_samples = in;}
	
	void setChX1(int in)				{ChX1 = in;}
	void setPolX1(int in)				{PolX1 = in;}
	void setChX2(int in)				{ChX2 = in;}
	void setPolX2(int in)				{PolX2 = in;}
	void setChY1(int in)				{ChY1 = in;}
	void setPolY1(int in)				{PolY1 = in;}
	void setChY2(int in)				{ChY2 = in;}
	void setPolY2(int in)				{PolY2 = in;}
	void setChMCP(int in)				{ChMCP = in;}
	void setPolMCP(int in)				{PolMCP = in;}
	void setChGMD(int in)				{ChGMD = in;}
	void setPolGMD(int in)				{PolGMD = in;}
	void setChDelay(int in)				{ChDelay = in;}

	void setTimerange_start(double from)			{TRFr = from;}
	void setTimerange_stop(double to)				{TRTo = to;}
	
	void setX1Min(double in)			{x1min=in;}
	void setX1Max(double in)			{x1max=in;}
	void setX2Min(double in)			{x2min=in;}
	void setX2Max(double in)			{x2max=in;}
	void setY1Min(double in)			{y1min=in;}
	void setY1Max(double in)			{y1max=in;}
	void setY2Min(double in)			{y2min=in;}
	void setY2Max(double in)			{y2max=in;}

	void setMinibuchDistance(double in)	{mbDistance = in;}
	void setMinibunchOffset(double in)	{mbOffset = in;}
	void setNbr_of_minibunches(int in)	{nbr_of_minibunches = in;}
	void setT0(double in)				{T0=in;}

	void setTsxRange_from(double from)	{tsxLow = from; tsx = (0.5*(tsxHigh-tsxLow) + tsxLow);} 
	void setTsxRange_to(double to)		{tsxHigh = to; tsx = (0.5*(tsxHigh-tsxLow) + tsxLow);}
	void setTsyRange_from(double from)			{tsyLow = from; tsy = (0.5*(tsyHigh-tsxLow) + tsyLow);}
	void setTsyRange_to(double to)				{tsyHigh = to; tsy = (0.5*(tsyHigh-tsxLow) + tsyLow);}

	void setDelay(double in)			{delay=in;}	

	// ------------------------------- GETTERS ------------------------------------------------------------
	long getDetectorType()		{return detType;}

	int getIntegrationLength()	{return integration_length;}
	int getStepBackSize()		{return step_back_samples;}
	
	int getChX1()				{return ChX1;}
	int getPolX1()				{return PolX1;}
	int getChX2()				{return ChX2;}
	int getPolX2()				{return PolX2;}
	int getChY1()				{return ChY1;}
	int getPolY1()				{return PolY1;}
	int getChY2()				{return ChY2;}
	int getPolY2()				{return PolY2;}
	int getChMCP()				{return ChMCP;}
	int getPolMCP()				{return PolMCP;}
	int getChGMD()				{return ChGMD;}
	int getPolGMD()				{return PolGMD;}
	int getChDelay()			{return ChDelay;}

	double getTsx()				{return tsx;}
	double getTsy()				{return tsy;}

	double getTRFr()			{return TRFr;}
	double getTRTo()			{return TRTo;}

	double getX1Min()				{return x1min;}
	double getX1Max()				{return x1max;}
	double getX2Min()				{return x2min;}
	double getX2Max()				{return x2max;}
	double getY1Min()				{return y1min;}
	double getY1Max()				{return y1max;}
	double getY2Min()				{return y2min;}
	double getY2Max()				{return y2max;}

	double getMinibuchDistance()	{return mbDistance;}
	double getMinibunchOffset()		{return mbOffset;}
	short getNbr_of_minibunches()		{return nbr_of_minibunches;}

	double getI_GMD_analog_SbS(long index)			{return index<GMD_analog_vec.size()?GMD_analog_vec[index]:-1000;}
	double getI_GMD_ethernet_SbS(long index)		{return index<GMD_digital_vec.size()?GMD_digital_vec[index]:-1000;}

	// -------------------	RAW VECTORS -------------------------------------
	//function that will return the values mcp and timing peaks
	size_t getNMCPEvents()			{return mcpvec.size();}
	TRemiAcqirisPeak * getMCPPeak(long index)	{return mcpvec[index];}
	size_t getNX1Events()			{return x1vec.size();}
	TRemiAcqirisPeak * getX1Peak(long index)	{return x1vec[index];}
	size_t getNX2Events()			{return x2vec.size();}
	TRemiAcqirisPeak * getX2Peak(long index)	{return x2vec[index];}
	size_t getNY1Events()			{return y1vec.size();}
	TRemiAcqirisPeak * getY1Peak(long index)	{return y1vec[index];}
	size_t getNY2Events()			{return y2vec.size();}
	TRemiAcqirisPeak * getY2Peak(long index)	{return y2vec[index];}
	size_t getNTimEvents()			{return timingvec.size();}
	TRemiAcqirisPeak * getTim(long index)		{return timingvec[index];}


	
	// -------------------	SORTEDVALS - VECTOR --------------------------------
	size_t getNSortedEvents()						{return sp.size();}
	TRemiAcqirisSortedVals* sVal(long index)					{return &sp[index];}
		
	double	X_raw(long index)		{return sp[index].get_X();}
	double	Y_raw(long index)		{return sp[index].get_Y();}
	double	Tof_ns(long index)		{return sp[index].get_Tof();}
	int		MBIndex(int index)		{return sp[index].get_MBIndex();}
	double	Int_analog(long index)	{(sp[index].get_MBIndex()<GMD_analog_vec.size())?GMD_analog_vec[sp[index].get_MBIndex()]:-1.;}
	double	Int_digital(long index)	{(sp[index].get_MBIndex()<GMD_digital_vec.size())?GMD_digital_vec[sp[index].get_MBIndex()]:-1.;}
	double	Delay()					{return delay;}

	// ------------- things to create the SortedEvent --------------------------
	std::vector<TRemiAcqirisSortedVals> &SortedValsVector()	{return sp;}
	std::vector<double> &Int_analog_vec()			{return GMD_analog_vec;}
	std::vector<double> &Int_digital_vec()			{return GMD_digital_vec;}


private:
	void extractTimes(TRemiAcqirisChannel * ch, long pol, double fr, double to, pVec &vec);
	void sortForTimesum();
	void reconstructMCP();
	void reconstructDelayLineSignal(pVec u1, pVec u2, pVec v, std::string u);
	void reconstructSignals();
	void findBoundriesForSorting(pVec anode, double tMCP, double timesum, int &min, int &max);
	void findBoundriesForSorting(pVec anode, double tMCP, double tmin, double tmax, int &min, int &max);
	void SetIntensities(TRemiAcqirisEvent *);
	void fill_analog_GMD_vector(TRemiAcqirisEvent *ev);
	void fill_digital_GMD_vector(TRemiAcqirisEvent *ev);
	double extractDelay(TRemiAcqirisChannel *ch);
	void retrieve_MBOffset();
		
	int integration_length;
	int step_back_samples;

	int ChX1;				//channel for x1
	int PolX1;				//polarity of the peak for x1
	int ChX2;				//channel for x2
	int PolX2;				//polarity of the peak for x2
	int ChY1;				//channel for y1
	int PolY1;				//polarity of the peak for y1
	int ChY2;				//channel for y2
	int PolY2;				//polarity of the peak for y2
	int ChMCP;				//channel for mcp
	int PolMCP;				//polarity of the peak for mcp
	int ChGMD;				//channel for timing signal
	int PolGMD;				//polarity of the peak for timing signal
	int ChDelay;

	double mbDistance;			//the distance between two minibunches
	double mbOffset;			//offset for calculating the modulo
	short nbr_of_minibunches;
	double T0;					// filled in retrieve_MBOffset() and used as correction parameter for the jitter of the FEL-Trigger

	double TRFr;			//the lower edge of the time range within which the interesting events are
	double TRTo;			//the upper edge of the time range within which the interesting events are

	double tsxLow;			//the lower edge for the timesum in X
	double tsxHigh;			//the upper edge for the timesum in X
	double tsyLow;			//the lower edge for the timesum in Y
	double tsyHigh;			//the upper edge for the timesum in Y
	double tsx;				//the timesum for X calculated from upper and lower edge
	double tsy;				//the timesum for Y calculated from upper and lower edge
	
	double x1min,x1max,x2min,x2max,y1min,y1max,y2min,y2max;	// to find Boundries for sorting

	spVec sp;				//Vector containing all the Peaks sorted for timesum
	pVec x1vec;				//Vector conatining all Peak with x1
	pVec x2vec;				//Vector conatining all Peak with x2
	pVec y1vec;				//Vector conatining all Peak with y1
	pVec y2vec;				//Vector conatining all Peak with y2
	pVec mcpvec;			//Vector conatining all Peak with mcp
	pVec timingvec;			//Vector containing the Peaks with timing Signal --- only remaining to fill the MBdistance-Histogramms

	std::vector <double> GMD_analog_vec;
	std::vector <double> GMD_digital_vec;
	double delay;

	long detType;
		
	TRandom2 rnd;
};

#endif