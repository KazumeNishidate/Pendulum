void egg_disp(double theta, void *params);

int func(double t, const double y[], double f[], void *params);
int jac(double t, const double y[], double *dfdy,
	double dfdt[], void *params);
