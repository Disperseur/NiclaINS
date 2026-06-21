/*
 * Sponsored License - for use in support of a program or activity
 * sponsored by MathWorks.  Not for government, commercial or other
 * non-sponsored organizational use.
 *
 * File: TRIAD.c
 *
 * Code generated for Simulink model 'TRIAD'.
 *
 * Model version                  : 1.89
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Sun Jun 21 15:53:49 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Custom Processor->Custom Processor
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "TRIAD.h"
#include "rtwtypes.h"
#include <math.h>
#include "math.h"

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;
extern real_T rt_atan2d_snf(real_T u0, real_T u1);

/* Forward declaration for local functions */
static real_T norm(const real_T x[3]);
static real_T rtGetNaN(void);
static real32_T rtGetNaNF(void);

/*===========*
 * Constants *
 *===========*/
#define RT_PI                          3.14159265358979323846
#define RT_PIF                         3.1415927F
#define RT_LN_10                       2.30258509299404568402
#define RT_LN_10F                      2.3025851F
#define RT_LOG10E                      0.43429448190325182765
#define RT_LOG10EF                     0.43429449F
#define RT_E                           2.7182818284590452354
#define RT_EF                          2.7182817F

/*
 * UNUSED_PARAMETER(x)
 *   Used to specify that a function parameter (argument) is required but not
 *   accessed by the function body.
 */
#ifndef UNUSED_PARAMETER
#if defined(__LCC__)
#define UNUSED_PARAMETER(x)                                      /* do nothing */
#else

/*
 * This is the semi-ANSI standard way of indicating that an
 * unused function parameter is required.
 */
#define UNUSED_PARAMETER(x)            (void) (x)
#endif
#endif

extern real_T rtInf;
extern real_T rtMinusInf;
extern real_T rtNaN;
extern real32_T rtInfF;
extern real32_T rtMinusInfF;
extern real32_T rtNaNF;
static boolean_T rtIsInf(real_T value);
static boolean_T rtIsInfF(real32_T value);
static boolean_T rtIsNaN(real_T value);
static boolean_T rtIsNaNF(real32_T value);
real_T rtNaN = -(real_T)NAN;
real_T rtInf = (real_T)INFINITY;
real_T rtMinusInf = -(real_T)INFINITY;
real32_T rtNaNF = -(real32_T)NAN;
real32_T rtInfF = (real32_T)INFINITY;
real32_T rtMinusInfF = -(real32_T)INFINITY;

/* Return rtNaN needed by the generated code. */
static real_T rtGetNaN(void)
{
  return rtNaN;
}

/* Return rtNaNF needed by the generated code. */
static real32_T rtGetNaNF(void)
{
  return rtNaNF;
}

/* Test if value is infinite */
static boolean_T rtIsInf(real_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if single-precision value is infinite */
static boolean_T rtIsInfF(real32_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if value is not a number */
static boolean_T rtIsNaN(real_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

/* Test if single-precision value is not a number */
static boolean_T rtIsNaNF(real32_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

/* Function for MATLAB Function: '<Root>/MATLAB Function' */
static real_T norm(const real_T x[3])
{
  real_T absxk;
  real_T scale;
  real_T t;
  real_T y;
  scale = 3.3121686421112381E-170;
  absxk = fabs(x[0]);
  if (absxk > 3.3121686421112381E-170) {
    y = 1.0;
    scale = absxk;
  } else {
    t = absxk / 3.3121686421112381E-170;
    y = t * t;
  }

  absxk = fabs(x[1]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  absxk = fabs(x[2]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  return scale * sqrt(y);
}

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2(tmp, tmp_0);
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

/* Model step function */
void TRIAD_step(void)
{
  real_T b2[9];
  real_T n2_0[9];
  real_T rtb_R_n2b[9];
  real_T c[3];
  real_T n2[3];
  real_T t2_b[3];
  real_T t2_n[3];
  real_T b2_0;
  real_T b2_idx_0;
  real_T b2_idx_1;
  real_T c_tmp;
  real_T c_tmp_0;
  real_T c_tmp_1;
  real_T n1_idx_0;
  real_T n1_idx_1;
  real_T n1_idx_2;
  real_T pData_idx_0;
  real_T pData_idx_1;
  real_T pData_idx_1_0;
  real_T pData_idx_1_tmp;
  real_T pData_idx_2;
  real_T pData_idx_2_0;
  real_T pData_idx_4;
  real_T pData_idx_6;
  real_T pData_idx_7;
  real_T pData_idx_7_0;
  real_T pData_idx_7_tmp;
  real_T pData_idx_8;
  real_T pData_idx_8_0;
  real_T pData_tmp;
  real_T pData_tmp_0;
  real_T tmp;
  real_T tmp_0;
  real_T tmp_1;
  int32_T i;
  int32_T i_0;
  int32_T n2_tmp;
  int32_T rtb_R_n2b_tmp;

  /* MATLAB Function: '<Root>/MATLAB Function' incorporates:
   *  Inport: '<Root>/b1'
   *  Inport: '<Root>/b2'
   *  Inport: '<Root>/n1'
   *  Inport: '<Root>/n2'
   */
  pData_idx_7_tmp = norm(rtU.n1);
  c_tmp = norm(rtU.n2);
  c_tmp_0 = norm(rtU.b1);
  c_tmp_1 = norm(rtU.b2);
  n1_idx_0 = rtU.n1[0] / pData_idx_7_tmp;
  n2[0] = rtU.n2[0] / c_tmp;
  t2_n[0] = rtU.b1[0] / c_tmp_0;
  b2_0 = rtU.b2[0] / c_tmp_1;
  b2_idx_0 = b2_0;
  b2[0] = b2_0;
  n1_idx_1 = rtU.n1[1] / pData_idx_7_tmp;
  n2[1] = rtU.n2[1] / c_tmp;
  t2_n[1] = rtU.b1[1] / c_tmp_0;
  b2_0 = rtU.b2[1] / c_tmp_1;
  b2_idx_1 = b2_0;
  b2[1] = b2_0;
  n1_idx_2 = rtU.n1[2] / pData_idx_7_tmp;
  n2[2] = rtU.n2[2] / c_tmp;
  t2_n[2] = rtU.b1[2] / c_tmp_0;
  b2_0 = rtU.b2[2] / c_tmp_1;
  b2[2] = b2_0;
  c_tmp = b2_idx_1 * t2_n[2] - t2_n[1] * b2_0;
  c[0] = c_tmp;
  c_tmp_0 = t2_n[0] * b2_0 - b2_idx_0 * t2_n[2];
  c[1] = c_tmp_0;
  c_tmp_1 = b2_idx_0 * t2_n[1] - t2_n[0] * b2_idx_1;
  c[2] = c_tmp_1;
  pData_idx_7_tmp = norm(c);
  t2_b[0] = c_tmp / pData_idx_7_tmp;
  t2_b[1] = c_tmp_0 / pData_idx_7_tmp;
  t2_b[2] = c_tmp_1 / pData_idx_7_tmp;
  c_tmp = n2[1] * n1_idx_2 - n1_idx_1 * n2[2];
  c[0] = c_tmp;
  c_tmp_0 = n1_idx_0 * n2[2] - n2[0] * n1_idx_2;
  c[1] = c_tmp_0;
  c_tmp_1 = n2[0] * n1_idx_1 - n1_idx_0 * n2[1];
  c[2] = c_tmp_1;
  pData_idx_7_tmp = norm(c);
  t2_n[0] = c_tmp / pData_idx_7_tmp;
  t2_n[1] = c_tmp_0 / pData_idx_7_tmp;
  t2_n[2] = c_tmp_1 / pData_idx_7_tmp;
  b2[6] = b2_idx_1 * t2_b[2] - t2_b[1] * b2_0;
  b2[7] = t2_b[0] * b2_0 - b2_idx_0 * t2_b[2];
  b2[8] = b2_idx_0 * t2_b[1] - t2_b[0] * b2_idx_1;
  n2_0[2] = n2[1] * t2_n[2] - t2_n[1] * n2[2];
  n2_0[5] = t2_n[0] * n2[2] - n2[0] * t2_n[2];
  n2_0[8] = n2[0] * t2_n[1] - t2_n[0] * n2[1];
  for (i_0 = 0; i_0 < 3; i_0++) {
    b2[i_0 + 3] = t2_b[i_0];
    n2_0[3 * i_0] = n2[i_0];
    n2_tmp = 3 * i_0 + 1;
    n2_0[n2_tmp] = t2_n[i_0];
    rtb_R_n2b[3 * i_0] = 0.0;
    rtb_R_n2b[n2_tmp] = 0.0;
    rtb_R_n2b[3 * i_0 + 2] = 0.0;
  }

  for (i_0 = 0; i_0 < 3; i_0++) {
    c_tmp = rtb_R_n2b[3 * i_0];
    n2_tmp = 3 * i_0 + 1;
    c_tmp_0 = rtb_R_n2b[n2_tmp];
    rtb_R_n2b_tmp = 3 * i_0 + 2;
    c_tmp_1 = rtb_R_n2b[rtb_R_n2b_tmp];
    for (i = 0; i < 3; i++) {
      pData_idx_7_tmp = n2_0[3 * i_0 + i];
      c_tmp += b2[3 * i] * pData_idx_7_tmp;
      c_tmp_0 += b2[3 * i + 1] * pData_idx_7_tmp;
      c_tmp_1 += b2[3 * i + 2] * pData_idx_7_tmp;
    }

    rtb_R_n2b[rtb_R_n2b_tmp] = c_tmp_1;
    rtb_R_n2b[n2_tmp] = c_tmp_0;
    rtb_R_n2b[3 * i_0] = c_tmp;
  }

  /* End of MATLAB Function: '<Root>/MATLAB Function' */

  /* Dcm2Angle: '<Root>/Direction Cosine Matrix to Rotation Angles' */
  if (-rtb_R_n2b[6] <= -1.0) {
    n1_idx_0 = -1.0;
  } else if (-rtb_R_n2b[6] >= 1.0) {
    n1_idx_0 = 1.0;
  } else {
    n1_idx_0 = -rtb_R_n2b[6];
  }

  b2_0 = asin(n1_idx_0);
  if (fabs(n1_idx_0) == 1.0) {
    b2_idx_1 = rt_atan2d_snf(-rtb_R_n2b[1], rtb_R_n2b[4]);
    b2_idx_0 = 0.0;
    n1_idx_1 = 0.0;
  } else {
    b2_idx_0 = rt_atan2d_snf(rtb_R_n2b[3], rtb_R_n2b[0]);
    n1_idx_1 = rt_atan2d_snf(rtb_R_n2b[7], rtb_R_n2b[8]);
    b2_idx_1 = 0.0;
  }

  n1_idx_0 = cos(n1_idx_1);
  n1_idx_2 = sin(n1_idx_1);
  pData_tmp_0 = cos(b2_0);
  pData_tmp = sin(b2_0);
  c_tmp_0 = 0.0 * pData_tmp;
  pData_idx_0 = c_tmp_0 + pData_tmp_0;
  c_tmp = 0.0 * pData_tmp_0;
  pData_idx_6 = c_tmp - pData_tmp;
  pData_idx_1_tmp = n1_idx_0 * 0.0;
  pData_idx_1 = (c_tmp + pData_idx_1_tmp) + n1_idx_2 * pData_tmp;
  pData_idx_4 = n1_idx_2 * 0.0 + n1_idx_0;
  pData_idx_7_tmp = 0.0 * -pData_tmp;
  pData_idx_7 = (pData_idx_7_tmp + pData_idx_1_tmp) + n1_idx_2 * pData_tmp_0;
  c_tmp_1 = -n1_idx_2 * 0.0;
  pData_idx_2 = (c_tmp + c_tmp_1) + pData_tmp * n1_idx_0;
  pData_idx_1_tmp -= n1_idx_2;
  pData_idx_8 = (pData_idx_7_tmp + c_tmp_1) + n1_idx_0 * pData_tmp_0;
  n1_idx_0 = cos(b2_idx_0);
  n1_idx_2 = sin(b2_idx_0);
  pData_idx_1_0 = c_tmp + c_tmp_0;
  pData_idx_7_0 = pData_idx_7_tmp + c_tmp;
  pData_idx_2_0 = c_tmp + pData_tmp;
  pData_idx_8_0 = pData_idx_7_tmp + pData_tmp_0;
  pData_tmp_0 = cos(b2_idx_1);
  pData_tmp = sin(b2_idx_1);
  pData_idx_7_tmp = pData_idx_6 * 0.0;
  c_tmp = pData_idx_7_0 * 0.0;
  c_tmp_0 = 0.0 * -pData_tmp;
  c_tmp_1 = 0.0 * pData_tmp_0;
  tmp = pData_idx_8_0 * 0.0;
  pData_idx_6 = fabs(rtb_R_n2b[6] - (pData_idx_0 * 0.0 + pData_idx_6));
  tmp_0 = pData_idx_7 * 0.0;
  tmp_1 = pData_idx_8 * 0.0;
  if ((((((((fabs(rtb_R_n2b[0] - ((pData_idx_0 * pData_tmp_0 + c_tmp_0) +
               pData_idx_7_tmp)) + fabs(rtb_R_n2b[3] - ((pData_idx_0 * pData_tmp
    + c_tmp_1) + pData_idx_7_tmp))) + pData_idx_6) + fabs(rtb_R_n2b[1] -
            ((pData_tmp_0 * pData_idx_1_0 - pData_tmp) + c_tmp))) + fabs
          (rtb_R_n2b[4] - ((pData_tmp * pData_idx_1_0 + pData_tmp_0) + c_tmp)))
         + fabs(rtb_R_n2b[7] - (pData_idx_1_0 * 0.0 + pData_idx_7_0))) + fabs
        (rtb_R_n2b[2] - ((pData_tmp_0 * pData_idx_2_0 + c_tmp_0) + tmp))) + fabs
       (rtb_R_n2b[5] - ((pData_tmp * pData_idx_2_0 + c_tmp_1) + tmp))) + fabs
      (rtb_R_n2b[8] - (pData_idx_2_0 * 0.0 + pData_idx_8_0)) <= (((((((fabs
             (rtb_R_n2b[0] - ((pData_idx_0 * n1_idx_0 + 0.0 * -n1_idx_2) +
               pData_idx_7_tmp)) + fabs(rtb_R_n2b[3] - ((pData_idx_0 * n1_idx_2
                + 0.0 * n1_idx_0) + pData_idx_7_tmp))) + pData_idx_6) + fabs
           (rtb_R_n2b[1] - ((n1_idx_0 * pData_idx_1 + -n1_idx_2 * pData_idx_4) +
             tmp_0))) + fabs(rtb_R_n2b[4] - ((n1_idx_2 * pData_idx_1 +
             pData_idx_4 * n1_idx_0) + tmp_0))) + fabs(rtb_R_n2b[7] -
          ((pData_idx_1 * 0.0 + pData_idx_4 * 0.0) + pData_idx_7))) + fabs
        (rtb_R_n2b[2] - ((n1_idx_0 * pData_idx_2 + -n1_idx_2 * pData_idx_1_tmp)
                         + tmp_1))) + fabs(rtb_R_n2b[5] - ((n1_idx_2 *
          pData_idx_2 + n1_idx_0 * pData_idx_1_tmp) + tmp_1))) + fabs(rtb_R_n2b
       [8] - ((pData_idx_2 * 0.0 + pData_idx_1_tmp * 0.0) + pData_idx_8))) {
    b2_idx_0 = b2_idx_1;
    n1_idx_1 = 0.0;
  }

  /* Outport: '<Root>/PhiThePsi' incorporates:
   *  Dcm2Angle: '<Root>/Direction Cosine Matrix to Rotation Angles'
   *  Gain: '<S2>/Gain'
   */
  rtY.PhiThePsi[0] = 57.295779513082323 * b2_idx_0;
  rtY.PhiThePsi[1] = 57.295779513082323 * b2_0;
  rtY.PhiThePsi[2] = 57.295779513082323 * n1_idx_1;
}

/* Model initialize function */
void TRIAD_initialize(void)
{
  /* (no initialization code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
