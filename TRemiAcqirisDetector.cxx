#include <iostream>
#include <algorithm>
#include <vector>

#include <math.h>

#include "TRemiAcqirisDetector.h"

#include "TRemiAcqirisEvent.h"
#include "TRemiAcqirisChannel.h"
#include "TRemiAcqirisPuls.h"
#include "TRemiAcqirisPeak.h"
#include "TRemiAcqirisSettings.h"
#include "TRemiAcqirisArchive.h"
#include "TRemiAcqirisSortedVals.h"

#include "TRandom2.h"



//###############################################TRemiAcqirisDetector##########################################################################################
//___________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::submit(TRemiAcqirisEvent * ev)
{
	//clear the vector that contains the sorted Events
	sp.clear();

	//clear the vectors that contains the unsorted TRemiAcqirisPeaks
	x1vec.clear();
	x2vec.clear();
	y1vec.clear();
	y2vec.clear();
	mcpvec.clear();
	timingvec.clear();


	//fill the vectors, that contain the unsorted Peaks with the right values//
	extractTimes(ev->getChannel(ChX1),PolX1,TRFr,TRTo,x1vec);
	extractTimes(ev->getChannel(ChX2),PolX2,TRFr,TRTo,x2vec);
	extractTimes(ev->getChannel(ChY1),PolY1,TRFr,TRTo,y1vec);
	extractTimes(ev->getChannel(ChY2),PolY2,TRFr,TRTo,y2vec);
	extractTimes(ev->getChannel(ChMCP),PolMCP,TRFr,TRTo,mcpvec);
	extractTimes(ev->getChannel(ChGMD),PolGMD,TRFr,TRTo,timingvec);

	//find the peaks that belong to one detector event by checking the timesum
	//and fill the sorted Events vector
	retrieve_MBOffset();
	sortForTimesum();
	reconstructSignals();
	std::sort(sp.begin(),sp.end());
	SetIntensities(ev);
	setDelay(extractDelay(ev->getChannel(ChDelay)));

	return;
}

//___________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::extractTimes(TRemiAcqirisChannel * ch, long pol, double fr, double to, pVec &vec)
{
	//--fill the vector with peaks--//
	long count=0;
	long i = 0;
	while(i < ch->getNbrPeaks())
	{
		if (ch->getPeak(i)->getCFD() >= fr)				//if cfd value is bigger than from
		if (ch->getPeak(i)->getCFD() < to)				//if cfd value is lower than to
		if (ch->getPeak(i)->getPolarity() == pol)		//and peak has right polarity
		{
			vec.push_back(ch->getPeak(i));				//add peak to vector
		}
		i++;
	}
}

//___________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::sortForTimesum()
{
	//--calculate the timesum from the given lower and upper boundries for it--//
	tsx = getTsx();
	tsy = getTsy();

	int iMcp=0;
	while(iMcp<mcpvec.size())
	{
		//--finde die indizes die relevant sind um zeit zu sparen--//
		int iX1min,iX1max,iX2min,iX2max,iY1min,iY1max,iY2min,iY2max;
		findBoundriesForSorting(x1vec,mcpvec[iMcp]->getCFD(),x1min,x1max,iX1min,iX1max);
		findBoundriesForSorting(x2vec,mcpvec[iMcp]->getCFD(),x2min,x2max,iX2min,iX2max);
		findBoundriesForSorting(y1vec,mcpvec[iMcp]->getCFD(),y1min,y1max,iY1min,iY1max);
		findBoundriesForSorting(y2vec,mcpvec[iMcp]->getCFD(),y2min,y2max,iY2min,iY2max);
					
		//go through all possible combinations//
		for(int iX1=iX1min;iX1<=iX1max;++iX1)
			 if(!x1vec[iX1]->getUsed())
			for(int iX2=iX2min;iX2<=iX2max;++iX2)
				 if(!x2vec[iX2]->getUsed())
				for(int iY1=iY1min;iY1<=iY1max;++iY1)
					 if(!y1vec[iY1]->getUsed())
					for(int iY2=iY2min;iY2<=iY2max;++iY2)
						if(!y2vec[iY2]->getUsed())
						{
							//calc the timesum//
							double sumx = x1vec[iX1]->getCFD() + x2vec[iX2]->getCFD() - 2.* mcpvec[iMcp]->getCFD();
							double sumy = y1vec[iY1]->getCFD() + y2vec[iY2]->getCFD() - 2.* mcpvec[iMcp]->getCFD();
											
							//check whether the timesum is correct//
							if ( (sumx > tsxLow) && (sumx < tsxHigh) && 
								(sumy > tsyLow) && (sumy < tsyHigh) )
							//check wether this mcp has already been used//
							{
								//if it is correct add the found combination to the vector containing the sorted peaks//
								double tof = fmod(mcpvec[iMcp]->getCFD()-mbOffset,mbDistance);
								long mbindex = (long)((mcpvec[iMcp]->getCFD()-mbOffset)/mbDistance);
								double x = x1vec[iX1]->getCFD() - x2vec[iX2]->getCFD();
								double y = y1vec[iY1]->getCFD() - y2vec[iY2]->getCFD();
								sp.push_back(TRemiAcqirisSortedVals(x,y,tof,mbindex,0));

								//remember that this mcp Peak has already been used//
								mcpvec[iMcp]->setUsed(true);
								x1vec[iX1]->setUsed(true);
								x2vec[iX2]->setUsed(true);
								y1vec[iY1]->setUsed(true);
								y2vec[iY2]->setUsed(true);

								// go to next mcp-Event
								goto nextMCP;
							}
						}			
	
		nextMCP:
			iMcp++;
	
	}
}
//___________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::reconstructMCP()
{
	tsx = getTsx();
	tsy = getTsy();
	
	//go through all possible combinations//
	int iX1=0;	
		while(iX1<x1vec.size())
		{
			 if(!x1vec[iX1]->getUsed())
			for(int iX2=0;iX2<x2vec.size();iX2++)
				 if(!x2vec[iX2]->getUsed())
					 if(fabs(x1vec[iX1]->getCFD()-x2vec[iX2]->getCFD()) < tsx)
				for(int iY1=0;iY1<y1vec.size();iY1++)
					 if(!y1vec[iY1]->getUsed())
					 if( fabs(x1vec[iX1]->getCFD() - y1vec[iY1]->getCFD()) < tsx ) // test whether y- and x-Signals fit together 
					for(int iY2=0;iY2<y2vec.size();iY2++)
						if(!y2vec[iY2]->getUsed())
							if(fabs(y1vec[iY1]->getCFD()-y2vec[iY2]->getCFD()) < tsy)
							{
								double mcpx = 0.5*(x1vec[iX1]->getCFD()+x2vec[iX2]->getCFD()-tsx);
								double mcpy = 0.5*(y1vec[iY1]->getCFD()+y2vec[iY2]->getCFD()-tsy);
								if(fabs(mcpx-mcpy+1)<2.)	// create SortedVal with artificial MCP-Signal (+1 weil Verteilung von MCPX-MCPY um -1 zentriert ist)
								{
									double mcp = 0.5*(mcpx+mcpy);
									double tof = fmod(mcp-mbOffset,mbDistance);
									long mbindex = (long)((mcp-mbOffset)/mbDistance);
									double x = x1vec[iX1]->getCFD() - x2vec[iX2]->getCFD();
									double y = y1vec[iY1]->getCFD() - y2vec[iY2]->getCFD();
									sp.push_back(TRemiAcqirisSortedVals(x,y,tof,mbindex,1));

									//remember which Peaks already have been used//
									x1vec[iX1]->setUsed(true);
									x2vec[iX2]->setUsed(true);
									y1vec[iY1]->setUsed(true);
									y2vec[iY2]->setUsed(true);

									goto nextX1;
								}
							}
			nextX1:
				iX1++;
		}
}
//___________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::reconstructDelayLineSignal(pVec u1, pVec u2, pVec v, std::string SignalToReconstruct)
{
	double tsu=0,tsv=0,tsuLow=0,tsuHigh=0,tsvLow=0,tsvHigh=0;
	double u1min=0,u1max=0,u2min=0,u2max=0,vmin=0,vmax=0;
	if(SignalToReconstruct == "X1" || SignalToReconstruct == "X2")
	{	// Layer u = Y und Layer v = x
		tsu = getTsy(); tsv = getTsx();
		tsuLow = tsyLow; tsuHigh = tsyHigh;
		tsvLow = tsxLow; tsvHigh = tsxHigh;
		u1min = y1min; u1max = y1max; u2min = y2min; u2max = y2max;
		if(SignalToReconstruct == "X1") {vmin = x2min; vmax = x2max;}
		else {vmin = x1min; vmax = x1max;}
	}
	else if(SignalToReconstruct == "Y1" || SignalToReconstruct == "Y2")
	{
		// Layer u = X und Layer v = Y
		tsu = getTsx(); tsv = getTsy();
		tsuLow = tsxLow; tsuHigh = tsxHigh;
		tsvLow = tsyLow; tsvHigh = tsyHigh;
		u1min = x1min; u1max = x1max; u2min = x2min; u2max = x2max;
		if(SignalToReconstruct == "Y1") {vmin = y2min; vmax = y2max;}
		else {vmin = y1min; vmax = y1max;}
	}
	
	
	int iMCP=0;
	while(iMCP<mcpvec.size())
	{
		if(!mcpvec[iMCP]->getUsed())
		for(int iU1=0;iU1<u1.size();iU1++)
				if( (mcpvec[iMCP]->getCFD()+u1min) < u1[iU1]->getCFD())			// (t_MCP + u1min) < t_U1
				if(u1[iU1]->getCFD() < (mcpvec[iMCP]->getCFD()+u1max))			//       t_U1	   < (t_MCP + u1max)
			 if(!u1[iU1]->getUsed())
				for(int iU2=0;iU2<u2.size();iU2++)
					if((mcpvec[iMCP]->getCFD()+u2min) < u2[iU2]->getCFD())				// (t_MCP + u2min) < t_U2
					if(u2[iU2]->getCFD() < (mcpvec[iMCP]->getCFD()+u2max))
				 if(!u2[iU2]->getUsed())
				 {
					// wenn Kombination aus U1, U2 & MCP die Zeitsumme erf¸llt
					 double sumu = u1[iU1]->getCFD() + u2[iU2]->getCFD() - 2.* mcpvec[iMCP]->getCFD();
					 if ( (sumu > tsuLow) && (sumu < tsuHigh) )
					 {
						 for(int iV=0;iV<v.size();iV++) // gehe durch Signale des Layers V
						 {
						  if(!v[iV]->getUsed())
						  	  if((mcpvec[iMCP]->getCFD()+vmin) < v[iV]->getCFD())	// falls (t_MCP + vmin) < t_V < (t_MCP + vmax) erzeuge k¸nstliches X2
							  if(v[iV]->getCFD() < (mcpvec[iMCP]->getCFD()+vmax))
							  //if( fabs(u1[iU1]->getCFD() - v[iV]->getCFD()) < tsu ) // test whether u- and v-Signals fit together
							  {
								double reconst = tsv - v[iV]->getCFD() + 2*mcpvec[iMCP]->getCFD();
								double tof = fmod(mcpvec[iMCP]->getCFD()-mbOffset,mbDistance);
								long mbindex = (long)((mcpvec[iMCP]->getCFD()-mbOffset)/mbDistance);
								double u_Ort = u1[iU1]->getCFD() - u2[iU2]->getCFD();
								double v_Ort;
								if(SignalToReconstruct == "X1" || SignalToReconstruct == "Y1") // falls das erste Signal des v-Layers rekonstruiert werden soll
									v_Ort = reconst - v[iV]->getCFD(); // v_Ort = v1 -v2
								else // (SignalToReconstruct == "X2" || SignalToReconstruct == "Y2")
									v_Ort = v[iV]->getCFD() - reconst;
								
								// Je nachdem welches Signal rekonstruiert wurde muss der neue sortierte Hit anders erzeugt werden
								if	   (SignalToReconstruct == "X1")
									sp.push_back(TRemiAcqirisSortedVals(v_Ort,u_Ort,tof,mbindex,2)); // Reconstruction Method set to 2
								else if(SignalToReconstruct == "X2")
									sp.push_back(TRemiAcqirisSortedVals(v_Ort,u_Ort,tof,mbindex,3)); // Reconstruction Method set to 3
								else if(SignalToReconstruct == "Y1")
									sp.push_back(TRemiAcqirisSortedVals(u_Ort,v_Ort,tof,mbindex,4)); // Reconstruction Method set to 4
								else if(SignalToReconstruct == "Y2")
									sp.push_back(TRemiAcqirisSortedVals(u_Ort,v_Ort,tof,mbindex,5)); // Reconstruction Method set to 5
									

								//remember which Peaks already have been used//
								mcpvec[iMCP]->setUsed(true);
								u1[iU1]->setUsed(true);
								u2[iU2]->setUsed(true);
								v[iV]->setUsed(true);

								goto nextMCP;
							  }
						 }
					  
					 }
							
				 }
		nextMCP:
			 iMCP++;
	}
}
//___________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::reconstructSignals()
{
	reconstructMCP();
	
	int tuple[4]={1,2,3,4};
	for(int i=1;i<4;i++)
	{
		double random = rnd.Rndm();
		int j = (int)(random*(i+1));
		//swap tuple[i] and tuple[j]
		int tmp = tuple[i];
		tuple[i]=tuple[j];
		tuple[j]=tmp;
	}
	
	for(int i=0;i<4;i++)
		switch(tuple[i])
		{
			case 1:
				reconstructDelayLineSignal(y1vec,y2vec,x2vec,"X1");
				break;
			case 2:
				reconstructDelayLineSignal(y1vec,y2vec,x1vec,"X2");
				break;
			case 3:
				reconstructDelayLineSignal(x1vec,x2vec,y2vec,"Y1");
				break;
			case 4:
				reconstructDelayLineSignal(x1vec,x2vec,y1vec,"Y2");
				break;
		}		
}
//___________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::findBoundriesForSorting(pVec anode, double tMCP, double timesum, int &min, int &max)
{
	bool firsttime=true;
	min=-1;max=-2;

	for (int i=0;i<anode.size();i++)
	{
		double tAnode=anode[i]->getCFD();
		if(tAnode<tMCP)
			continue;
		else if(tAnode > (tMCP+timesum))
			break;
		else
		{
			if(firsttime)
			{
				min=i;
				firsttime=false;
			}

			max=i;
		}
	}

}
//_____________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::findBoundriesForSorting(pVec anode, double tMCP, double tmin, double tmax,int &min, int &max)
{
	bool firsttime=true;
	min=-1;max=-2;

	for (int i=0;i<anode.size();i++)
	{
		double tAnode=anode[i]->getCFD();
		if(tAnode < (tMCP+tmin))
			continue;
		else if((tMCP+tmax) < tAnode)
			break;
		else	// (tMCP+tmin) <= tAnode <= (tMCP+tmax)
		{
			if(firsttime)
			{	min=i;	firsttime=false;	}
			max=i;
		}
	}
}
//_____________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::SetIntensities(TRemiAcqirisEvent *event)
{
	fill_analog_GMD_vector(event);
	fill_digital_GMD_vector(event);

	return;
}
//___________________________________________________________________________________________________________________
template<class T>
double TRemiAcqirisDetector::integrate_over_Puls(TRemiAcqirisPuls *puls, int step_back_samples = 3, int integration_length = 50)
{
	double integral=0;
	int startpos=0,stoppos=0;
	
	T *data = (T*)puls->getData();
	double baseline = puls->getParentChannel()->getBaseline();
	double noise = puls->getParentChannel()->getNoise();
	bool start = false;

		//// search a new baseline first
		baseline = 0;
		for(int iData=0;iData<puls->getParentChannel()->getBackSize();iData++)
			baseline+=data[iData];
		baseline/=puls->getParentChannel()->getBackSize();
	
		for(int iData=step_back_samples;iData<puls->getLength();iData++)
		{
			if(start == false) // suche nach Wert auﬂerhalb des Rauschlevels <-> ansteigende Flanke des ersten GMD-Peaks
			{
				if( fabs(data[iData]-baseline) > noise )
				{start = true; startpos = iData - step_back_samples; iData = startpos;}
			}
			else // start gefunden dann integriere feste Anzahl von samples
			{
				//// ---------- VERSION A -------------
				//if( iData <= (startpos + integration_length) )
				//{integral += (abs(data[iData]-baseline)* puls->getParentChannel()->getVertGain()); stoppos = iData;}
				//else // wenn Integration abgeschlossen wurde
				//	break;

				// ---------- VERSION B -------------
				integral += (fabs(data[iData]-baseline)* puls->getParentChannel()->getVertGain());
				if((data[iData]-baseline)<0 && iData >= (startpos+integration_length))
				{
					stoppos = iData;
					break;
				}
			}
		}
	if(stoppos!=0)
		return (integral/(stoppos-startpos));
	else 
		return -10.;
}
//___________________________________________________________________________________________________________________
void TRemiAcqirisDetector::fill_analog_GMD_vector(TRemiAcqirisEvent *ev)
{
	// clear GMD_analog_vec first
	GMD_analog_vec.clear();


	for(int iMB=0;iMB<getNbr_of_minibunches();iMB++)
	{
		GMD_analog_vec.push_back(-10.); // initialisiere den iMB-ten Eintrag

		// go through the analog GMD-Pulses and find the first on with the right mb index
		for(int iPuls=0;iPuls<ev->getChannel(TRemiAcqirisDetector::getChGMD())->getNbrPulses();iPuls++)
		{
			// beim ersten mal kann noch nix groﬂ schiefgehen
			if(iPuls == 0)
			{
				if( (int)(ev->getChannel(getChGMD())->getPuls(iPuls)->getTimestamp()/mbDistance) == iMB ) // erstmal muﬂ der timestamp zum minibunch passen
				{
					double intensity = -10.;

					if(ev->getNbrBits() == 16)
						intensity = integrate_over_Puls<short>(ev->getChannel(getChGMD())->getPuls(iPuls),step_back_samples,integration_length);
					else if(ev->getNbrBits() == 8)
						intensity = integrate_over_Puls<char>(ev->getChannel(getChGMD())->getPuls(iPuls),step_back_samples,integration_length);

					GMD_analog_vec[iMB] = intensity;
					break;
				}
			}
			else
			{
				// suche den richtigen Puls
				if( (int)(ev->getChannel(getChGMD())->getPuls(iPuls)->getTimestamp()/mbDistance) == iMB) // erstmal muﬂ der timestamp zum minibunch passen
				if( (ev->getChannel(getChGMD())->getPuls(iPuls)->getTimestamp() - ev->getChannel(getChGMD())->getPuls(iPuls-1)->getTimestamp()) > 1000 )	// auﬂerdem sollte es der erste Puls in diesem minibunch sein -- sollre aber eigentlich auf Grund des break unnˆtig sein
				{
					double intensity = -10.;

					if(ev->getNbrBits() == 16)
						intensity = integrate_over_Puls<short>(ev->getChannel(getChGMD())->getPuls(iPuls),step_back_samples,integration_length);
					else if(ev->getNbrBits() == 8)
						intensity = integrate_over_Puls<char>(ev->getChannel(getChGMD())->getPuls(iPuls),step_back_samples,integration_length);

					GMD_analog_vec[iMB] = intensity;
					break;
				}
			}
		}
	}

	return;
}
//________________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::fill_digital_GMD_vector(TRemiAcqirisEvent *ev)
{
	// clear GMD_digital_vec first
	GMD_digital_vec.clear();

	for(int iMB=0;iMB<getNbr_of_minibunches();iMB++)
	{
		if( (iMB*10) < 400)
			GMD_digital_vec.push_back(ev->getGMD_ethernet(iMB*10));
	}
}
//________________________________________________________________________________________________________________________________________________________________
double TRemiAcqirisDetector::extractDelay(TRemiAcqirisChannel * ch)
{
        double temp=0;
        double gain = ch->getVertGain();
        double offset = ch->getOffset();

        for (size_t i=0;i < ch->getNbrPulses();++i)
        {
                temp = 0;
                TRemiAcqirisPuls * p = ch->getPuls(i);
                
				if(ch->getParentEvent()->getNbrBits() == 16)
				{
					short * d = (short*) p->getData();
					for (int j=0;j<p->getLength();++j)
							temp += (d[j]*gain)-offset;
					temp /= p->getLength();
				}
				else if(ch->getParentEvent()->getNbrBits() == 8)
				{
					char * d = (char*) p->getData();
					for (int j=0;j<p->getLength();++j)
							temp += (d[j]*gain)-offset;
					temp /= p->getLength();
				}
        }
        return temp;
}
//________________________________________________________________________________________________________________________________________________________________
void TRemiAcqirisDetector::retrieve_MBOffset()
{
	// This function uses the GMD-Channel to get a shot-by-shot MBOffset to compensate for the jitter of FEL-Trigger
		double temp = 0;
	for(int i=0;i<timingvec.size();i++) {
		temp = fmod(timingvec[i]->getCFD(),mbDistance);
		//if( (temp > 287.) && (temp < 293.))
			break;
	}
	
	//std::cout << "MBOffset: " << temp << std::endl;
	setMinibunchOffset(temp-363.5);
}