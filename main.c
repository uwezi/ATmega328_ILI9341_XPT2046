/*
 * 20170417_m328_XPT2046_soft.c
 *
 * Created: 2017-04-17 14:55:53
 * Author : uwezi
 */ 

#include <avr/io.h>
#include <util/delay.h>
#include <avr/pgmspace.h>
#include <stdio.h>
#include <stdbool.h>
#include <inttypes.h>
#include "ili9341.h"
#include "xpt2046.h"

void calibrate(void)
{
  uint8_t i;
  uint16_t calPoint[5][2];
  uint16_t mPoint[5][2];
  uint16_t xsize = ili9341_xsize();
  uint16_t ysize = ili9341_ysize();
  uint16_t xpos, ypos;
  double a=0, b=0, c=0, d=0, e=0;
  double X1=0, X2=0, X3=0;
  double Y1=0, Y2=0, Y3=0;
  double det;
  double dx1, dx2, dx3;
  double dy1, dy2, dy3;
  double x, ax, bx, Dx;
  double y, ay, by, Dy;
   
  calPoint[0][0] = 1 * xsize/8; calPoint[0][1] = 1 * ysize/8;
  calPoint[1][0] = 7 * xsize/8; calPoint[1][1] = 1 * ysize/8;
  calPoint[2][0] = 4 * xsize/8; calPoint[2][1] = 4 * ysize/8;
  calPoint[3][0] = 1 * xsize/8; calPoint[3][1] = 7 * ysize/8;
  calPoint[4][0] = 7 * xsize/8; calPoint[4][1] = 7 * ysize/8;

  ili9341_settextsize(2);
  
  for (i = 0; i < 5; i++)
  {
    ili9341_setcursor(0,200-40);
    printf("%6d %6d", calPoint[i][0], calPoint[i][1]);
    
//    ili9341_drawvline(calPoint[i][0], calPoint[i][1]-8, 16, ILI9341_COLOR_RED);
//    ili9341_drawhline(calPoint[i][0]-8, calPoint[i][1], 16, ILI9341_COLOR_YELLOW);

    ili9341_drawline(calPoint[i][0], calPoint[i][1]-8, calPoint[i][0], calPoint[i][1]+8, ILI9341_COLOR_RED);
    ili9341_drawline(calPoint[i][0]-8, calPoint[i][1], calPoint[i][0]+8, calPoint[i][1], ILI9341_COLOR_YELLOW);
    while (PIND & 0b01)
    {
      _delay_ms(100);
    }
    while ((PIND & 0b01) == 0)
    {
      xpt2046_nsample(&xpos, &ypos, 4);
      ili9341_setcursor(0,200-20);
      printf("%6d %6d", xpos, ypos);
      _delay_ms(100);
    }
    mPoint[i][0] = xpos;
    mPoint[i][1] = ypos;
    ili9341_drawline(calPoint[i][0], calPoint[i][1]-8, calPoint[i][0], calPoint[i][1]+8, ILI9341_COLOR_BLACK);
    ili9341_drawline(calPoint[i][0]-8, calPoint[i][1], calPoint[i][0]+8, calPoint[i][1], ILI9341_COLOR_BLACK);
  }

  ili9341_clear(ILI9341_COLOR_BLACK);

  for (i=0; i<5; i++)
  {

    ili9341_setcursor(0, 20*i);
    printf("%12d %12d", mPoint[i][0], mPoint[i][1]);

    a  += (double)mPoint[i][0] * mPoint[i][0];
    b  += (double)mPoint[i][1] * mPoint[i][1];
    c  += (double)mPoint[i][0] * mPoint[i][1];
    d  += (double)mPoint[i][0];
    e  += (double)mPoint[i][1];
    X1 += (double)mPoint[i][0] * calPoint[i][0];
    X2 += (double)mPoint[i][1] * calPoint[i][0];
    X3 += (double)calPoint[i][0];
    Y1 += (double)mPoint[i][0] * calPoint[i][1];
    Y2 += (double)mPoint[i][1] * calPoint[i][1];
    Y3 += (double)calPoint[i][1];
  }
  
    while (PIND & 0b01)
    {
      _delay_ms(100);
    }
  
  //ili9341_clear(ILI9341_COLOR_BLACK);
  //ili9341_setcursor(0, 0);
  //printf("%12ld %12ld", a, X1);
  //ili9341_setcursor(0, 20);
  //printf("%12ld %12ld", b, X2);
  //ili9341_setcursor(0, 40);
  //printf("%12ld %12ld", c, X3);
  //ili9341_setcursor(0, 60);
  //printf("%12ld %12ld", d, Y1);
  //ili9341_setcursor(0, 80);
  //printf("%12ld %12ld", e, Y2);
  //ili9341_setcursor(0, 100);
  //printf("%12d %12ld", 0, Y3);
  
  det = 5 * (a * b - c * c) + 2 * c * d * e - a * e * e - b * d * d;
  
  dx1 = 5 * (X1 * b - X2 * c) + e * (X2 * d - X1 * e) + X3 * (c * e - b * d);
  dx2 = 5 * (X2 * a - X1 * c) + d * (X1 * e - X2 * d) + X3 * (c * d - a * e);
  dx3 = X3 * (a * b - c * c) + X1 * (c * e - b * d) + X2 * (c * d - a * e);

  dy1 = 5 * (Y1 * b - Y2 * c) + e * (Y2 * d - Y1 * e) + Y3 * (c * e - b * d);
  dy2 = 5 * (Y2 * a - Y1 * c) + d * (Y1 * e - Y2 * d) + Y3 * (c * d - a * e);
  dy3 = Y3 * (a * b - c * c) + Y1 * (c * e - b * d) + Y2 * (c * d - a * e);

  ax = dx1/det;
  bx = dx2/det;
  Dx = dx3/det;

  ay = dy1/det;
  by = dy2/det;
  Dy = dy3/det;

  ili9341_setcursor(0, 130);
  printf("%f", det);


  ili9341_setcursor(0, 160);
  printf("%+5.3f %+5.3f %+5.3f", ax, bx, Dx);
  ili9341_setcursor(0, 180);
  printf("%+5.3f %+5.3f %+5.3f", ay, by, Dy);

  while (1)
  {
    while (PIND & 0b01)
    {
      _delay_ms(100);
    }
    while ((PIND & 0b01) == 0)
    {
      xpt2046_nsample(&xpos, &ypos, 4);
      x = ax*xpos + bx*ypos + Dx;
      y = ay*xpos + by*ypos + Dy;
      ili9341_drawpixel((uint16_t)x,(uint16_t)y,ILI9341_COLOR_RED);
    }
    ili9341_clear(ILI9341_COLOR_BLACK);
  }

  _delay_ms(3000);
}


int main(void)
{

  PORTD |= 1;  // pull-up on IRQ
  
  ili9341_init();//initial driver setup to drive ili9341
  
  xpt2046_init();

  ili9341_backlight(1);
  ili9341_clear(ILI9341_COLOR_BLACK);//fill screen with black colour
  ili9341_setRotation(1);//rotate screen
  _delay_ms(2);

  ili9341_settextcolor(ILI9341_COLOR_CYAN, ILI9341_COLOR_BLACK);
  ili9341_settextsize(4);

  while (1) 
  {
    calibrate();
    _delay_ms(1000);
  }
}

/*
    
    ili9341_setcursor(0,200-32);
    printf("%3d", PIND & 0b01);
    
    xpt2046_nsample(&xpos, &ypos, 4);
    ili9341_setcursor(0,200);
    printf("%6d %6d", xpos, ypos);
    _delay_ms(100);
    */