/* Based on supercop-20200702/crypto_core/invhrss701/simpler/core.c */

#include "poly.h"

/* return -1 if x<0 and y<0; otherwise return 0 */
static inline int16_t both_negative_mask(int16_t x,int16_t y)
{
  return (x & y) >> 15;
}

/* return -1 if x!=0; else return 0 */
static int int16_nonzero_mask(int16_t x)
{
  uint16_t u = x; /* 0, else 1...65535 */
  uint32_t v = u; /* 0, else 1...65535 */
  v = -v; /* 0, else 2^32-65535...2^32-1 */
  v >>= 31; /* 0, else 1 */
  return -v; /* 0, else -1 */
}



int poly_R2_inv_symm(poly *r, const poly *a)
{
 /*
  Don't forget to replace Nt by N.

  Input: - apolynomial a invertible in R2(length is UNIQUE_POLY), the polynomial is fully represented not half of it only.
 */

  uint16_t f[N+1], g[N+1], v[N+1], w[N+1], a_extended[N];


  size_t i, loop;
  int16_t delta,sign,swap,t;
  

  // Exted a to its full symmetric form.

  for (i=0;i<UNIQUE_POLY; i++)
      a_extended[i] = a->coeffs[i];
    
   for (i=0;i<UNIQUE_POLY-1; i++)
      a_extended[UNIQUE_POLY+i] = a->coeffs[UNIQUE_POLY-i-1];

  for (i = 0;i < N+1;++i) v[i] = 0;
  for (i = 0;i < N+1;++i) w[i] = 0;
  w[0] = 1;

  for (i = 0;i < N;++i) f[i] = 0;
  f[0]=1; f[N]=1;

  for (i = 0;i < N;++i) g[N-1-i] = (a_extended[i] & 1);
  g[N] = 0;
  
 

  delta = 1;

  for (loop = 0;loop < 2*N-1;++loop) {
    for (i = N;i > 0;--i) v[i] = v[i-1];
    v[0] = 0;

    sign = g[0] & f[0];
    swap = both_negative_mask(-delta,-(int16_t) g[0]);
    delta ^= swap & (delta ^ -delta);
    delta += 1;
    
    for (i = 0;i < N+1;++i) {
      t = swap&(f[i]^g[i]); f[i] ^= t; g[i] ^= t;
      t = swap&(v[i]^w[i]); v[i] ^= t; w[i] ^= t;
    }

    for (i = 0;i < N+1;++i) g[i] = g[i]^(sign&f[i]);

    for (i = 0;i < N+1;++i) w[i] = w[i]^(sign&v[i]);

    for (i = 0;i < N;++i) g[i] = g[i+1];
    g[N] = 0;
  }

 

  for (i = 0;i < N;++i) r->coeffs[i] = v[N-1-i];
  return int16_nonzero_mask(delta);
}









