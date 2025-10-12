/*
 * File: InverseSolverMDH.h
 *
 * Code generated for Simulink model 'TB3_PTPPTecat'.
 *
 * Model version                  : 5.295
 * Simulink Coder version         : 9.4 (R2020b) 29-Jul-2020
 * C/C++ source code generated on : Mon Apr 28 19:25:07 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_InverseSolverMDH_h_
#define RTW_HEADER_InverseSolverMDH_h_
#include <math.h>
#include <string.h>
#ifndef TB3_PTPPTecat_COMMON_INCLUDES_
#define TB3_PTPPTecat_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "cs_udp.h"
#endif                                 /* TB3_PTPPTecat_COMMON_INCLUDES_ */

#include "TB3_PTPPTecat_types.h"
#include "rt_defines.h"
#include "rt_nonfinite.h"

/* Block signals for system '<S73>/六自由度逆解（解析解）' */
typedef struct {
  real_T THETA[16];                    /* '<S75>/MATLAB Function2' */
  real_T Selector1[16];                /* '<S75>/Selector1' */
  real_T Theta[16];
  real_T theta1_2;
  real_T theta2_1;
  real_T theta2_2;
  real_T theta2_3;
} B_InverseSolverMDH_T;

/* Extern declarations of internal data for system '<S73>/六自由度逆解（解析解）' */
extern B_InverseSolverMDH_T InverseSolverMDH_B;
extern void InverseSolverMDH_initialize(void);
extern void TB3_PTPPTecat_MATLABFunction(void);
extern void TB3_PTPPTecat_MATLABFunction2(void);
extern void InverseSolverMDH(void);

#endif                                 /* RTW_HEADER_InverseSolverMDH_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
