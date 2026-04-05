#include "rw.h"
#include "prototypes.h"
#define PIE 3.14159265

int main (void) {
  double mu[5] ={30, 100, 20, 100, 9.8};
       // m1(kg), eru1(m), m2(kg), eru2(m), g(m/s^2)
  
  gsl_odeiv2_system sys ={func, jac, 4, &mu};
  gsl_odeiv2_driver *d =
    gsl_odeiv2_driver_alloc_y_new(&sys,
				  gsl_odeiv2_step_rk8pd,
                                  1e-8, 1e-8, 0.0);
  int i;
  double t = 0.0, t1 = 10000.0;   // initial t and final t
               // initial set of th1, th1', th2, th2'
  //  double y[4] = {0.9*PIE/2.0, 0.0, PIE, 0.0};
  double y[4] = {PIE/2.0, 0.0, PIE/6.0, 0.0};
  double m1=mu[0], eru1=mu[1], m2=mu[2], eru2=mu[3], gg=mu[4];
  double vv, ke, pot;

  for (i = 1; i <= 20000; i++) {
    double ti = i * t1 / 10000.0;
    int status = gsl_odeiv2_driver_apply(d, &t, ti, y);
    if (status != GSL_SUCCESS) {
      printf ("error, return value=%d\n", status);
      break;
    }
    egg_disp(y[0], y[2], &mu);
    usleep(100000);
    ke =(1.0/2.0)*m1*eru1*eru1*y[1]*y[1]
      +(1.0/2.0)*m2*(eru1*eru1*y[1]*y[1] + eru2*eru2*y[3]*y[3]
		    + 2.0*eru1*eru2*y[1]*y[3]*cos(y[0]-y[2]));
    pot = m1*gg*eru1 + m2*gg*(eru1+eru2);
    pot += -m1*gg*eru1*cos(y[0]) - m2*eru2*gg*cos(y[2])
      -m2*eru1*gg*cos(y[0]);
    printf ("%.5e %.5e %.5e %.5e\n", t,ke,pot,ke+pot);
  }
  gsl_odeiv2_driver_free (d);
  return 0;
}

