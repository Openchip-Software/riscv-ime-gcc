/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zbb_zvmma -mabi=lp64d -O2" } */

/* Lambda support depends on SEW, so a vsetvl that changes SEW may make
   the hardware replace the lambda.  A second `__riscv_vsetlambda' with
   the same argument is dead only if SEW has not changed since the
   first.  */

#include <stddef.h>
#pragma riscv intrinsic "vector"

/* The vsetvli of the addition sets a SEW that is not known to be the one
   on entry: both installs stay.  */

void
changed (vint8m1_t x, vint8m1_t *p, size_t vl)
{
  __riscv_vsetlambda (4);
  *p = __riscv_vadd_vv_i8m1 (x, x, vl);
  __riscv_vsetlambda (4);
}

/* SEW is 8 from the first vsetvli on: the second install is dead.  */

void
unchanged (vint8m1_t x, vint8m1_t *p, size_t n)
{
  size_t vl = __riscv_vsetvl_e8m1 (n);
  __riscv_vsetlambda (4);
  *p = __riscv_vadd_vv_i8m1 (x, x, vl);
  __riscv_vsetlambda (4);
}

/* { dg-final { scan-assembler-times {vsetvl\tx0,x0,} 3 } } */
