/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zvmma_zvl512b -mrvv-vector-bits=zvl -mabi=lp64d -O2 -mrvv-ime-lambda=2" } */

/* At VLEN=512, SEW=32, MUL_C=1: lambda^2 = 512/32 = 16, lambda = 4.
   With -mrvv-ime-lambda=2 this lambda is not in the allowed set: the
   call gets a warning and traps if it is executed.  */

typedef __SIZE_TYPE__ size_t;
#pragma riscv intrinsic "vector"

vint32m1_t
mmacc_reject (vint32m1_t vd, vint32m1_t a, vint32m1_t b, size_t vl)
{
  return __riscv_vmmacc_vv_i32m1 (vd, a, b, vl); /* { dg-warning "requires 'lambda=4', which is not in the set allowed by '-mrvv-ime-lambda=', and traps if it is executed" } */
}

/* { dg-final { scan-assembler-times {\mebreak\M} 1 } } */
/* { dg-final { scan-assembler-not {vmmacc\.vv} } } */
