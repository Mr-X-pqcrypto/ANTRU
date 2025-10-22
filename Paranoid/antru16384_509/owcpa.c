#include "owcpa.h"
#include "poly.h"
#include "sample.h"
#include <string.h>
#include "rng.h"





static inline uint8_t mod3(uint8_t a) /* a between 0 and 9 */
{
  int16_t t, c;
  a = (a >> 2) + (a & 3); /* between 0 and 4 */
  t = a - 3;
  c = t >> 5;
  return (uint8_t) (t^(c&(a^t)));
}



int owcpa_keypair(unsigned char *pk,
                   unsigned char *sk,
                   unsigned char seed[SAMPLE_F1GF2_BYTES])
{


  int loop=0;
  unsigned char updated_seed[SAMPLE_FT_BYTES];

  int i, ret1=-1, ret2=-1;

  poly x1, x2, x3, x4, x5, x6, x7, x8, x9;

  poly *f1 = &x1, *f2 = &x2, *g = &x3, *inv_f1_mod3=&x4;
  poly *inv_f2_mod3 = &x5, *inv_f1_modq = &x6,  *inv_f2_modq = &x7,  *tmp = &x8, *publickey = &x9;
  
  

  while(1)
  {
  
  sample_fixed_type_unique(f1,seed,d_f_e,true);
  ret1 = DN_poly_R3_inv(inv_f1_mod3, f1);
  poly_S3_tobytes(sk, f1);
  poly_S3_tobytes(sk+PACK_TRINARY_BYTES, inv_f1_mod3);
  poly_Z3_to_Zq(f1);
  ret2 = DN_poly_Rq_inv(inv_f1_modq, f1);
  
  if (ret1 ==0 && ret2==0)  //break if sampled f1 that is invertible mod p and q.
     
  { 
    break;
  }
  loop++;
  randombytes(updated_seed, SAMPLE_FT_BYTES);
  memcpy(seed, updated_seed, SAMPLE_FT_BYTES);
  }
  
  
  sample_fixed_type_unique(g, seed+SAMPLE_FT_BYTES, d_g_e,false);
  
  while(1)
  {
  
  sample_fixed_type_unique(f2,seed+2*SAMPLE_FT_BYTES,d_f_e,true);
  ret1 = DN_poly_R3_inv(inv_f2_mod3, f2);
  poly_S3_tobytes(sk+PACK_TRINARY_BYTES*2, f2);
  poly_S3_tobytes(sk+PACK_TRINARY_BYTES*3, inv_f2_mod3);
  poly_Z3_to_Zq(f2);
  ret2 = DN_poly_Rq_inv(inv_f2_modq, f2);
  if (ret1 ==0 && ret2==0)  //break if sampled f2 that is invertible mod p and q.
     break;

  loop++;
  randombytes(updated_seed, SAMPLE_FT_BYTES);
  memcpy(seed+2*SAMPLE_FT_BYTES, updated_seed, SAMPLE_FT_BYTES);
  }
  
  poly_Z3_to_Zq(g);
  DN_mul_sym_antisym(publickey, inv_f1_modq, g); //f1^{-1}*g mod q.
  

  DN_mul_antisym_sym(publickey, publickey, inv_f2_modq); //f1^{-1}*g*f2^{-1} mod q.

  for (int i=0;i<UNIQUE;i++)
    tmp->coeffs[i] = publickey->coeffs[i];

  poly_Sq_tobytes(pk, publickey);
  return loop;
  

  
}



void owcpa_enc(unsigned char *c,
               const poly *r1,
               const poly *r2,
               poly *m,
               const poly *h)

    {
  
     poly s;
    
    
     DN_mul_sym_antisym(&s, r1, h); //symmetric*anti-symmetric--->anti-symmetric.
     DN_mul_antisym_sym(&s, &s, r2); //anti-symmetric*symmetric--->anti-symetric.
     
     for(int i=0;i<UNIQUE;i++)
         s.coeffs[i] = MODQ(3*s.coeffs[i]); //3*r1*h*r2
    
    // for (int i=0;i<UNIQUE;i++)
    //    mask.coeffs[i] = 0;     

     for (int i=0;i<UNIQUE;i++)
          m->coeffs[i] = mod3(m->coeffs[i]);

     poly_Z3_to_Zq(m);
     poly cipher;
     for(int i=0;i<UNIQUE;i++)
      cipher.coeffs[i] = MODQ(s.coeffs[i]+m->coeffs[i]);
    
    poly_Sq_tobytes(c, &cipher);
    
    }



int owcpa_dec(poly *m,
              const unsigned char *ciphertext,
              const poly *f1,
              const poly *f2,
              const poly *f1_inv,
              const poly *f2_inv)
{


poly x1, x2;
poly *c=&x1, *s=&x2;

poly_Sq_frombytes(c, ciphertext);

DN_mul_sym_antisym(m, f1,c); //f1*c mod q
DN_mul_antisym_sym(m, m ,f2); //f1*c*f2 mod q


poly_centerlifting(m);
poly_mod_3(m); //this step f1*mprime*f2 mod p.
DN3_mul_sym_antisym(m, f1_inv, m); //multiply f1^{-1} * m mod p.
DN3_mul_antisym_sym(m, m, f2_inv); //m_prime.
poly_Z3_to_Zq(m); //m_prime lifted 

for(int i=0;i<UNIQUE;i++)
{
  s->coeffs[i] = MODQ(c->coeffs[i]-m->coeffs[i]);
 
}

poly_trinary_Zq_to_Z3(m);
return 0;
}
