/*
 * File: InverseSolverMDH.h
 *
 * Code generated for Simulink model 'TB3_ZeroForceDrag_Teaching'.
 *
 * Model version                  : 5.235
 * Simulink Coder version         : 9.4 (R2020b) 29-Jul-2020
 * C/C++ source code generated on : Sat Apr 12 10:34:38 2025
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
#ifndef TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_
#define TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "cs_udp.h"
#endif                         /* TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_ */

#include "TB3_ZeroForceDrag_Teaching_types.h"
#include "rt_defines.h"
#include "rt_nonfinite.h"

/* Block signals for system '<S77>/六自由度逆解（解析解）' */
typedef struct {
  real_T THETA[16];                    /* '<S78>/MATLAB Function2' */
  real_T Selector1[16];                /* '<S78>/Selector1' */
  real_T Theta[16];
  real_T theta1_2;
  real_T theta2_1;
  real_T theta2_2;
  real_T theta2_3;
} B_InverseSolverMDH_T;

/* Extern declarations of internal data for system '<S77>/六自由度逆解（解析解）' */
extern B_InverseSolverMDH_T InverseSolverMDH_B;
extern void InverseSolverMDH_initialize(void);
extern void TB3_ZeroForceDra_MATLABFunction(void);
extern void TB3_ZeroForceDr_MATLABFunction2(void);
extern void InverseSolverMDH(void);

#endif                                 /* RTW_HEADER_InverseSolverMDH_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
