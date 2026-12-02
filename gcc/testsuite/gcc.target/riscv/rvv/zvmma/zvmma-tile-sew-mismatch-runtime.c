/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zbb_zvmma -mabi=lp64d -O2" } */

/* With the lambda of the multiply-accumulate, VLEN is SEW * MUL_C *
   lambda^2, so whether that lambda can be selected at the SEW of a tile
   load does not depend on VLEN.  For the accumulator vint32m8_t and SEW 8
   it would need an EMUL of 32: the warning is given without a known VLEN
   as well.  For vint16m1_t and SEW 8 the EMUL would be 2, which exists:
   no warning.  */

#pragma riscv intrinsic "vector"
typedef __SIZE_TYPE__ size_t;

vint32m8_t
f (const signed char *a, const signed char *b, long ld, vint32m8_t acc,
   size_t vl)
{
  vint8m4_t ta = __riscv_vmtl_v_i8m4 (a, ld, vl); /* { dg-warning "tile load or store with SEW 8 cannot have the 'lambda' of the multiply-accumulate with SEW 32" } */
  vint8m4_t tb = __riscv_vmtl_v_i8m4 (b, ld, vl); /* { dg-warning "tile load or store with SEW 8 cannot have the 'lambda' of the multiply-accumulate with SEW 32" } */
  return __riscv_vqmmacc_vv_i32m8_lm4 (acc, ta, tb, vl);
}

vint16m1_t
g (const signed char *a, const signed char *b, long ld, vint16m1_t acc,
   size_t vl)
{
  vint8m1_t ta = __riscv_vmtl_v_i8m1 (a, ld, vl);
  vint8m1_t tb = __riscv_vmtl_v_i8m1 (b, ld, vl);
  return __riscv_vwmmacc_vv_i16m1 (acc, ta, tb, vl);
}
