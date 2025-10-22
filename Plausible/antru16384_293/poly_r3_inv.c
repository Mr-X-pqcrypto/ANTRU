/* Based on supercop-20200702/crypto_core/invhrss701/simpler/core.c */

/*
Inversion in r3 for the dihedral group ring.
*/

#include "poly.h"
#include <stdio.h>
#include "helper.h"
#include <stdbool.h>
static inline uint8_t mod3(uint8_t a) /* a between 0 and 9 */
{
  int16_t t, c;
  a = (a >> 2) + (a & 3); /* between 0 and 4 */
  t = a - 3;
  c = t >> 5;
  return (uint8_t) (t^(c&(a^t)));
}



static uint16_t MOD3(uint16_t a) /* mod for larger input*/
{
  uint16_t r;
  int16_t t, c;

  r = (a >> 8) + (a & 0xff); // r mod 255 == a mod 255
  r = (r >> 4) + (r & 0xf); // r' mod 15 == r mod 15
  r = (r >> 2) + (r & 0x3); // r' mod 3 == r mod 3
  r = (r >> 2) + (r & 0x3); // r' mod 3 == r mod 3

  t = r - 3;
  c = t >> 15;

  return (c&r) ^ (~c&t);
}



void get_minus_S3(poly *u){
  /*
     Input:  a polynomial with coefficients in {0,1,2}
     Output: The polynomial with -{the coefficients in place}
  */
  for(int i=0;i<N;i++){
    u->coeffs[i] = mod3(2*u->coeffs[i]); //maps 1 to 2, 2 to 1 and 0 to 0
  }
}

/* return -1 if x<0 and y<0; otherwise return 0 */
static inline int16_t both_negative_mask(int16_t x,int16_t y)
{
  return (x & y) >> 15;
}

int poly_r3_inv(poly *r, const poly *a)
{
  /*
  The function computes the inverse in r3.
  Input: - a: an ivertible element in r3.
  Ouput: - r: the inverse of a in r3.
  Important note the input should be represented as 0/1/2.
  */
  uint16_t f[N+1], g[N+1], v[N+1], w[N+1], a_extended[N+1];
  size_t i,loop;
  int16_t delta,sign,swap,t;

  for(i=0;i<UNIQUE_POLY; i++)
    a_extended[i] = a->coeffs[i];

  for(i=0;i<UNIQUE_POLY-1; i++)
    a_extended[UNIQUE_POLY+i] = a->coeffs[UNIQUE_POLY-i-1];
  
  // printf("a extended \n");
  // print_polynomial_array(12, a_extended);
  for (i = 0;i < N+1;++i) v[i] = 0;
  for (i = 0;i < N+1;++i) w[i] = 0;
  w[0] = 1;

  for (i = 0;i < N+1;++i) f[i] = 0;
  f[0] = 2; f[N] =1;

  for (i = 0;i < N;++i) g[N-1-i] = (a_extended[i] & 3);
  g[N] = 0;

  delta = 1;

  for (loop = 0;loop < 2*N-1;++loop) {
    for (i = N;i > 0;--i) v[i] = v[i-1];
    v[0] = 0;

    sign = mod3((uint8_t) (2 * g[0] * f[0]));
    swap = both_negative_mask(-delta,-(int16_t) g[0]);
    delta ^= swap & (delta ^ -delta);
    delta += 1;

    for (i = 0;i < N+1;++i) {
      t = swap&(f[i]^g[i]); f[i] ^= t; g[i] ^= t;
      t = swap&(v[i]^w[i]); v[i] ^= t; w[i] ^= t;
    }

    for (i = 0;i < N+1;++i) g[i] = mod3((uint8_t) (g[i]+sign*f[i]));
    for (i = 0;i < N+1;++i) w[i] = mod3((uint8_t) (w[i]+sign*v[i]));
    for (i = 0;i < N;++i) g[i] = g[i+1];
    g[N] = 0;
  }

  sign = f[0];
  for (i = 0;i < N;++i) r->coeffs[i] = mod3((uint8_t) (sign*v[N-1-i]));
  
  return delta;
}


int DN_poly_R3_inv(poly *r, const poly *a)
{
  /*
    The function computes the inverse of a symmetric element in the group ring of the dihedral group modulo 3.
    Input:  - a = a0+ya1 \in S (an invertible element). the length of a0 is UNIQUE_POLY and the total length of a in UNIQUE.
    Output: - r \in S (the inverse of a).  

    The function return 0 if the polynomial is invertible and -1 otherwise.
  */


  int ret = 1;
  poly x1, x2, x3,x4, x5, x6;
  poly *u=&x1, *v=&x2;
  poly *c=&x3, *v1=&x4;
  poly *uu1=&x5, *vv1=&x6;
  for(int i=0;i<UNIQUE_POLY;i++){
    u->coeffs[i]=a->coeffs[i];
  }
  for(int i=UNIQUE_POLY;i<UNIQUE;i++){
    v->coeffs[i-UNIQUE_POLY]=a->coeffs[i];
  }

  mul_sym_sym(uu1,u,u);
  mul_sym_sym(vv1,v,v);



  for(int i=0;i<UNIQUE_POLY;i++){
    c->coeffs[i]= MOD3(vv1->coeffs[i]+uu1->coeffs[i]);
  }

  poly temp ;
  poly *temp1= &temp;
  poly *c_inv = uu1;
  ret= poly_r3_inv(c_inv,c);

  poly *b = vv1;
  get_minus_S3(v);
  mul_sym_sym(b,v,c_inv);


  mul_sym_sym(v1,u,c_inv);
  for(int i=0;i<UNIQUE_POLY;i++){
    r->coeffs[i]=MOD3(v1->coeffs[i]);
  }  
  
  for(int i=UNIQUE_POLY;i<(UNIQUE);i++){
    r->coeffs[i]=MOD3(b->coeffs[i-UNIQUE_POLY]);
  }
 

  return ret;
}




void DN3_mul_sym_antisym(poly *r, const poly *a, const poly *b)
{

/* 
    Multiplying two elements from the dihedral group ring in R3. both the elements have entries in {0,1,2}.
    a = a0(x)+a1(x) \in S, b = b0(x)+yb1(x) \in S^-.
    The result of multiplication is stored in r

    r0(x) = a0x(x)b0(x) - a1(x)b1(x) //cong(a1(x)) = a1(x)
    r1(x) = a1(x)b0(x) + a0(x)b1(x) //cong(a0(x))  = a0(x)

*/



  poly x0,x1,x2,x3, x4,x5,x6;
  poly *a0 =&x0, *a1=&x1, *b0=&x2, *b1=&x3, *tmp1=&x4, *tmp2=&x5, *tmp3=&x6;
  int i;
  for(i=0;i<UNIQUE_POLY;i++)
    {
    a0->coeffs[i] = a->coeffs[i];
    b0->coeffs[i] = b->coeffs[i];

    a1->coeffs[i] = a->coeffs[UNIQUE_POLY+i];
    b1->coeffs[i] = b->coeffs[UNIQUE_POLY+i];
    }
    mul_sym_antisym(tmp1, a0,b0, true);
    for(int i=0; i<UNIQUE_POLY; i++)
    {
      tmp3->coeffs[i] = mod3(2*a1->coeffs[i]); //change
    }
    mul_sym_antisym(tmp2,tmp3,b1,true);

  for(i=0;i<UNIQUE_POLY;i++)
    {
      r->coeffs[i] = MOD3(tmp1->coeffs[i]+tmp2->coeffs[i]);
    }

      mul_sym_antisym(tmp1, a1,b0, true);
      mul_sym_antisym(tmp2, a0,b1, true);

    for(i=0;i<UNIQUE_POLY;i++)
    {
      r->coeffs[UNIQUE_POLY+i] = MOD3(tmp1->coeffs[i]+tmp2->coeffs[i]);
    }

}



void DN3_mul_sym_sym(poly *r, const poly *a, const poly *b)
{

/* 
    Multiplying two elements from the dihedral group ring in R3. both the elements have entries in {0,1,2}.
    a = a0(x)+a1(x) \in S, b = b0(x)+yb1(x) \in S^-.
    The result of multiplication is stored in r

    r0(x) = a0x(x)b0(x) - a1(x)b1(x) //cong(a1(x)) = a1(x)
    r1(x) = a1(x)b0(x) + a0(x)b1(x) //cong(a0(x))  = a0(x)

*/
  poly x0,x1,x2,x3, x4,x5,x6;
  poly *a0 =&x0, *a1=&x1, *b0=&x2, *b1=&x3, *tmp1=&x4, *tmp2=&x5, *tmp3=&x6;
  int i;
  // int UNIQUE_POLYt = 6;
  for(i=0;i<UNIQUE_POLY;i++)
  {
    a0->coeffs[i] = a->coeffs[i];
    b0->coeffs[i] = b->coeffs[i];

    a1->coeffs[i] = a->coeffs[UNIQUE_POLY+i];
    b1->coeffs[i] = b->coeffs[UNIQUE_POLY+i];
  }
    mul_sym_sym(tmp1, a0,b0);
    for(int i=0; i<UNIQUE_POLY; i++)
    {
      tmp3->coeffs[i] = mod3(2*a1->coeffs[i]); //change
    }
    mul_sym_sym(tmp2,tmp3,b1);

    for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[i] = MOD3(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }

      mul_sym_sym(tmp1, a1,b0);
      mul_sym_sym(tmp2,a0,b1);

     for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[UNIQUE_POLY+i] = MOD3(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }
 
}



void DN3_mul_antisym_sym(poly *r, const poly *a, const poly *b)
{

/* 
    Multiplying two elements from the dihedral group ring in R3. both the elements have entries in {0,1,2}.
    a = a0(x)+a1(x) \in S, b = b0(x)+yb1(x) \in S^-.
    The result of multiplication is stored in r

    r0(x) = a0x(x)b0(x) - a1(x)b1(x) //cong(a1(x)) = a1(x)
    r1(x) = a1(x)b0(x) + a0(x)b1(x) //cong(a0(x))  = a0(x)

*/


  poly x0,x1,x2,x3, x4,x5,x6;
  poly *a0 =&x0, *a1=&x1, *b0=&x2, *b1=&x3, *tmp1=&x4, *tmp2=&x5, *tmp3=&x6;
  int i;
  // int UNIQUE_POLYt = 6;
  for(i=0;i<UNIQUE_POLY;i++)
  {
    a0->coeffs[i] = a->coeffs[i];
    b0->coeffs[i] = b->coeffs[i];

    a1->coeffs[i] = a->coeffs[UNIQUE_POLY+i];
    b1->coeffs[i] = b->coeffs[UNIQUE_POLY+i];
  }
    mul_antisym_sym(tmp1, a0,b0,true);
    mul_antisym_sym(tmp2,a1,b1,true); // conj(a1) = -a1 but we have y^=-1 so we keep a1 as it is.

    for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[i] = MOD3(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }

      mul_antisym_sym(tmp1, a1,b0,true);

      for(int i=0; i<UNIQUE_POLY; i++)
      {
        tmp2->coeffs[i] = (3-a0->coeffs[i]); //conjugate for anti-symmetric.
      }

      mul_antisym_sym(tmp2,tmp2,b1,true);

     for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[UNIQUE_POLY+i] = MOD3(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }


      
 
}