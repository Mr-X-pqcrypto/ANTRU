#ifndef PPKE_H
#define PPKE_H

#include "params.h"
#include "poly.h"



#define owcpa_keypair CRYPTO_NAMESPACE(ppke_keypair)
int owcpa_keypair(unsigned char *pk,
                   unsigned char *sk,
                   unsigned char seed[SEEDBYTES]);

#define owcpa_enc CRYPTO_NAMESPACE(ppke_enc)
void owcpa_enc(unsigned char *c,
               const poly *r1,
               const poly *r2,
               poly *m,
               const poly *h);

#define owcpa_dec CRYPTO_NAMESPACE(ppke_dec)
int owcpa_dec(poly *m,
              const unsigned char *ciphertext,
              const poly *f1,
              const poly *f2,
              const poly *f1_inv,
              const poly *f2_inv);
#endif
