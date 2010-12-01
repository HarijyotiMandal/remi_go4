#ifndef _MYSORTEDVALS_H__
#define _MYSORTEDVALS_H__



class TRemiAcqirisArchive;



class TRemiAcqirisSortedVals		//this is just a container class that contains one sorted event
{
public:
	//---------------- CONSTRUCTOR & DESTRUCTOR ---------------------------------------
		TRemiAcqirisSortedVals()																{}
		TRemiAcqirisSortedVals(double x,double y, double ToF, long MBindex, short recnbr)
			: tof(ToF), x_raw(x), y_raw(y),minibunchIndex(MBindex),	reconstruction_number(recnbr)			{}
		~TRemiAcqirisSortedVals()		{}

		bool operator < (TRemiAcqirisSortedVals &b);

		void	write(TRemiAcqirisArchive &ar);
		void	read(TRemiAcqirisArchive &ar);
	//--------------------- SETTERS ----------------------------------------------------
		void	set_Tof(double in)								{tof = in;}
		void	set_X(double in)								{x_raw = in;}
		void	set_Y(double in)								{y_raw = in;}
		void	set_MBIndex(long in)							{minibunchIndex=in;}	
	//--------------------- GETTERS ----------------------------------------------------	
		double	get_Tof() const										{return tof;}	
		double	get_X()	const										{return x_raw;}	
		double	get_Y() const										{return y_raw;}	
		long	get_MBIndex() const									{return minibunchIndex;}
		short	get_ReconNbr() const								{return reconstruction_number;}	

private:
		double	tof;			//contains the raw time of flight
		double	x_raw;		//the raw x component of the detector
		double	y_raw;		//the raw y component of the detector
		long	minibunchIndex;
		short	reconstruction_number;
		
};


#endif