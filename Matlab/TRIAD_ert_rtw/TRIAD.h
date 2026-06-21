/*
 * Sponsored License - for use in support of a program or activity
 * sponsored by MathWorks.  Not for government, commercial or other
 * non-sponsored organizational use.
 *
 * File: TRIAD.h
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

#ifndef TRIAD_h_
#define TRIAD_h_
#ifndef TRIAD_COMMON_INCLUDES_
#define TRIAD_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* TRIAD_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T b1[3];                        /* '<Root>/b1' */
  real_T b2[3];                        /* '<Root>/b2' */
  real_T n1[3];                        /* '<Root>/n1' */
  real_T n2[3];                        /* '<Root>/n2' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T PhiThePsi[3];                 /* '<Root>/PhiThePsi' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
};

/* External inputs (root inport signals with default storage) */
extern ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY rtY;

/* Model entry point functions */
extern void TRIAD_initialize(void);
extern void TRIAD_step(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'TRIAD'
 * '<S1>'   : 'TRIAD/MATLAB Function'
 * '<S2>'   : 'TRIAD/Radians to Degrees'
 */
#endif                                 /* TRIAD_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
