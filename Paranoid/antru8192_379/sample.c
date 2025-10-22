#include "sample.h"
#include <stdio.h>
#include <string.h>
#include "crypto_hash_sha3256.h"
#include <stdbool.h>



void sample_fixed_type_unique(poly *r, const unsigned char u[SAMPLE_FT_BYTES_UNIQUE],int d, bool plusone)
{

  /*
   The function either sample f from T(d+1, d) or g from T(d, d).
   Input: - u: random bytes used to sample f,g.
          - d: the number of 1/-1 to be sampled.
          - pluseone: if True generate an element from T(d+1, d) otherwise from T(d, d).

  */

  int32_t s[UNIQUE-2];
  int i;

//   // Use 30 bits of u per word
  for (i = 0; i < (UNIQUE-2)/4; i++)
  {
   
    s[4*i+0] =                              (u[15*i+ 0] << 2) + (u[15*i+ 1] << 10) + (u[15*i+ 2] << 18) + ((uint32_t) u[15*i+ 3] << 26);
    s[4*i+1] = ((u[15*i+ 3] & 0xc0) >> 4) + (u[15*i+ 4] << 4) + (u[15*i+ 5] << 12) + (u[15*i+ 6] << 20) + ((uint32_t) u[15*i+ 7] << 28);
    s[4*i+2] = ((u[15*i+ 7] & 0xf0) >> 2) + (u[15*i+ 8] << 6) + (u[15*i+ 9] << 14) + (u[15*i+10] << 22) + ((uint32_t) u[15*i+11] << 30);
    s[4*i+3] =  (u[15*i+11] & 0xfc)       + (u[15*i+12] << 8) + (u[15*i+13] << 16) + ((uint32_t) u[15*i+14] << 24);
  }
   
  // int dif = (UNIQUE-2)-((UNIQUE-2)/4)*4;
  // printf("dif %d \n", dif);

  // two coefficients remained.

  s[4*i+0] =  (u[15*i+ 0] << 2) + (u[15*i+ 1] << 10) + (u[15*i+ 2] << 18) + ((uint32_t) u[15*i+ 3] << 26);
  s[4*i+1] = ((u[15*i+ 3] & 0xc0) >> 4) + (u[15*i+ 4] << 4) + (u[15*i+ 5] << 12) + (u[15*i+ 6] << 20) + ((uint32_t) u[15*i+ 7] << 28);


  for (i = 0; i<d; i++) {s[i] |=  1;}

  for (i = d; i<2*d; i++) {s[i] |=  2;}
 
  crypto_sort_int32(s,UNIQUE-2);
  
  r->coeffs[0] = plusone;
  for(i=1; i<UNIQUE_POLY; i++)
    r->coeffs[i] = ((uint16_t) (s[i-1] & 3));
  
  r->coeffs[UNIQUE_POLY] = 0;

  for(i=UNIQUE_POLY+1; i<UNIQUE; i++)
    r->coeffs[i] = ((uint16_t) (s[i-2] & 3));

}


void sample_r(poly *r, const unsigned char *op1, const unsigned char * op2, const int size1, const int size2 ){

  /*
    Input: - op1, op2: first and second operator to be give the  hash.
           - size1 and size2 are the sizes of the two arrays to be hashed respectively.
  */

  unsigned char r_seed[LENGTH_OF_HASH*2];

  sha3_512(r_seed, op1, size1);
  sha3_512(r_seed+LENGTH_OF_HASH, op2, size2);
  // generate uniformbytes of NTRU_SAMPLE_FT_BYTES by hashing the r_seed
  int filled=0;
  unsigned char uniformbytes[SAMPLE_FT_BYTES];
  sha3_512(r_seed, r_seed, LENGTH_OF_HASH*2);
  while(filled<SAMPLE_FT_BYTES)
  {    
    int rem=SAMPLE_FT_BYTES-filled;
    if(rem>=LENGTH_OF_HASH){
      memcpy(uniformbytes+filled, r_seed, LENGTH_OF_HASH);
    }
    else{
      memcpy(uniformbytes+filled, r_seed, rem);
    }
    filled+=LENGTH_OF_HASH;
    sha3_512(r_seed, r_seed, LENGTH_OF_HASH);
  }
  sample_fixed_type_unique(r, uniformbytes, d_f, false); //dr=df
}


