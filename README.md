# Almost NTRU: Revisiting Noncommutativity Against Lattice Attacks
This repository contains the implementations accompanying the article

## Provide reference implementation in C for the proposed KEM in our paper

* The code is written based on NTRU submission to the third round of NIST with the required modifications for the new constructions.

# Requirements

* C compilier like GCC


# Description of files
Short description of the content:

* folder `Plausible` contains three sub-folders: `antru8192_269`, `antru16384_293`, and `antru16384_509` contains the implementation for the KEM of ANTRU revised according to the plausbile approach of security estimation.

* folder `Paranoid` contains three sub-folders: `antru8192_379`, `antru16384_509`, and `antru16384_653` contains the implementation for the KEM of ANTRU revised according to the paranoid approach of security estimation.



# How to use

Change the directory to the directory of one of the parameter sets like `antru8192_269`.

Disable Turbo boost and multi-threading to re-produce our results.

Run `make ` and then an executable file will be generated.

Run the executable file by typing in the command line `./main` or `taskset 0x1 ./main` to run the program on a specific core.

The program will be executed, and two files will be generated. 

1. `request file` contains: 
    - `count`: a counter for the generated example.
    - `seed`: a random seet to generate the corresponding key later.
    

2. `response file` for the corresponding request file generates:
    - `sk`: a secret key.
    - `pk`: a public key.
    - `ct`: the ciphertext corresponding to encrypting the message in the request file.
    - `ss`: the shared secret established after running the KEM.

Finally, the average CPU cycles to generate the keypair, encapsulation, and decapsulation of the key are calculated after generating many samples.
