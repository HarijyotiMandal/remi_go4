#include "TRemiODESolver.h"


     using namespace std;
     
     int func (double t, const double y[], double f[],
           void* params)
     {
       double m[3]; double Q[3]; double r[3]; double E;
       
       for(int i = 0;i<3;i++)
       {
	 m[i]=*((double *)params+i);
	 Q[i]=*((double *)params+3+i);
       }
       E = *((double *)params+6);
       
       for(int i = 0 ; i<3; i++)
       {
	 for(int j = 0; j<3; j++)
	 {
	   f[3*i+j] = y[9 + 3 * i + j]; //define dr_x_i/dt = v_x_i etc.
	 }
       }
 
       r[0] =  sqrt( (y[0]-y[3])*(y[0]-y[3]) + (y[1]-y[4])*(y[1]-y[4]) + (y[2]-y[5])*(y[2]-y[5]));    
       r[1] =  sqrt( (y[3]-y[6])*(y[3]-y[6]) + (y[4]-y[7])*(y[4]-y[7]) + (y[5]-y[8])*(y[5]-y[8]));
       r[2] =  sqrt( (y[6]-y[0])*(y[6]-y[0]) + (y[7]-y[1])*(y[7]-y[1]) + (y[8]-y[2])*(y[8]-y[2]));
	    
	//define dv_x_i/dt = 1/m_i * Q_i * ( Q_j * (r_x_i - r_x_j) / r_ij^3 + Q_k * (r_x_i - r_x_k) / r_ik^3 ) etc.
       f[9] = 1./m[0]* Q[0] * (  Q[1] * (y[0]-y[3]) / (r[0]*r[0]*r[0]) + Q[2] * (y[0]-y[6]) / (r[2]*r[2]*r[2]) );
       f[10] = 1./m[0]* Q[0] * (  Q[1] * (y[1]-y[4]) / (r[0]*r[0]*r[0]) + Q[2] * (y[1]-y[7]) / (r[2]*r[2]*r[2] ));
       f[11] = 1./m[0]* Q[0] * ( E + Q[1] * (y[2]-y[5]) / (r[0]*r[0]*r[0]) + Q[2] * (y[2]-y[8]) / (r[2]*r[2]*r[2]) );
       f[12] = 1./m[1] * Q[1] * (  Q[2] * (y[3]-y[6]) / (r[1]*r[1]*r[1]) + Q[0] * (y[3]-y[0]) / (r[0]*r[0]*r[0]) );
       f[13] = 1./m[1] * Q[1] * (  Q[2] * (y[4]-y[7]) / (r[1]*r[1]*r[1]) + Q[0] * (y[4]-y[1]) / (r[0]*r[0]*r[0]) );
       f[14] = 1./m[1] * Q[1] * ( E + Q[2] * (y[5]-y[8]) / (r[1]*r[1]*r[1]) + Q[0] * (y[5]-y[2]) / (r[0]*r[0]*r[0] ));
       f[15] = 1./m[2] * Q[2] * (  Q[0] * (y[6]-y[0]) / (r[2]*r[2]*r[2] )+ Q[1] * (y[6]-y[3]) / (r[1]*r[1]*r[1]) );
       f[16] = 1./m[2] * Q[2] * (  Q[0] * (y[7]-y[1]) / (r[2]*r[2]*r[2]) + Q[1] * (y[7]-y[4]) / (r[1]*r[1]*r[1]) );
       f[17] = 1./m[2] * Q[2] * ( E + Q[0] * (y[8]-y[2]) / (r[2]*r[2]*r[2])+ Q[1] * (y[8]-y[5]) / (r[1]*r[1]*r[1]) );
       
       return GSL_SUCCESS;
     }
     

     void solver (double r0[][3], double v0[][3], double Q[], double m[], double E, double t_start, double t_end, double precision)
     {
       double mu[7];
       for( int i=0; i<3;i++)
       {
	  mu[i]=m[i];
	  mu[i+3]=Q[i];
       }
       mu[6] = E;
       
       gsl_odeiv2_system sys = {func, 0, 18, &mu};
     
       gsl_odeiv2_driver * d = 
       gsl_odeiv2_driver_alloc_y_new (&sys, gsl_odeiv2_step_rk8pd,
     				  precision, precision, precision);

       double t = t_start;
       double y[18];
       for(int i=0; i<3;i++)
       {
	 for(int j=0; j<3; j++)
	 {
	    y[3*i+j]=r0[i][j];
	    y[3*i+j+9]=v0[i][j];
	 }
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
	for(int i=0; i<3;i++)
	{
	  for(int j=0; j<3; j++)
	  {
	    r0[i][j]=y[3*i+j];
	    v0[i][j]=y[3*i+j+9];
	  }
	}
       gsl_odeiv2_driver_free (d);
     }
     
int main (void)
     {
       double r0[3][3]; //r0[particle][coordinate]
       double v0[3][3]; 
       double Q[3]; 
       double m[3];

	for(int j=0; j<3; j++)
	{
	  r0[0][j]=0;
	  r0[1][j]=0;
	  r0[2][j]=1;
	}
	r0[1][0]=1.0;
	r0[1][1]=1.0;//put particle 1 and 2 along x-axis
        r0[0][0]=-1.0;
	r0[0][1]=-1.0;
	
      for(int i=0; i<3;i++)
      {
	m[i]=1;
	Q[i]=1;
	for(int j=0; j<3; j++)
	{
	  v0[i][j]=0;	//v0[particle][coordinate]
	}
      }
      Q[2]=10;
      Q[1]=10;
      Q[0] = 20;
	double E = 2;
	double t_start = 0.0;
	double t_end = 5.0;
	double energy = 0;
	double precision = 1e-6;
	energy = Q[0]*Q[1] / (sqrt((r0[0][0]-r0[1][0])*(r0[0][0]-r0[1][0]) + (r0[0][1]-r0[1][1])*(r0[0][1]-r0[1][1]) + (r0[0][2]-r0[1][2])*(r0[0][2]-r0[1][2]) ) ) + Q[0]*Q[2] / (sqrt((r0[0][0]-r0[2][0])*(r0[0][0]-r0[2][0]) + (r0[0][1]-r0[2][1])*(r0[0][1]-r0[2][1]) + (r0[0][2]-r0[2][2])*(r0[0][2]-r0[2][2]) ) ) + Q[1]*Q[2] / (sqrt((r0[1][0]-r0[2][0])*(r0[1][0]-r0[2][0]) + (r0[1][1]-r0[2][1])*(r0[1][1]-r0[2][1]) + (r0[1][2]-r0[2][2])*(r0[1][2]-r0[2][2]) ) ) + 0.5 * (m[0] * sqrt(v0[0][0]*v0[0][0] + v0[0][1]*v0[0][1] + v0[0][2]*v0[0][2]) + m[1] * sqrt(v0[1][0]*v0[1][0] + v0[1][1]*v0[1][1]+ v0[1][2]*v0[1][2]) + m[2] * sqrt(v0[2][0]*v0[2][0] + v0[2][1]*  v0[2][1]+ v0[2][2]*v0[2][2]) ) - ( Q[0] * E * r0[0][2] + Q[1] * E * r0[1][2] + Q[2] * E * r0[2][2] ) ;
	
	cout << "Total Energy at t=0 " << energy << endl; 
	solver(r0, v0, Q, m, E, t_start, t_end, precision);
       //position and velocity at t=t_end is in r0[3][3] and v0[3][3]
	  
	  cout<<r0[0][0]<<"  "<<r0[0][1]<<"  "<<r0[0][2]<<"  "<<r0[1][0]<<"  "<<r0[1][1]<<"  "<<r0[1][2]<<endl;
	  cout<<v0[0][0]<<"  "<<v0[0][1]<<"  "<<v0[0][2]<<"  "<<v0[1][0]<<"  "<<v0[1][1]<<"  "<<v0[1][2]<<endl;
	energy = Q[0]*Q[1] / (sqrt((r0[0][0]-r0[1][0])*(r0[0][0]-r0[1][0]) + (r0[0][1]-r0[1][1])*(r0[0][1]-r0[1][1]) + (r0[0][2]-r0[1][2])*(r0[0][2]-r0[1][2]) ) ) + Q[0]*Q[2] / (sqrt((r0[0][0]-r0[2][0])*(r0[0][0]-r0[2][0]) + (r0[0][1]-r0[2][1])*(r0[0][1]-r0[2][1]) + (r0[0][2]-r0[2][2])*(r0[0][2]-r0[2][2]) ) ) + Q[1]*Q[2] / (sqrt((r0[1][0]-r0[2][0])*(r0[1][0]-r0[2][0]) + (r0[1][1]-r0[2][1])*(r0[1][1]-r0[2][1]) + (r0[1][2]-r0[2][2])*(r0[1][2]-r0[2][2]) ) ) + 0.5 * (m[0] * (v0[0][0]*v0[0][0] + v0[0][1]*v0[0][1] + v0[0][2]*v0[0][2]) + m[1] * (v0[1][0]*v0[1][0] + v0[1][1]*v0[1][1]+ v0[1][2]*v0[1][2]) + m[2] * (v0[2][0]*v0[2][0] + v0[2][1]*  v0[2][1]+ v0[2][2]*v0[2][2]) ) - ( Q[0] * E * r0[0][2] + Q[1] * E * r0[1][2] + Q[2] * E * r0[2][2] ) ;
	cout << "Total Energy at t=T " << energy << endl;
       return 0;
     }