/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zbb_zvmma -mabi=lp64d -O2" } */

/* A lambda requested with a run-time argument has to reach a tile load
   across a vector operation at another SEW.  The vsetvli of the addition
   sets SEW to 8, at which the hardware may replace the lambda, so the
   vsetvl of the tile load makes the request again at SEW 32, from the
   register that holds it; it must not hand on the lambda that vtype has
   by then.  */

#pragma riscv intrinsic "vector"
typedef __SIZE_TYPE__ size_t;

vint8m4_t
h (unsigned long lam, const void *a, long ld, vint8m1_t *p, vint8m1_t x,
   size_t vl)
{
  __riscv_vsetlambda (lam);
  *p = __riscv_vadd_vv_i8m1 (x, x, vl);
  return __riscv_vmtl_v_i8m4_as_e32 (a, ld, vl);
}

/* 210 is e32, m4, ta, ma.  */
/* { dg-final { scan-assembler-times {li\tt0,210\n\tor\tt0,t0,[a-z0-9]+\n\tvsetvl\tt0,a4,t0\n} 1 } } */
/* { dg-final { scan-assembler-not {vsetvli\tzero,a4,e32,m4,ta,ma} } } */
/* The only read of vtype is that of `__riscv_vsetlambda'.  */
/* { dg-final { scan-assembler-times {csrr\t[a-z0-9]+,vtype} 1 } } */
