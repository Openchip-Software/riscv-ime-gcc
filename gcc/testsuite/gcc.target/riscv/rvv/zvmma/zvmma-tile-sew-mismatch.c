/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zbb_zvmma_zvl1024b -mrvv-vector-bits=zvl -mabi=lp64d -O2" } */

/* A tile load without a lambda immediate takes its lambda from vtype.
   Before a multiply-accumulate, it gets the lambda of that instruction,
   but only if both have the same SEW: lambda support depends on SEW, and
   the same lambda at another SEW gives the tile another shape.  */

#pragma riscv intrinsic "vector"
typedef __SIZE_TYPE__ size_t;

/* At VLEN=1024 the accumulator vint32m8_t has lambda 2.  At SEW 8 that
   lambda would need an EMUL of 32, which does not exist: the tile loads
   get a plain vsetvli and a warning.  */

vint32m8_t
natural (const signed char *a, const signed char *b, long ld, vint32m8_t acc,
	 size_t vl)
{
  vint8m4_t ta = __riscv_vmtl_v_i8m4 (a, ld, vl); /* { dg-warning "tile load or store with SEW 8 cannot have the 'lambda' of the multiply-accumulate with SEW 32 that follows it; use the '_as_e32' form" } */
  vint8m4_t tb = __riscv_vmtl_v_i8m4 (b, ld, vl); /* { dg-warning "tile load or store with SEW 8 cannot have the 'lambda' of the multiply-accumulate with SEW 32" } */
  return __riscv_vqmmacc_vv_i32m8_lm4 (acc, ta, tb, vl);
}

/* Loaded at the SEW of the accumulator, the tiles get its lambda:
   0x2000000000000000 | 0xd2 is lambda 2, e32, m4, ta, ma.  */

vint32m8_t
as_e32 (const void *a, const void *b, long ld, vint32m8_t acc, size_t vl)
{
  vint8m4_t ta = __riscv_vmtl_v_i8m4_as_e32 (a, ld, vl);
  vint8m4_t tb = __riscv_vmtl_v_i8m4_as_e32 (b, ld, vl);
  return __riscv_vqmmacc_vv_i32m8_lm4 (acc, ta, tb, vl);
}

/* { dg-final { scan-assembler-times {vsetvli\tzero,a3,e8,m4,ta,ma\n\tvmtl\.v} 1 } } */
/* { dg-final { scan-assembler-times {li\tt0,2305843009213694162\n\tvsetvl\tt0,a3,t0\n\tvmtl\.v} 1 } } */
/* { dg-final { scan-assembler-not {li\tt0,2305843009213694146} } } */
