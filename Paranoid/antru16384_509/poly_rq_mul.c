#include "poly.h"
#include "helper.h"
#include <stdbool.h>


static inline uint8_t mod3(uint8_t a) /* a between 0 and 9 */
{
  int16_t t, c;
  a = (a >> 2) + (a & 3); /* between 0 and 4 */
  t = a - 3;
  c = t >> 5;
  return (uint8_t) (t^(c&(a^t)));
}




void mul_sym_sym(poly*r, const poly *a, const poly *b)
{

  /*
    Multiplying two polynomials: both of them are symmetric.
    Input: - a, b: two symmetric polynomials.
    Output: -Their multiplication that is a symmetric polynomial.
  */

  uint16_t temp;
  poly x1, x2;
  poly * a_extended = &x1, * b_extended=&x2;

  int k,i;
  for(i=0;i<UNIQUE_POLY ; i++)
  {
     a_extended->coeffs[i] = a->coeffs[i];
     b_extended->coeffs[i] = b->coeffs[i];

  }

  for(k = UNIQUE_POLY-1; k>0;k--)
  {
    a_extended->coeffs[i] = a->coeffs[k];
    b_extended->coeffs[i] = b->coeffs[k];
    i++;
  }
  
  for(k=0; k<UNIQUE_POLY;k++)
    {
      r->coeffs[k] = 0;
      for(i=k+1;i<UNIQUE_POLY;i++) 
      { 
        temp = b_extended->coeffs[N-i+k]+b_extended->coeffs[i+k];
        r->coeffs[k]+=a_extended->coeffs[i]*temp;
      }

      for(i=1;i<k+1; i++)
      {

        temp = b_extended->coeffs[-i+k]+b_extended->coeffs[i+k];
        r->coeffs[k]+= a_extended->coeffs[i]*temp;
      }

  r->coeffs[k]+=a_extended->coeffs[0]*b_extended->coeffs[k];
  // r->coeffs[k] = MODQ(r->coeffs[k]);
    }

}




void mul_sym_antisym(poly*r, const poly *a, const poly *b, bool _mod3)
{


  /*
    Multiplying two polynomials: left side polynomial is symmetric while the right side is anti-symmetric.
    Input: - a: symmetric polynomial.
           - b: anti-symmetric polynomial.
           - mod3: if True indicates calculations are happening mod 3 otherwise False.
    Output: -Their multiplication that is anti-symmetric polynomial.
  */
  uint16_t temp;
  poly x1, x2;
  poly * a_extended = &x1, * b_extended=&x2;


  int k,i;

  for(i=0;i<UNIQUE_POLY ; i++)
  {
     a_extended->coeffs[i] = a->coeffs[i];
     b_extended->coeffs[i] = b->coeffs[i];

  }

  for(k = UNIQUE_POLY-1; k>0;k--)
  {
    a_extended->coeffs[i] = a->coeffs[k];
    if(_mod3)
       b_extended->coeffs[i] = mod3(2*b->coeffs[k]);
    else  
        b_extended->coeffs[i] = MODQ(Q-b->coeffs[k]);
    i++;
  }
  
  for(k=0; k<UNIQUE_POLY;k++)
    {
      r->coeffs[k] = 0;
      for(i=k+1;i<UNIQUE_POLY;i++) 
      { 
        temp = b_extended->coeffs[N-i+k]+b_extended->coeffs[i+k];
        r->coeffs[k]+=a_extended->coeffs[i]*temp;
      }
      for(i=1;i<k+1; i++)
      {
        temp = b_extended->coeffs[-i+k]+b_extended->coeffs[i+k];
        r->coeffs[k]+= a_extended->coeffs[i]*temp;
      }

  r->coeffs[k]+=a_extended->coeffs[0]*b_extended->coeffs[k];
  // r->coeffs[k] = MODQ(r->coeffs[k]);
    }
}


void mul_antisym_sym(poly*r, const poly *a, const poly *b, bool _mod3)
{

  /*
    Multiplying two polynomials: left side polynomial is anti-symmetric while the right side is symmetric.
    Input: - a: anti-symmetric polynomial.
           - b: symmetric polynomial.
           - mod3: if TRUE we are doing calculatio mod 3.
    Symmetric polynomial in the input is represented as (a,b,c) while the actual poly is (a,b,c,c,d).
    Anti-Symmetric polynomial in the input is represented as (a,b,c) while the actual poly is (a,b,c,-c,-d).
    Output: -Their multiplication that is anti-symmetric polynomial.
    The output is represented using the distinct polynomial only.
  */



  uint16_t temp;
  poly x1, x2;
  poly * a_extended = &x1, * b_extended=&x2;


  int k,i;

  for(i=0;i<UNIQUE_POLY ; i++)
  {
     a_extended->coeffs[i] = a->coeffs[i];
     b_extended->coeffs[i] = b->coeffs[i];

  }

  for(k = UNIQUE_POLY-1; k>0;k--)
  {
    if (_mod3)

       {
      
       a_extended->coeffs[i] = (3- a->coeffs[k]);
       }
    else  
       a_extended->coeffs[i] = MODQ(Q-a->coeffs[k]);

    b_extended->coeffs[i] = b->coeffs[k];
    i++;
  }

  for(k=0; k<UNIQUE_POLY;k++)
    {
      r->coeffs[k] = 0;
      for(i=k+1;i<UNIQUE_POLY;i++) 
      { 
        if(_mod3)
               temp = b_extended->coeffs[N-i+k]+(3-b_extended->coeffs[i+k]);
        else
                temp = b_extended->coeffs[N-i+k]-b_extended->coeffs[i+k];
        r->coeffs[k]+=a_extended->coeffs[i]*temp;
      }

      for(i=1;i<k+1; i++)
      {
        if(_mod3)
            temp = b_extended->coeffs[-i+k]+(3-b_extended->coeffs[i+k]);
        else 
            temp = b_extended->coeffs[-i+k]-b_extended->coeffs[i+k];
        r->coeffs[k]+= a_extended->coeffs[i]*temp;
      }

  r->coeffs[k]+=a_extended->coeffs[0]*b_extended->coeffs[k];
  // r->coeffs[k] = MODQ(r->coeffs[k]);
    }
}


void DN_mul_sym_antisym(poly *r, const poly *a, const poly *b)
{

/* 
    Multiplying two elements from the dihedral group ring.
    a = a0(x)+a1(x) \in S, b = b0(x)+yb1(x) \in S^-.
    The result of multiplication is stored in r

    r0(x) = a0x(x)b0(x) - a1(x)b1(x) //cong(a1(x)) = a1(x)
    r1(x) = a1(x)b0(x) + a0(x)b1(x) //cong(a0(x))  = a0(x)

    The length of the input is UNIQUE half of it (UNIQUE_POLY) to store a0(x) and the other half to store a1(x).
    The output is anti-symmetric.
*/
  poly x0,x1,x2,x3, x4,x5,x6;
  poly *a0 =&x0, *a1=&x1, *b0=&x2, *b1=&x3, *tmp1=&x4, *tmp2=&x5, *tmp3=&x6;
  int i;
  // int UNIQUE_POLYt = 6;
  for(i=0;i<UNIQUE_POLY;i++)
  {
    a0->coeffs[i] = a->coeffs[i];
    b0->coeffs[i] = b->coeffs[i];

    a1->coeffs[i] = a->coeffs[UNIQUE_POLY+i];
    b1->coeffs[i] = b->coeffs[UNIQUE_POLY+i];
  }
    mul_sym_antisym(tmp1, a0,b0,false);
    for(int i=0; i<UNIQUE_POLY; i++)
    {
      tmp3->coeffs[i] = MODQ(Q-a1->coeffs[i]); //change
    }
    mul_sym_antisym(tmp2,tmp3,b1,false);

    for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[i] = MODQ(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }

      mul_sym_antisym(tmp1, a1,b0,false);
      mul_sym_antisym(tmp2,a0,b1,false);

     for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[UNIQUE_POLY+i] = MODQ(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }
 
}


void DN_mul_sym_sym(poly *r, const poly *a, const poly *b)
{

/* 
    Multiplying two elements from the dihedral group ring.
    a = a0(x)+a1(x) \in S, b = b0(x)+yb1(x) \in S^ (both are symmetric).
    The result of multiplication is stored in r

    r0(x) = a0x(x)b0(x) - a1(x)b1(x) //cong(a1(x)) = a1(x)
    r1(x) = a1(x)b0(x) + a0(x)b1(x) //cong(a0(x))  = a0(x)

    The length of the input is UNIQUE half of it (UNIQUE_POLY) to store a0(x) and the other half to store a1(x).
    The output is anti-symmetric.
*/
  poly x0,x1,x2,x3, x4,x5,x6;
  poly *a0 =&x0, *a1=&x1, *b0=&x2, *b1=&x3, *tmp1=&x4, *tmp2=&x5, *tmp3=&x6;
  int i;
  // int UNIQUE_POLYt = 6;
  for(i=0;i<UNIQUE_POLY;i++)
  {
    a0->coeffs[i] = a->coeffs[i];
    b0->coeffs[i] = b->coeffs[i];

    a1->coeffs[i] = a->coeffs[UNIQUE_POLY+i];
    b1->coeffs[i] = b->coeffs[UNIQUE_POLY+i];
  }
    mul_sym_sym(tmp1, a0,b0);
    for(int i=0; i<UNIQUE_POLY; i++)
    {
      tmp3->coeffs[i] = MODQ(Q-a1->coeffs[i]); //change
    }
    mul_sym_sym(tmp2,tmp3,b1);

    for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[i] = MODQ(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }

    mul_sym_sym(tmp1, a1,b0);
    mul_sym_sym(tmp2,a0,b1);

     for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[UNIQUE_POLY+i] = MODQ(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }
 
}


void DN_mul_antisym_sym(poly *r, const poly *a, const poly *b)
{

/* 
    Multiplying two elements from the dihedral group ring.
    a = a0(x)+a1(x) \in S^-, b = b0(x)+yb1(x) \in S.
    The result of multiplication is stored in r.

    r0(x) = a0x(x)b0(x) - cong(a1(x))b1(x) //cong(a1(x)) = -a1(x)
    r1(x) = a1(x)b0(x) + cong(a0(x))b1(x) //cong(a0(x))  = -a0(x)

   
*/



  poly x0,x1,x2,x3, x4,x5,x6;
  poly *a0 =&x0, *a1=&x1, *b0=&x2, *b1=&x3, *tmp1=&x4, *tmp2=&x5, *tmp3=&x6;
  int i;
  for(i=0;i<UNIQUE_POLY;i++)
  {
    a0->coeffs[i] = a->coeffs[i];
    b0->coeffs[i] = b->coeffs[i];

    a1->coeffs[i] = a->coeffs[UNIQUE_POLY+i];
    b1->coeffs[i] = b->coeffs[UNIQUE_POLY+i];
  }
    mul_antisym_sym(tmp1, a0,b0,false);
    
    mul_antisym_sym(tmp2,a1,b1,false); //cong(a1) = -a1 and y^2=-1 so we leave it a1

    for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[i] = MODQ(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }

    mul_antisym_sym(tmp1, a1,b0,false);

    for(int i=0; i<UNIQUE_POLY; i++)
    {
      tmp2->coeffs[i] = MODQ(Q-a0->coeffs[i]); //conjugate for anti-symmetric.
    }

    mul_antisym_sym(tmp2,tmp2,b1,false);

     for(i=0;i<UNIQUE_POLY;i++)
      {
        r->coeffs[UNIQUE_POLY+i] = MODQ(tmp1->coeffs[i]+tmp2->coeffs[i]);
      }
 
}


