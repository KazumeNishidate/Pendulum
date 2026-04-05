#include <eggx.h>
#include <stdio.h>
#include  <stdlib.h>
#include  <math.h>
#include  <string.h>
#include  <X11/Xlib.h>
#include  <X11/Xutil.h>
#include "rw.h"
#include "prototypes.h"
#define MYCOLOR IDL2_MAC_STYLE
#define X_MAX 800
#define Y_MAX 800
#define XSHIFT 400
#define YSHIFT 400
#define CLRDIV 200
#define SCALE  1.5

void egg_disp(double theta, double phi, void *params){
  static int cnt=0, win;
  int c_r, c_g, c_b;
  double rx, ry, rx2, ry2;
  double *mu = params;
  double m1=mu[0], eru1=mu[1], m2=mu[2], eru2=mu[3], gg=mu[4];
  
  if(cnt==0){
    gsetinitialbgcolor("white") ;
    win=gopen(X_MAX,Y_MAX);
    layer(win, 0, 1);
  }
  
  gclr(win); 
  newcolor(win, "Black");

  rx = eru1*SCALE*sin(theta)+XSHIFT;
  ry =-eru1*SCALE*cos(theta)+YSHIFT;
  newlinewidth(win ,2);
  newcolor(win, "Gray");

  drawline(win, XSHIFT, YSHIFT, rx, ry);

  makecolor(MYCOLOR, 0, 100, 0, &c_r,&c_g,&c_b);
  newrgbcolor(win,c_r,c_g,c_b);
  fillcirc(win, rx, ry, m1, m1);

  rx2 = eru2*SCALE*sin(phi)+rx;
  ry2 =-eru2*SCALE*cos(phi)+ry;
  newlinewidth(win ,2);
  newcolor(win, "Gray");

  drawline(win, rx, ry, rx2, ry2);
  makecolor(MYCOLOR, 0, 0, 100, &c_r,&c_g,&c_b);
  newrgbcolor(win,c_r,c_g,c_b);
  fillcirc(win, rx2, ry2, m2, m2);

  
  copylayer(win, 1, 0);
  cnt++;  
}
