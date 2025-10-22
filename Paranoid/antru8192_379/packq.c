#include "poly.h"
#include<stdio.h>
#include "poly.h"


void poly_Sq_tobytes(unsigned char *r, const poly *tmp)
{
  /*
    Input: -a: a polynomial each coefficient needs 13 bits to be stored, the input has already computed modulo q.
  */

  int i,j;
  uint16_t t[8];
  poly x1;
  poly *a=&x1;
  
  
  /* Delete the the zeros at postions 0, UNIQUE_POLY, then pack the sequence.*/
  for(int i=1;i<UNIQUE_POLY;i++)
  { 
    a->coeffs[i-1] = tmp->coeffs[i];
    a->coeffs[UNIQUE_POLY-2+i] = tmp->coeffs[UNIQUE_POLY+i];
  }

  for(i=0;i<PACK_DEG/8;i++)
  {
    for(j=0;j<8;j++)
      t[j] = (a->coeffs[8*i+j]);
    
    r[13 * i + 0] = (unsigned char) ( t[0]        & 0xff);
    r[13 * i + 1] = (unsigned char) ((t[0] >>  8) | ((t[1] & 0x07) << 5));
    r[13 * i + 2] = (unsigned char) ((t[1] >>  3) & 0xff);
    r[13 * i + 3] = (unsigned char) ((t[1] >> 11) | ((t[2] & 0x3f) << 2));
    r[13 * i + 4] = (unsigned char) ((t[2] >>  6) | ((t[3] & 0x01) << 7));
    r[13 * i + 5] = (unsigned char) ((t[3] >>  1) & 0xff);
    r[13 * i + 6] = (unsigned char) ((t[3] >>  9) | ((t[4] & 0x0f) << 4));
    r[13 * i + 7] = (unsigned char) ((t[4] >>  4) & 0xff);
    r[13 * i + 8] = (unsigned char) ((t[4] >> 12) | ((t[5] & 0x7f) << 1));
    r[13 * i + 9] = (unsigned char) ((t[5] >>  7) | ((t[6] & 0x03) << 6));
    r[13 * i + 10] = (unsigned char) ((t[6] >>  2) & 0xff);
    r[13 * i + 11] = (unsigned char) ((t[6] >> 10) | ((t[7] & 0x1f) << 3));
    r[13 * i + 12] = (unsigned char) ((t[7] >>  5));
  }
  

  j= PACK_DEG-8*i;
  // printf("more coefficients to be packed: %d", j);
  for(j=0;j<PACK_DEG-8*i;j++)
    t[j] = (a->coeffs[8*i+j]);
  for(; j<8; j++)
    t[j] = 0;

  switch(PACK_DEG - 8*(PACK_DEG/8))
  {
    case 1:
      r[13 * i + 0] = (unsigned char) ( t[0]        & 0xff);
      r[13 * i + 1] = (unsigned char) (t[0] >>  8) | ((t[1] & 0x07) << 5);
      break;
    case 4:
      r[13 * i + 0] = (unsigned char) ( t[0]        & 0xff);
      r[13 * i + 1] = (unsigned char) (t[0] >>  8) | ((t[1] & 0x07) << 5);
      r[13 * i + 2] = (unsigned char) (t[1] >>  3) & 0xff;
      r[13 * i + 3] = (unsigned char) (t[1] >> 11) | ((t[2] & 0x3f) << 2);
      r[13 * i + 4] = (unsigned char) (t[2] >>  6) | ((t[3] & 0x01) << 7);
      r[13 * i + 5] = (unsigned char) (t[3] >>  1) & 0xff;
      r[13 * i + 6] = (unsigned char) (t[3] >>  9) | ((t[4] & 0x0f) << 4);
      break;
    case 2:
     
      r[13 * i + 0] = (unsigned char) ( t[0]        & 0xff);
      r[13 * i + 1] = (unsigned char) (t[0] >>  8) | ((t[1] & 0x07) << 5);
      r[13 * i + 2] = (unsigned char) (t[1] >>  3) & 0xff;
      r[13 * i + 3] = (unsigned char) (t[1] >> 11) | ((t[2] & 0x3f) << 2);

      break;
  }
}

void poly_Sq_frombytes(poly *r1, const unsigned char *a)
{
  int i;
  poly x;
  poly *r = &x;

  for(i=0;i<PACK_DEG/8;i++)
  {
    r->coeffs[8*i+0] =  a[13*i+ 0]       | (((uint16_t)a[13*i+ 1] & 0x1f) << 8);
    r->coeffs[8*i+1] = (a[13*i+ 1] >> 5) | (((uint16_t)a[13*i+ 2]       ) << 3) | (((uint16_t)a[13*i+ 3] & 0x03) << 11);
    r->coeffs[8*i+2] = (a[13*i+ 3] >> 2) | (((uint16_t)a[13*i+ 4] & 0x7f) << 6);
    r->coeffs[8*i+3] = (a[13*i+ 4] >> 7) | (((uint16_t)a[13*i+ 5]       ) << 1) | (((uint16_t)a[13*i+ 6] & 0x0f) <<  9);
    r->coeffs[8*i+4] = (a[13*i+ 6] >> 4) | (((uint16_t)a[13*i+ 7]       ) << 4) | (((uint16_t)a[13*i+ 8] & 0x01) << 12);
    r->coeffs[8*i+5] = (a[13*i+ 8] >> 1) | (((uint16_t)a[13*i+ 9] & 0x3f) << 7);
    r->coeffs[8*i+6] = (a[13*i+ 9] >> 6) | (((uint16_t)a[13*i+10]       ) << 2) | (((uint16_t)a[13*i+11] & 0x07) << 10);
    r->coeffs[8*i+7] = (a[13*i+11] >> 3) | (((uint16_t)a[13*i+12]       ) << 5);
  }

  
  switch(PACK_DEG&0x07)
  {
   
    case 4:
      r->coeffs[8*i+0] =  a[13*i+ 0]       | (((uint16_t)a[13*i+ 1] & 0x1f) << 8);
      r->coeffs[8*i+1] = (a[13*i+ 1] >> 5) | (((uint16_t)a[13*i+ 2]       ) << 3) | (((uint16_t)a[13*i+ 3] & 0x03) << 11);
      r->coeffs[8*i+2] = (a[13*i+ 3] >> 2) | (((uint16_t)a[13*i+ 4] & 0x7f) << 6);
      r->coeffs[8*i+3] = (a[13*i+ 4] >> 7) | (((uint16_t)a[13*i+ 5]       ) << 1) | (((uint16_t)a[13*i+ 6] & 0x0f) <<  9);
      break;
    case 2:
      // printf("case 2 ");
      r->coeffs[8*i+0] =  a[13*i+ 0]       | (((uint16_t)a[13*i+ 1] & 0x1f) << 8);
      r->coeffs[8*i+1] = (a[13*i+ 1] >> 5) | (((uint16_t)a[13*i+ 2]       ) << 3) | (((uint16_t)a[13*i+ 3] & 0x03) << 11);
      break;
  }

  //ADD 0 at the position 0 and UNIQUE_POLY (UNPACK anti-symmetric elements)
  r1->coeffs[0]=0;
  r1->coeffs[UNIQUE_POLY]=0;

  for(i=1;i<UNIQUE_POLY;i++)
    {
      r1->coeffs[i] = r->coeffs[i-1];
      r1->coeffs[UNIQUE_POLY+i] = r->coeffs[UNIQUE_POLY+i-2];
    }
}

