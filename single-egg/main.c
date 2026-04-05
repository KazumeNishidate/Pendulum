#include "rw.h"
#include "prototypes.h"
#define PIE 3.14159265

int main (void) {
  double mu[4] ={1.0, 100, 0.00, 9.8};
  //  m (kg),  eru (m), k (N s/m), g (m/s^2)
  
  gsl_odeiv2_system sys ={func, jac, 2, &mu};
  gsl_odeiv2_driver *d =
    gsl_odeiv2_driver_alloc_y_new(&sys,
				  gsl_odeiv2_step_rk8pd,
                                  1e-8, 1e-8, 0.0);
  int i;
  double t = 0.0, t1 = 1000.0;   // initial t and final t
  double y[2] = {PIE/3.0, 0.0 };// initial theta, theta'

  double vv, ke, pot;

  for (i = 1; i <= 10000; i++) {
    double ti = i * t1 /10000.0;
    int status = gsl_odeiv2_driver_apply(d, &t, ti, y);
    if (status != GSL_SUCCESS) {
      printf ("error, return value=%d\n", status);
      break;
    }
    egg_disp(y[0], &mu);
    vv = mu[1]*y[1];        // eru*(d theta/dt)  :  velocity
    ke = mu[0]*vv*vv/2.0;   // kinetic energy
                                        
    pot =                   // pontential
      mu[0]*mu[3]*mu[1]*(1.0-cos(y[0]));
    printf ("%.5e %.5e %.5e %.5e\n", t,ke,pot,ke+pot);
  }
  gsl_odeiv2_driver_free (d);
  return 0;
}

