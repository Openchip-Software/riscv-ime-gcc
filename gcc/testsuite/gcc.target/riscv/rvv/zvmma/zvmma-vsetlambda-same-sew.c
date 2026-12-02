/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zbb_zvmma -mabi=lp64d -O2" } */

/* A vsetvli that does not change SEW keeps the lambda, so a tile load
   after it needs no vsetvl that sets the lambda.  The second
   `__riscv_vsetvl_e32m1' only provides a VL; it must not change SEW
   either, as the hardware could then replace the lambda.  */

#include <stddef.h>
#pragma riscv intrinsic "vector"

void
f (int *p, int *q, size_t n, size_t m, size_t l, size_t lda)
{
  size_t vl = __riscv_vsetvl_e32m1 (n);
  __riscv_vsetlambda (l);
  vint32m1_t x = __riscv_vmtl_v_i32m1 (p, lda, vl);
  __riscv_vse32_v_i32m1 (q, x, vl);
  size_t vl2 = __riscv_vsetvl_e32m1 (m);
  vint32m1_t z = __riscv_vmtl_v_i32m1 (p + 4096, lda, vl2);
  __riscv_vse32_v_i32m1 (q + 4096, z, vl2);
}

/* The only write of vtype from a register is that of
   `__riscv_vsetlambda', and so is the only read.  */
/* { dg-final { scan-assembler-times {\mvsetvl\M} 1 } } */
/* { dg-final { scan-assembler-times {csrr\t[a-z0-9]+,vtype} 1 } } */
/* { dg-final { scan-assembler-not {vsetvli\t[^\n]*,e8,} } } */
/* { dg-final { scan-assembler-times {vsetvli\tzero,[a-z0-9]+,e32,m1,ta,ma\n[^\n]*\n?\tvmtl\.v} 1 } } */
