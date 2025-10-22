
CC=/usr/bin/gcc
LDFLAGS=-lcrypto
CFLAGS = -DCRYPTO_NAMESPACE\(s\)=ntru_\#\#s 

SOURCES = cmov.c crypto_sort_int32.c fips202.c   pack3.c packq.c owcpa.c poly.c poly_mod.c poly_r2_inv.c poly_rq_mul.c  main.c rng.c sample.c  helper.c  cpucycles.c kem.c poly_r3_inv.c
HEADERS = api_bytes.h api.h cmov.h crypto_hash_sha3256.h crypto_sort_int32.h owcpa.h fips202.h  params.h poly.h rng.h sample.h helper.h cpucycles.h kem.h

main: $(HEADERS) $(SOURCES)
	$(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)

.PHONY: clean

clean:
	-rm main