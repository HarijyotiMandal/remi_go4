#ifndef ODESOLVER_H
#define ODESOLVER_H

#include <stdio.h>
#include <gsl/gsl_errno.h>
#include <gsl/gsl_odeiv2.h>
#include <math.h>
#include <iostream>
#include <iomanip>
     
     
    
int func (double t, const double y[], double f[], void* params);

void solver (double r0[3][3], double v0[3][3], double Q[3], double m[3], double E, double t_start, double t_end, double precision);

int main (void);



#endif //ODESOLVER_H
