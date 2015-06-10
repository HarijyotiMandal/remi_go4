#include "TRemiODEElectronSolver.h"


     using namespace std;
     
     int ElectronODE (double t, const double y[], double f[],
           void* params)
     {
       double m; double Q; double Ez; double B[3]; double L;
       
       Q = *((double *)params+0);
       m = *((double *)params+1);
       Ez= *((double *)params+2);
              
       for(int i = 0;i<3;i++)
       {
	B[i]=*((double *)params+3+i);
       }
       L = *((double *)params+6);
       
	 for(int j = 0; j<3; j++)
	 {
	   f[j] = y[3 + j]; //define dr_x_i/dt = v_i etc.
	 }
       
       f[3] = 1./m* Q * ( y[4]*B[2]*(1-0.1*y[2]/L)  -y[5]*B[1] );
       f[4] = 1./m* Q * ( y[5]*B[0]-y[3]*B[2]*(1-0.1*y[2]/L));
   //    f[5] = 1./m* Q * ( y[3]*B[1]-y[4]*B[0] + Ez );
       if(y[2]<L)
       {
	 f[5] = 1./m* Q * ( y[3]*B[1]-y[4]*B[0] + Ez );
       }
       else{
	 f[5] = 1./m* Q * ( y[3]*B[1]-y[4]*B[0] );
       }
  
	return GSL_SUCCESS;
	
     }
     

     void ElectronSolver (double r0[], double v0[],const double& t_start, const double& t_end, const double& precision, gsl_odeiv2_system& sys)
     {
  /*     double mu[6];
       mu[0]=Q;
       mu[1]=m;
       mu[2]=Ez;
       for( int i=0; i<3;i++)
       {
	  mu[i+3]=B[i];
       }
    */   
     //  gsl_odeiv2_system sys = {function, 0, 6, &mu};
     
       gsl_odeiv2_driver * d = 
       gsl_odeiv2_driver_alloc_y_new (&sys, gsl_odeiv2_step_rk8pd,
     				  precision, precision, precision);

       double t = t_start;
       double y[6];
       
	 for(int j=0; j<3; j++)
	 {
	    y[j]=r0[j];
	    y[3+j]=v0[j];
	 }
       
       
       
       for (int i = 0; i <1; i++)
         {
           int status = gsl_odeiv2_driver_apply (d, &t, t_end, y);
     
           if (status != GSL_SUCCESS)
	    {
	    //  printf ("error, return value=%d\n", status);
	    //  printf ("%.5e %.5e %.5e %.5e %.5e %.5e %.5e\n", t, y[0], y[1], y[2], y[3], y[4], y[5] );
	      break;
	    }
	//  printf ("%.5e %.5e %.5e %.5e %.5e %.5e %.5e\n", t, y[0], y[1], y[2], y[3], y[4], y[5] );
         }
	  for(int j=0; j<3; j++)
	  {
	    r0[j]=y[j];
	    v0[j]=y[3+j];
	  }
	
       gsl_odeiv2_driver_free (d);
     }
     