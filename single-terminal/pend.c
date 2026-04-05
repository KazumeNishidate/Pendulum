#include <stdio.h>
#include <gsl/gsl_errno.h>
#include <gsl/gsl_matrix.h>
#include <gsl/gsl_odeiv2.h>
#include <math.h>
#define PI 3.14159265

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

int main (void) {
  double mu[4] ={0.1, 10, 0.0, 9.8};
  
  gsl_odeiv2_system sys ={func, jac, 2, &mu};
  gsl_odeiv2_driver *d =
    gsl_odeiv2_driver_alloc_y_new(&sys,
				  gsl_odeiv2_step_rk8pd,
                                  1e-8, 1e-8, 0.0);
  int i;
  double t = 0.0, t1 = 10.0; // final time t1 (s)
  double y[2] = { 0.0, 0.01 };
  double vv, ke, pot;

  for (i = 1; i <= 1000; i++) {
    double ti = i * t1 / 1000.0;
    int status = gsl_odeiv2_driver_apply(d, &t, ti, y);
    if (status != GSL_SUCCESS) {
      printf ("error, return value=%d\n", status);
      break;
    }
    vv = mu[1]*y[1];
    ke = mu[0]*vv*vv/2.0;
    pot = mu[0]*mu[3]*mu[1]*(1.0-cos(y[0]));
    printf ("%.5e %.5e %.5e \n", t,ke,pot);
  }
  gsl_odeiv2_driver_free (d);
  return 0;
}
