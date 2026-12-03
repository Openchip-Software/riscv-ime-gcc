/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zvmma_zvl256b -mrvv-vector-bits=zvl -mabi=lp64d -O2" } */

/* At VLEN=256, SEW=32, MUL_C=1 the required lambda^2 would be 8,
   which has no integer square root: the accumulator type has no lambda
   at this VLEN.  The call gets a warning and traps if it is executed.  */

typedef __SIZE_TYPE__ size_t;
#pragma riscv intrinsic "vector"

vint32m1_t
f (vint32m1_t vd, vint32m1_t a, vint32m1_t b, size_t vl)
{
  return __riscv_vmmacc_vv_i32m1 (vd, a, b, vl); /* { dg-warning "has no 'lambda' at 'VLEN'=256 and traps if it is executed" } */
}

/* { dg-final { scan-assembler-times {\mebreak\M} 1 } } */
/* { dg-final { scan-assembler-not {vmmacc\.vv} } } */
