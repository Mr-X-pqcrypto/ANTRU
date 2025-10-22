#include "poly.h"
#include<stdio.h>
/* Map {0, 1, 2} -> {0,1,q-1} in place */
void poly_Z3_to_Zq(poly *r)
{
  int i;
  for(i=0; i<UNIQUE; i++)
    r->coeffs[i] = r->coeffs[i] | ((-(r->coeffs[i]>>1)) & (Q-1));
}

/* Map {0, 1, q-1} -> {0,1,2} in place */
void poly_trinary_Zq_to_Z3(poly *r)
{
  int i;
  for(i=0; i<UNIQUE; i++)
  {
    r->coeffs[i] = MODQ(r->coeffs[i]);
    r->coeffs[i] = 3 & (r->coeffs[i] ^ (r->coeffs[i]>>(LOGQ-1)));
  }
}



static void poly_R2_inv_to_Rq_inv_symm(poly *r, const poly *ai, const poly *a)
{

  /*
  Lifting the inverse from R2 to Rq, the polynomial to be lifted is symmetric allowing for faster caluculations.
  Input:  - *a: the polynomial to be inverted.
          - *ai: the inverse of a.
  The length of the input is UNIQUE_POLY
  Output: - r: the inverse in Rq

  */
#if Q <= 256 || Q >= 65536
#error "poly_R2_inv_to_Rq_inv in poly.c assumes 256 < q < 65536"
#endif

  int i;
  poly b, c;
  poly s;
  //    ai = ai * (2 - a*ai)  mod q
  for(i=0; i<UNIQUE_POLY; i++)
    b.coeffs[i] = -(a->coeffs[i]);

  for(i=0; i<UNIQUE_POLY; i++)
    r->coeffs[i] = ai->coeffs[i];

  mul_sym_sym(&c, r, &b);
  c.coeffs[0] += 2; // c = 2 - a*ai
  mul_sym_sym(&s, &c, r); // s = ai*c

  mul_sym_sym(&c, &s, &b);
  c.coeffs[0] += 2; // c = 2 - a*s
  mul_sym_sym(r, &c, &s); // r = s*c

  mul_sym_sym(&c, r, &b);
  c.coeffs[0] += 2; // c = 2 - a*r
  mul_sym_sym(&s, &c, r); // s = r*c

  mul_sym_sym(&c, &s, &b);
  c.coeffs[0] += 2; // c = 2 - a*s
  mul_sym_sym(r, &c, &s); // r = s*c
}






int poly_Rq_inv_symm(poly *r, const poly *a)
{
  /*
   Compute the inverse of a symmetric polynomial in Rq.

   Input:  -a: an invertible symmetric polynomial.
   Output: - the inverse of a in the ring.

  */
  
  poly ai2;
  int ret = poly_R2_inv_symm(&ai2, a);
  poly_R2_inv_to_Rq_inv_symm(r, &ai2, a);
  return ret;

}



/*dihedral*/
void rotinv(poly *u, poly *u1){
  u1->coeffs[0]=u->coeffs[0];
  for(int i=1;i<N;i++){
    u1->coeffs[i] = u->coeffs[N-i];
  }
}

void get_minus(poly *u){
  for(int i=0;i<N;i++){
    u->coeffs[i] = MODQ(Q-u->coeffs[i]);
  }
}



int DN_poly_Rq_inv(poly *r, const poly *a)
{
  /*
    The function computes the inverse of a symmetric element in the group ring of the dihedral group.
    Input:  - a = a0+ya1 \in S (an invertible element). the length of a0 is UNIQUE_POLY and the total length of a in UNIQUE.
    Output: - r \in S (the inverse of a).  
  */

  int ret = 1;
  poly x1, x2, x3,x4, x5, x6;
  poly *u=&x1, *v=&x2;
  poly *c=&x3, *v1=&x4;
  poly *uu1=&x5, *vv1=&x6;
  for(int i=0;i<UNIQUE_POLY;i++){
    u->coeffs[i]=a->coeffs[i];
  }
  for(int i=UNIQUE_POLY;i<UNIQUE;i++){
    v->coeffs[i-UNIQUE_POLY]=a->coeffs[i];
  }

  mul_sym_sym(uu1,u,u);
  mul_sym_sym(vv1,v,v);
  for(int i=0;i<UNIQUE_POLY;i++){
    c->coeffs[i]= MODQ(vv1->coeffs[i]+uu1->coeffs[i]);
  }
  poly temp ;
  poly *temp1= &temp;
  poly *c_inv = uu1;
  ret = poly_Rq_inv_symm(c_inv,c);
 
  poly *b = vv1;
  
  get_minus(v);
  mul_sym_sym(b,v,c_inv);
  mul_sym_sym(v1,u,c_inv);
  for(int i=0;i<UNIQUE_POLY;i++){
    r->coeffs[i]=v1->coeffs[i];
  }  
  
  for(int i=UNIQUE_POLY;i<(UNIQUE);i++){
    r->coeffs[i]=b->coeffs[i-UNIQUE_POLY];
  }

  for(int i=0;i<UNIQUE;i++)
      r->coeffs[i] = MODQ(r->coeffs[i]);


  return ret;
}