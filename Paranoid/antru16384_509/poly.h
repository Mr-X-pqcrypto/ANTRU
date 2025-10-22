#ifndef POLY_H
#define POLY_H

#include "params.h"

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define MODQ(X) ((X) & (Q-1))

typedef struct{
  uint16_t coeffs[UNIQUE];
} poly;

typedef struct{
  uint16_t coeffs[UNIQUE_POLY];
} cyclic_poly;


#define  mul_sym_antisym CRYPTO_NAMESPACE(mul_sym_antisym) //new 
void mul_sym_antisym(poly*r, const poly *a, const poly *b, bool mod3); //new

#define  mul_antisym_sym CRYPTO_NAMESPACE(mul_antisym_sym)//new
void mul_antisym_sym(poly*r, const poly *a, const poly *b, bool mod3);//new

#define  mul_sym_sym CRYPTO_NAMESPACE(mul_sym_sym)//new
void mul_sym_sym(poly*r, const poly *a, const poly *b);//new

#define DN_mul_antisym_sym CRYPTO_NAMESPACE(DN_mul_antisym_sym)//new
void DN_mul_antisym_sym(poly *r, const poly *a, const poly *b);//new

#define DN_mul_sym_antisym CRYPTO_NAMESPACE(DN_mul_sym_antisym)//new
void DN_mul_sym_antisym(poly *r, const poly *a, const poly *b);//new

#define DN_mul_sym_sym CRYPTO_NAMESPACE(DN_mul_sym_sym)//new
void DN_mul_sym_sym(poly *r, const poly *a, const poly *b);//new

#define DN_poly_R3_inv CRYPTO_NAMESPACE(DN_poly_R3_inv)//new
int DN_poly_R3_inv(poly *r, const poly *a); //new


#define DN3_mul_sym_sym CRYPTO_NAMESPACE(DN3_mul_sym_sym)
void DN3_mul_sym_sym(poly *r, const poly *a, const poly *b);

#define DN3_mul_sym_antisym CRYPTO_NAMESPACE(DN3_mul_sym_antisym)
void DN3_mul_sym_antisym(poly *r, const poly *a, const poly *b);


#define DN3_mul_antisym_sym CRYPTO_NAMESPACE(DN3_mul_antisym_sym)
void DN3_mul_antisym_sym(poly *r, const poly *a, const poly *b);

#define poly_mod_3 CRYPTO_NAMESPACE(poly_mod_3) //new
#define poly_mod_2 CRYPTO_NAMESPACE(poly_mod_2) //new
#define poly_centerlifting CRYPTO_NAMESPACE(poly_centerlifting) //new


void poly_mod_3(poly *r);//new
void poly_mod_2(poly *r);//new
void poly_centerlifting(poly *r); //new

#define poly_Sq_tobytes CRYPTO_NAMESPACE(poly_Sq_tobytes)
#define poly_Sq_frombytes CRYPTO_NAMESPACE(poly_Sq_frombytes)
void poly_Sq_tobytes(unsigned char *r, const poly *a);
void poly_Sq_frombytes(poly *r, const unsigned char *a);



#define poly_S3_tobytes CRYPTO_NAMESPACE(poly_S3_tobytes)
#define poly_S3_frombytes CRYPTO_NAMESPACE(poly_S3_frombytes)
void poly_S3_tobytes(unsigned char msg[PACK_TRINARY_BYTES], const poly *a);
void poly_S3_frombytes(poly *r, const unsigned char msg[PACK_TRINARY_BYTES]);


#define poly_Rq_mul CRYPTO_NAMESPACE(poly_Rq_mul)
#define rotinv CRYPTO_NAMESPACE(rotinv)
void rotinv(poly *u, poly *u1);
void poly_Rq_mul(poly *r, const poly *a, const poly *b);




#define poly_Rq_DiTRU_mul CRYPTO_NAMESPACE(poly_Rq_DiTRU_mul) //new
void poly_Rq_DiTRU_mul(poly *r, const poly *a, const poly *b); //new

#define poly_R2_inv_symm CRYPTO_NAMESPACE(poly_R2_inv_symm) //new
int poly_R2_inv_symm(poly *r, const poly *a); //new


#define poly_Rq_inv_symm CRYPTO_NAMESPACE(poly_Rq_inv_symm) //new
int poly_Rq_inv_symm(poly *r, const poly *a); //new

#define DN_poly_Rq_inv CRYPTO_NAMESPACE(DN_poly_Rq_inv)
int DN_poly_Rq_inv(poly *r, const poly *a);








#define poly_Z3_to_Zq CRYPTO_NAMESPACE(poly_Z3_to_Zq)
#define poly_trinary_Zq_to_Z3 CRYPTO_NAMESPACE(poly_trinary_Zq_to_Z3)
void poly_Z3_to_Zq(poly *r);
void poly_trinary_Zq_to_Z3(poly *r);
#endif
