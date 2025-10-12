/*
 * File: GetAngleVelocity.h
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

#ifndef RTW_HEADER_GetAngleVelocity_h_
#define RTW_HEADER_GetAngleVelocity_h_
#ifndef TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_
#define TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "cs_udp.h"
#endif                         /* TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_ */

#include "TB3_ZeroForceDrag_Teaching_types.h"

/* Block states (default storage) for system '<S86>/OneOrderFilter1' */
typedef struct {
  real_T UnitDelay_DSTATE[3];          /* '<S101>/Unit Delay' */
} DW_OneOrderFilter1_TB3_ZeroFo_T;

extern void TB3_ZeroForceDr_OneOrderFilter1(const real_T rtu_In1[3], real_T
  rty_Out1[3], DW_OneOrderFilter1_TB3_ZeroFo_T *localDW);
extern void TB3_ZeroForceDrag_Teac_u_i_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u_c(void);
extern void TB3_ZeroForceDrag_Teac_u_o_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u_g(void);
extern void TB3_ZeroForceDrag_Teac_u_d_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u_gt(void);
extern void TB3_ZeroForceDrag_Tea_u_cs_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u_i(void);
extern void TB3_ZeroForceDrag_Teac_u_h_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u_j(void);
extern void TB3_ZeroForceDrag_Teac_u_p_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u_j0(void);
extern void GetAngleVelocity_Init(void);
extern void GetAngleVelocity(void);

#endif                                 /* RTW_HEADER_GetAngleVelocity_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
