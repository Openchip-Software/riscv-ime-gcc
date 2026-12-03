/* { dg-do compile } */
/* { dg-options "-march=rv64gcv_zbb_zvmma -mabi=lp64d -O2" } */

/* The tile load needs no vsetvl of its own: the load before it has the
   same SEW, LMUL and VL.  But the store at SEW 8 came after the lambda
   request, so the hardware may have replaced the lambda, and the request
   has to be made again before the tile load.  */

#include <stddef.h>
#pragma riscv intrinsic "vector"

vint32m1_t
g (size_t l, int *p, signed char *q, int *r, vint8m1_t x, size_t lda,
   size_t vl)
{
  __riscv_vsetlambda (l);
  __riscv_vse8_v_i8m1 (q, x, vl);
  vint32m1_t y = __riscv_vle32_v_i32m1 (r, vl);
  vint32m1_t z = __riscv_vmtl_v_i32m1 (p, lda, vl);
  return __riscv_vadd_vv_i32m1 (y, z, vl);
}

/* { dg-final { scan-assembler-times {csrr\tt0,vtype\n\tslli\tt0,t0,4\n\tsrli\tt0,t0,4\n\tor\tt0,t0,[a-z0-9]+\n\tvsetvl\tx0,x0,t0\n\tvmtl\.v} 1 } } */
