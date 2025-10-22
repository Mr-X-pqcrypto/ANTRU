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

  for(i=0;i<PACK_DEG/4;i++)
  {
    for(j=0;j<4;j++)
      t[j] = (a->coeffs[4*i+j]);
    
    r[7 * i + 0] = (unsigned char) ( t[0]        & 0xff);
    r[7 * i + 1] = (unsigned char) ((t[0] >>  8) | ((t[1] & 0x03) << 6));
    r[7 * i + 2] = (unsigned char) ((t[1] >>  2) & 0xff);
    r[7 * i + 3] = (unsigned char) ((t[1] >> 10) | ((t[2] & 0x0f) << 4));
    r[7 * i + 4] = (unsigned char) ((t[2] >>  4) & 0xff );
    r[7 * i + 5] = (unsigned char) ((t[2] >>  12) | ((t[3] & 0x3f)<<2));
    r[7 * i + 6] = (unsigned char) ((t[3] >>  6) ) ;

  }
  

  j= PACK_DEG-4*i;
}

void poly_Sq_frombytes(poly *r1, const unsigned char *a)
{
  int i;
  poly x;
  poly *r = &x;

  for(i=0;i<PACK_DEG/4;i++)
  {
    r->coeffs[4*i+0] =  a[7*i+ 0]       | (((uint16_t)a[7*i+ 1] & 0x3f) << 8);
    r->coeffs[4*i+1] = (a[7*i+ 1] >> 6) | (((uint16_t)a[7*i+ 2]       ) << 2) | (((uint16_t)a[7*i+ 3] & 0x0f) << 10);
    r->coeffs[4*i+2] = (a[7*i+ 3] >> 4) | (((uint16_t)a[7*i+ 4] ) << 4)| (((uint16_t)a[7*i+ 5] & 0x03 ) << 12);
    r->coeffs[4*i+3] = (a[7*i+ 5] >> 2) | (((uint16_t)a[7*i+ 6] ) <<6) ;
  }

  
  //ADD 0 at the position 0 and UNIQUE_POLY (UNPACK anti-symmetric elements)
  r1->coeffs[0]=0;
  r1->coeffs[UNIQUE_POLY]=0;

  for(i=1;i<UNIQUE_POLY;i++)
    {
      r1->coeffs[i] = r->coeffs[i-1];
      r1->coeffs[UNIQUE_POLY+i] = r->coeffs[UNIQUE_POLY+i-2];
    }
  // r->coeffs[NTRU_N-1] = 0;
}
