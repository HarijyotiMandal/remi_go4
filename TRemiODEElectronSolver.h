#ifndef ODEELECTRONSOLVER_H
#define ODEELECTRONSOLVER_H

#include <stdio.h>
#include <gsl/gsl_errno.h>
#include <gsl/gsl_odeiv2.h>
#include <math.h>
#include <iostream>
#include <iomanip>
     
     
    
int ElectronODE (double t, const double y[], double f[], void* params);

void ElectronSolver (double r0[], double v0[],const double& t_start, const double& t_end, const double& precision, gsl_odeiv2_system& sys);




#endif //ODEELECTRONSOLVER_H