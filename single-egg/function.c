#include "rw.h"
#include "prototypes.h"

int func(double t, const double y[], double f[],
	 void *params){
  (void)(t); // avoid unused parameter warning
  double *mu = params;
  
  f[0] = y[1];
  f[1] = -(mu[2]/mu[0])*y[1] - (mu[3]/mu[1])*sin(y[0]);
  return GSL_SUCCESS;
}

int jac(double t, const double y[], double *dfdy,
     double dfdt[], void *params){
  (void)(t); // avoid unused parameter warning 
  double *mu = params;
  gsl_matrix_view dfdy_mat
    = gsl_matrix_view_array (dfdy, 2, 2);
  gsl_matrix * m = &dfdy_mat.matrix;

  gsl_matrix_set(m, 0, 0,                       0.0);
  gsl_matrix_set(m, 0, 1,                       1.0);
  gsl_matrix_set(m, 1, 0,  -(mu[3]/mu[1])*cos(y[0]));
  gsl_matrix_set(m, 1, 1,              -mu[2]/mu[0]);
  dfdt[0] = 0.0;
  dfdt[1] = 0.0;
  return GSL_SUCCESS;
}
