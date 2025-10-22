#include "kem.h"
#include "api.h"
#include "cmov.h"
#include "sample.h"
#include "params.h"
#include "owcpa.h"
// #include "poly.h"

#include "crypto_hash_sha3256.h"
#include "rng.h"
// #include "poly.h"


int crypto_kem_keypair(unsigned char *pk,unsigned char *sk){
   


 unsigned char seed[SAMPLE_F1GF2_BYTES];
 randombytes(seed, SAMPLE_F1GF2_BYTES);
 int i = owcpa_keypair(pk, sk, seed);

randombytes(sk+PPKE_SECRETKEYBYTES, PRFKEYBYTES);

   
 return i;
} 


int  crypto_kem_enc(unsigned char *ct,unsigned char *ss,const unsigned char *pk){
    

    unsigned char seedm[SAMPLE_FT_BYTES];
    unsigned char message[PACK_TRINARY_BYTES];
    unsigned char hashout[LENGTH_OF_HASH];
    poly x1;
    poly * m = &x1;

    

    randombytes(seedm, SAMPLE_FT_BYTES);
    // printf("The message to be encrypted \n");
    sample_fixed_type_unique(m, seedm,d_g_e, false);
    // print_polynomial_array(UNIQUE,m );
    poly_S3_tobytes(message, m);


    poly h, r1, r2, mprime;
    unsigned char tmp[PACK_TRINARY_BYTES];
    poly_Sq_frombytes(&h, pk);


    sample_r(&r1, pk, message, PPKE_PUBLICKEYBYTES, PACK_TRINARY_BYTES);
    // print_polynomial_array(UNIQUE, &r1);
    poly_S3_tobytes(tmp, &r1);
    sample_r(&r2, message, tmp, PACK_TRINARY_BYTES, PACK_TRINARY_BYTES);
    poly_S3_frombytes(&mprime, message);

    owcpa_enc(ct, &r1, &r2,&mprime,&h);

    crypto_hash_sha3256(ss, message, PACK_TRINARY_BYTES);

    // memcpy(ss, hashout, LENGTH_OF_HASH);
    return 0;
    
}
int crypto_kem_dec(unsigned char *ss,const unsigned char* ct, const unsigned char* sk,const unsigned char *pk){   


unsigned char shared_secret[PACK_TRINARY_BYTES];
unsigned char hashout[LENGTH_OF_HASH];
unsigned char buf[PRFKEYBYTES+CIPHERTEXTBYTES];
int fail=0,i;




poly x1,x2,x3,x4,x5,r1,r2;
poly *f1=&x1, *f2=&x2, *f1_inv=&x3, *f2_inv=&x4, *message=&x5;

poly_S3_frombytes(f1, sk);
poly_S3_frombytes(f2, sk+2*PACK_TRINARY_BYTES);
poly_S3_frombytes(f1_inv, sk+PACK_TRINARY_BYTES);
poly_S3_frombytes(f2_inv, sk+3*PACK_TRINARY_BYTES);

poly_Z3_to_Zq(f1);
poly_Z3_to_Zq(f2);
owcpa_dec(message,ct,f1,f2,f1_inv,f2_inv);



unsigned char tmp[PACK_TRINARY_BYTES];
poly*h = &x2;
poly_Sq_frombytes(h, pk);
poly_S3_tobytes(shared_secret, message);

sample_r(&r1, pk, shared_secret, PPKE_CIPHERTEXTBYTES, PACK_TRINARY_BYTES);
poly_S3_tobytes(tmp, &r1);
sample_r(&r2, shared_secret, tmp, PACK_TRINARY_BYTES, PACK_TRINARY_BYTES);
unsigned char  cprime[CIPHERTEXTBYTES];
owcpa_enc(cprime, &r1, &r2,message,h);

// decryption failure,  failed
 for(int i=0;i<CIPHERTEXTBYTES;i++)
  {
    if(cprime[i]!=ct[i])
         {
            fail = -1;
            break;
         }
        
  }
// printf("f %d", fail);

crypto_hash_sha3256(ss, shared_secret, PACK_TRINARY_BYTES);

for(i=0;i<PRFKEYBYTES;i++)
    buf[i] = sk[i+PPKE_SECRETKEYBYTES];
  for(i=0;i<PPKE_CIPHERTEXTBYTES;i++)
    buf[PRFKEYBYTES + i] = ct[i];
  crypto_hash_sha3256(hashout, buf, PRFKEYBYTES+PPKE_CIPHERTEXTBYTES);

cmov(ss, hashout, SHAREDKEYBYTES , (unsigned char) fail);

//   memcpy(ss, hashout, LENGTH_OF_HASH);
return 0;
}