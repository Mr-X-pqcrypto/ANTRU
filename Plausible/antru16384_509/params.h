#ifndef PARAMS_H
#define PARAMS_H

#define DiTRU
#define ORDER 509*2 // The order of the dihedral group ring.
#define LOGQ 14
#define N 509 //new
#define half_N (N/2) //new half_N
#define UNIQUE  (2*(N/2)+2) //new, define the unique coefficients to be sampled. 
#define UNIQUE_POLY ((N/2)+1) //new, define the unique part in the polynomial.
#define LENGTH_OF_HASH 32
#ifndef CRYPTO_NAMESPACE
#define CRYPTO_NAMESPACE(s) s

#endif

#define PAD32(X) ((((X) + 31)/32)*32)

#define Q (1 << LOGQ)


#define d_f 133 //weight of d_f and d_r
#define d_f_e 66 //effective d_f
#define d_g 132 //weight of d_g 
#define d_g_e 66 //effective d_g
#define WEIGHT (d_f+d_g)
#define SEEDBYTES       32
#define PRFKEYBYTES     32
#define SHAREDKEYBYTES  32
#define CRYPTO_BYTES2   32


#define SAMPLE_FT_BYTES_UNIQUE   ((30*(UNIQUE-2)+7)/8) //There are two values which we don't sample;  they are zeros in the case of S- and 1,0 in S
#define SAMPLE_F1GF2_BYTES   (3*SAMPLE_FT_BYTES_UNIQUE)
#define SAMPLE_FG_BYTES   (2*SAMPLE_FT_BYTES_UNIQUE)
#define SAMPLE_FT_BYTES (SAMPLE_FT_BYTES_UNIQUE)

#define PACK_DEG (UNIQUE-2)  // We don't need the coeff[0] and coeff[N] for the public key and the ciphertext as thery are zero.
#define TRINARY_PACK_DEG (UNIQUE) //For ternary we need coeff[0] and coeff[N] as we are storing fp.(inverse mod 3).
#define PACK_TRINARY_BYTES (((TRINARY_PACK_DEG)+4)/5) 

#define PPKE_PUBLICKEYBYTES ((LOGQ*PACK_DEG+7)/8)
#define PPKE_CIPHERTEXTBYTES ((LOGQ*PACK_DEG+7)/8)
#define PPKE_SECRETKEYBYTES (4*PACK_TRINARY_BYTES) //f1, f2 and their inverse mod 3
#define PPKE_MESSAGEBYTES (PACK_TRINARY_BYTES)



#define PUBLICKEYBYTES  (PPKE_PUBLICKEYBYTES)
#define SECRETKEYBYTES  (PPKE_SECRETKEYBYTES+PRFKEYBYTES)
#define CIPHERTEXTBYTES (PPKE_CIPHERTEXTBYTES)
#endif
