#ifndef SAMPLE_H
#define SAMPLE_H

#include "params.h"
#include "poly.h"
#include <stdbool.h>
#include "crypto_sort_int32.h"



#define sample_fixed_type_unique CRYPTO_NAMESPACE(sample_fixed_type_unique)
void sample_fixed_type_unique(poly *r, const unsigned char uniformbytes[SAMPLE_FT_BYTES_UNIQUE], int d, bool plusone);

#define sample_r CRYPTO_NAMESPACE(sample_r)//new
void sample_r(poly *r, const unsigned char *op1, const unsigned char * op2, const int size1, const int size2);

#define sample_mask CRYPTO_NAMESPACE(sample_mask) //new
void sample_mask(poly *mask, unsigned char t_seed[LENGTH_OF_HASH]); //new

#endif
