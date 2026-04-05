#include "rw.h"
#include "prototypes.h"

int func(double t, const double y[], double f[],
	 void *params){
  (void)(t); // avoid unused parameter warning
  double *mu = params;
  double m1=mu[0], eru1=mu[1], m2=mu[2], eru2=mu[3], gg=mu[4];
  double AA, BB, CC, DD, EE;
  AA = m2*eru2*(y[3]*y[3])*sin(y[0]-y[2]);
  BB = (m1+m2)*gg*sin(y[0]);
  CC = -eru1*(y[1]*y[1])*sin(y[0]-y[2]);
  DD = gg*sin(y[2]);
  EE = m2*(CC+DD)*cos(y[0]-y[2]) - (AA+BB);
  EE /= m1+m2*(sin(y[0]-y[2])*sin(y[0]-y[2]));

  f[0] = y[1];
  f[1] = (1.0/eru1)*EE;
  f[2] = y[3];
  f[3] = -(1.0/eru2)*(EE*cos(y[0]-y[2])+CC+DD);
  return GSL_SUCCESS;
}

int jac(double t, const double y[], double *dfdy,
     double dfdt[], void *params){
  (void)(t); // avoid unused parameter warning 
  double *mu = params;
  double m1=mu[0], eru1=mu[1], m2=mu[2], eru2=mu[3], gg=mu[4];
  
  gsl_matrix_view dfdy_mat
    = gsl_matrix_view_array (dfdy, 4, 4);
  gsl_matrix * m = NULL;
  
  return GSL_SUCCESS;
}
