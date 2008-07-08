#include <math.h>
#include "TROOT.h"
#define numchan 6   // number of channels
#define numhit 3   // number of hits


Int_t reconstr(Int_t rtdc[][numhit],Int_t u1, Int_t u2, Int_t v1, Int_t v2, Int_t w1, Int_t w2, Int_t time,
	     Int_t rtusum, Int_t low_tusum, Int_t up_tusum,
	     Int_t rtvsum, Int_t low_tvsum, Int_t up_tvsum,
	     Int_t rtwsum, Int_t low_twsum, Int_t up_twsum)
{

    Int_t i,j,k,m,n;
    Int_t tester;
    Int_t permutat[numchan/2][2];
    Int_t layer[numchan/2][5];        //contains layer-information
    Int_t miss[numchan/2][numhit];      // contains infomation on missing hits for pos. sign;
    Bool_t miss_time[numhit]={kFALSE,kFALSE,kFALSE};                //contains information on missing time sign
    Int_t sig_counter[numhit]={0,0,0},tsum=0,help=0;
    Bool_t help1,help2;

    extern Bool_t tsum_test(Int_t sig1, Int_t sig2,Int_t time, Int_t low, Int_t up);

    extern void swap(int& token1,int& token2);

    extern Bool_t test_time(Int_t sig1_layer1, Int_t sig2_layer1,Int_t tsum_layer1, Int_t sig1_layer2, Int_t sig2_layer2, Int_t tsum_layer2);

	layer[0][0]=u1;
	layer[0][1]=u2;
	layer[0][2]=rtusum;
	layer[0][3]=low_tusum;
	layer[0][4]=up_tusum;

	layer[1][0]=v1;
	layer[1][1]=v2;
	layer[1][2]=rtvsum;
	layer[1][3]=low_tvsum;
	layer[1][4]=up_tvsum;

	layer[2][0]=w1;
	layer[2][1]=w2;
	layer[2][2]=rtwsum;
	layer[2][3]=low_twsum;
	layer[2][4]=up_twsum;

	permutat[0][0]=0;
	permutat[0][1]=1;
	permutat[1][0]=0;
	permutat[1][1]=2;
	permutat[2][0]=1;
	permutat[2][1]=2;

	// check, how many hits are present
	
	for(k=0;k<numhit;k++)    // go through all hits
	{
	    tester = rtdc[7][k];
	    if((tester > 10) && (tester < 2.2e6))
	    {
		miss_time[k]=kFALSE;
	    }
	    else miss_time[k]=kTRUE;
	    
	    for(i=0;i<numchan/2;i++)   // go through all layers
	    {
		miss[i][k]=0;
		for(j=0;j<2;j++)     // go through both ends
		{

		    tester = rtdc[layer[i][j]][k];
		    if((tester < 10) || (tester > 2.2e6))
		    {
			miss[i][k]+=(j+1);
		    }
		}
	    }
	}

	for(k=0;k<numhit;k++)    // go through all hits
	{
	    for(i=0;i<numchan/2;i++)   // go through all layers
	    {
		if(miss[i][k]<3)
		    sig_counter[k]++;   // increments if at least one end has signal
	    }
	}



	    ////////////////////////////////////////////
	    //                                        //
	    //   Challenging the Double-Hit-Proble m  //
	    //                                        //
	    ////////////////////////////////////////////
	

	k=1;
	while(sig_counter[k] > 0)
	{
		    
	    ////////////////////////////////////////////
	    //                                        //
	    //    Reconstruct overlapping signals     //
	    //     (by doubling the first hit)        //
	    //                                        //
	    ////////////////////////////////////////////
	    for(i=0;i<numchan/2;i++)    // go through all layers
	    {
		
		if(miss[i][k]!=0)
		{
		    if ((miss[i][k]==1) && (miss[i][k-1]!=1))         //first end (index = 0) missing
		    {
			tester=layer[i][2];    //load time-sum information
			tsum = rtdc[layer[i][1]][k] + rtdc[layer[i][0]][k-1] - (2*rtdc[7][k]);
			if (fabs(tsum-tester)<=100)
			{
			    if(tsum <= tester)
				rtdc[layer[i][0]][k]= tester - rtdc[layer[i][1]][k] +  (2*rtdc[7][k]);
			    else
			    {
				rtdc[layer[i][0]][k]=rtdc[layer[i][0]][k-1];
				rtdc[layer[i][0]][k-1]= tester - rtdc[layer[i][1]][k-1] +  (2*rtdc[7][k-1]);
  			    }
			}
		    }
		    if ((miss[i][k]==2) && (miss[i][k-1]!=2))         //second end (index = 1) missing
		    {
			tester=layer[i][2];    //load time-sum information
			tsum = rtdc[layer[i][1]][k-1] + rtdc[layer[i][0]][k] - (2*rtdc[7][k]);
			if (fabs(tsum-tester)<=100)
			{
			    if(tsum <= tester)
				rtdc[layer[i][1]][k]= tester - rtdc[layer[i][0]][k] +  (2*rtdc[7][k]);
			    else
			    {
				rtdc[layer[i][1]][k]=rtdc[layer[i][1]][k-1];
				rtdc[layer[i][1]][k-1]= tester - rtdc[layer[i][0]][k-1] +  (2*rtdc[7][k-1]);
  			    }
			}
		    }

		}
	    }
	    k++;
	}	//while(sig_counter[k] > 1)

	    ////////////////////////////////////////////
	    //                                        //
	    //          Sort the Signals              //
	    //                                        //
	    ////////////////////////////////////////////

	k=0;
	while(sig_counter[k] > 1)
	{
	    for(i=0;i<3;i++)    // go through all layers
	    {
		//check the time-sum
		help1=tsum_test(rtdc[layer[i][0]][k],rtdc[layer[i][1]][k],rtdc[7][k],layer[i][3],layer[i][4]);
		if(!help1 && !miss_time[k])  // if incorrect
		{
		    //Maybe one signal-end was noise -> information follows in next channel
		    // Maybe swapped with following hits		    
		    if(k < 2)
		    {
			if(miss[i][k+1] == 0) //check both channels
			{
			    help1=tsum_test(rtdc[layer[i][0]][k+1],rtdc[layer[i][1]][k],rtdc[7][k],layer[i][3],layer[i][4]);
			    help2=tsum_test(rtdc[layer[i][0]][k],rtdc[layer[i][1]][k+1],rtdc[7][k],layer[i][3],layer[i][4]);
			    if (help1 && !help2)
				swap(rtdc[layer[i][0]][k],rtdc[layer[i][0]][k+1]);
			    if (!help1 && help2)
				swap(rtdc[layer[i][1]][k],rtdc[layer[i][1]][k+1]);
			    if (help1 && help2)
			    {
				swap(rtdc[layer[i][0]][k],rtdc[layer[i][0]][k+1]);
				swap(rtdc[layer[i][1]][k],rtdc[layer[i][1]][k+1]);
			    }
			}
			else if(miss[i][k+1] == 1)
			{
			     if (tsum_test(rtdc[layer[i][0]][k],rtdc[layer[i][1]][k+1],rtdc[7][k],layer[i][3],layer[i][4]))
				rtdc[layer[i][1]][k] = rtdc[layer[i][1]][k+1];
			}
			else if(miss[i][k+1] == 2)
			{
			     if (tsum_test(rtdc[layer[i][0]][k+1],rtdc[layer[i][1]][k],rtdc[7][k],layer[i][3],layer[i][4]))
				rtdc[layer[i][0]][k] = rtdc[layer[i][0]][k+1];
			}
		    }
		    //Maybe time-signal of hit is wrong
		}//	if(!help1)



		// now will go through all permutations of the layers
		m = permutat[i][0];
		n = permutat[i][1];
		//reconstruct time signals by comparing two layers
		help1 = tsum_test(rtdc[layer[m][0]][k],rtdc[layer[m][1]][k],rtdc[7][k],layer[m][3],layer[m][4]);
		help2 = tsum_test(rtdc[layer[n][0]][k],rtdc[layer[n][1]][k],rtdc[7][k],layer[n][3],layer[n][4]);

//		if(miss_time[k] && (miss[m][k] == 0) && (miss[n][k] == 0))
		if(!help1 && !help2 && (miss[m][k] == 0) && (miss[n][k] == 0))
		{
		    
		    if(test_time(rtdc[layer[m][0]][k],rtdc[layer[m][1]][k],layer[m][2],rtdc[layer[n][0]][k],rtdc[layer[n][1]][k],layer[n][2]))
		    {	
			rtdc[7][k] = (Int_t) (0.5 * (float)(rtdc[layer[m][0]][k] + rtdc[layer[m][1]][k] - layer[m][2]));
		    }
		    
		}//if((miss[m][k] == 0) && (miss[n][k] == 0))
	    }
	    
	    k++;
	}



       

    return help;
}

Bool_t tsum_test(Int_t sig1, Int_t sig2,Int_t time, Int_t low, Int_t up)
{
    Int_t help = sig1 + sig2 - 2*time;
   
    if((help > low) && (help < up)) return kTRUE;
    else return kFALSE;
}

Bool_t test_time(Int_t sig1_layer1, Int_t sig2_layer1,Int_t tsum_layer1, Int_t sig1_layer2, Int_t sig2_layer2, Int_t tsum_layer2)
{
    Float_t test1, test2;

    test1 = 0.5*(float)(sig1_layer1 + sig2_layer1 - tsum_layer1);

    test2 = 0.5*(float)(sig1_layer2 + sig2_layer2 - tsum_layer2);

    if (fabs(test1-test2) < 20) return kTRUE;

    return kFALSE;
}

void swap(int& token1,int& token2)
{
    Int_t help=token1;

    token1=token2;
    token2=help;
    
}
