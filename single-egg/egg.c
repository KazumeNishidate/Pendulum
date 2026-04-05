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
#define SCALE  2.5

void egg_disp(double theta, void *params){
  static int cnt=0, win;
  int c_r, c_g, c_b;
  double rx, ry;
  double *mu = params;
  
  if(cnt==0){
    gsetinitialbgcolor("white") ;
    win=gopen(X_MAX,Y_MAX);
    layer(win, 0, 1);
  }
  
  gclr(win); 
  newcolor(win, "Black");

  rx = mu[1]*SCALE*sin(theta)+XSHIFT;
  ry =-mu[1]*SCALE*cos(theta)+YSHIFT;
  newlinewidth(win ,10);
  newcolor(win, "Gray");

  drawline(win, XSHIFT, YSHIFT, rx, ry);

  makecolor(MYCOLOR, 0, 100, 0, &c_r,&c_g,&c_b);
  newrgbcolor(win,c_r,c_g,c_b);
  fillcirc(win, rx, ry, 30, 30);

  copylayer(win, 1, 0);
  cnt++;  
}
