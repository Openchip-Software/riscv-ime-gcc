/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zbb_zvmma_zvl512b -mrvv-vector-bits=zvl -mabi=lp64d -O0" } */

/* At VLEN=512 the accumulator type vint32m8_t has no lambda: lambda^2
   would be 512/(32*8) = 2.  A program may contain such a call on a path
   that this VLEN never takes, so it compiles, with a warning, and the
   call traps if it is executed.  */

typedef __SIZE_TYPE__ size_t;
#pragma riscv intrinsic "vector"

vint32m8_t
f (int use, vint32m8_t acc, vint8m4_t a, vint8m4_t b, size_t vl)
{
  if (use)
    acc = __riscv_vqmmacc_vv_i32m8_lm4 (acc, a, b, vl); /* { dg-warning "has no 'lambda' at 'VLEN'=512 and traps if it is executed" } */
  return acc;
}

/* An FP multiply-accumulate is handled in the same way.  */

vfloat32m8_t
g (int use, vfloat32m8_t acc, vfloat32m1_t a, vfloat32m1_t b, size_t vl)
{
  if (use)
    acc = __riscv_vfmmacc_vv_f32m8 (acc, a, b, vl); /* { dg-warning "has no 'lambda' at 'VLEN'=512 and traps if it is executed" } */
  return acc;
}

/* { dg-final { scan-assembler-times {\mebreak\M} 2 } } */
/* { dg-final { scan-assembler-not {mmacc\.vv} } } */
