/*
 * File: GetAngleVelocity.c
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

#include "GetAngleVelocity.h"

/* Include model header file for global data */
#include "TB3_ZeroForceDrag_Teaching.h"
#include "TB3_ZeroForceDrag_Teaching_private.h"

/* Output and update for atomic system: '<S86>/OneOrderFilter1' */
void TB3_ZeroForceDr_OneOrderFilter1(const real_T rtu_In1[3], real_T rty_Out1[3],
  DW_OneOrderFilter1_TB3_ZeroFo_T *localDW)
{
  /* Sum: '<S101>/Sum' incorporates:
   *  Constant: '<S94>/Constant5'
   *  Product: '<S101>/Product'
   *  Sum: '<S101>/Sum1'
   *  UnitDelay: '<S101>/Unit Delay'
   */
  rty_Out1[0] = (rtu_In1[0] - localDW->UnitDelay_DSTATE[0]) * 0.1 +
    localDW->UnitDelay_DSTATE[0];

  /* Update for UnitDelay: '<S101>/Unit Delay' */
  localDW->UnitDelay_DSTATE[0] = rty_Out1[0];

  /* Sum: '<S101>/Sum' incorporates:
   *  Constant: '<S94>/Constant5'
   *  Product: '<S101>/Product'
   *  Sum: '<S101>/Sum1'
   *  UnitDelay: '<S101>/Unit Delay'
   */
  rty_Out1[1] = (rtu_In1[1] - localDW->UnitDelay_DSTATE[1]) * 0.1 +
    localDW->UnitDelay_DSTATE[1];

  /* Update for UnitDelay: '<S101>/Unit Delay' */
  localDW->UnitDelay_DSTATE[1] = rty_Out1[1];

  /* Sum: '<S101>/Sum' incorporates:
   *  Constant: '<S94>/Constant5'
   *  Product: '<S101>/Product'
   *  Sum: '<S101>/Sum1'
   *  UnitDelay: '<S101>/Unit Delay'
   */
  rty_Out1[2] = (rtu_In1[2] - localDW->UnitDelay_DSTATE[2]) * 0.1 +
    localDW->UnitDelay_DSTATE[2];

  /* Update for UnitDelay: '<S101>/Unit Delay' */
  localDW->UnitDelay_DSTATE[2] = rty_Out1[2];
}

/* System initialize for atomic system: '<S86>/获取电机角度1' */
void TB3_ZeroForceDrag_Teac_u_i_Init(void)
{
  /* SystemInitialize for Merge: '<S95>/Merge' */
  TB3_ZeroForceDrag_Teaching_B.Merge_a = 0.0;
}

/* Output and update for atomic system: '<S86>/获取电机角度1' */
void TB3_ZeroForceDrag_Teaching_u_c(void)
{
  /* Outputs for IfAction SubSystem: '<S95>/Joint3' incorporates:
   *  ActionPort: '<S104>/Action Port'
   */
  /* SwitchCase: '<S95>/Switch Case' incorporates:
   *  DataStoreRead: '<S104>/Data Store Read7'
   *  Merge: '<S95>/Merge'
   */
  TB3_ZeroForceDrag_Teaching_B.Merge_a = JointAbsPos[5];

  /* End of Outputs for SubSystem: '<S95>/Joint3' */

  /* Sum: '<S95>/Add' incorporates:
   *  Gain: '<S95>/Gain1'
   */
  TB3_ZeroForceDrag_Teaching_B.Add10 = 0.017453292519943295 *
    TB3_ZeroForceDrag_Teaching_B.Merge_a -
    TB3_ZeroForceDrag_Teachi_ConstB.Gain4_m;
}

/* System initialize for atomic system: '<S86>/获取电机角度5' */
void TB3_ZeroForceDrag_Teac_u_o_Init(void)
{
  /* SystemInitialize for Merge: '<S96>/Merge' */
  TB3_ZeroForceDrag_Teaching_B.Merge_e = 0.0;
}

/* Output and update for atomic system: '<S86>/获取电机角度5' */
void TB3_ZeroForceDrag_Teaching_u_g(void)
{
  /* Outputs for IfAction SubSystem: '<S96>/Joint1' incorporates:
   *  ActionPort: '<S108>/Action Port'
   */
  /* SwitchCase: '<S96>/Switch Case' incorporates:
   *  DataStoreRead: '<S108>/Data Store Read7'
   *  Merge: '<S96>/Merge'
   */
  TB3_ZeroForceDrag_Teaching_B.Merge_e = JointAbsPos[1];

  /* End of Outputs for SubSystem: '<S96>/Joint1' */

  /* Sum: '<S96>/Add' incorporates:
   *  Gain: '<S96>/Gain1'
   */
  TB3_ZeroForceDrag_Teaching_B.Add7 = 0.017453292519943295 *
    TB3_ZeroForceDrag_Teaching_B.Merge_e -
    TB3_ZeroForceDrag_Teachi_ConstB.Gain4_b;
}

/* System initialize for atomic system: '<S86>/获取电机角度6' */
void TB3_ZeroForceDrag_Teac_u_d_Init(void)
{
  /* SystemInitialize for Merge: '<S97>/Merge' */
  TB3_ZeroForceDrag_Teaching_B.Merge = 0.0;
}

/* Output and update for atomic system: '<S86>/获取电机角度6' */
void TB3_ZeroForceDrag_Teaching_u_gt(void)
{
  /* Outputs for IfAction SubSystem: '<S97>/Joint2' incorporates:
   *  ActionPort: '<S115>/Action Port'
   */
  /* SwitchCase: '<S97>/Switch Case' incorporates:
   *  DataStoreRead: '<S115>/Data Store Read7'
   *  Merge: '<S97>/Merge'
   */
  TB3_ZeroForceDrag_Teaching_B.Merge = JointAbsPos[3];

  /* End of Outputs for SubSystem: '<S97>/Joint2' */

  /* Sum: '<S97>/Add' incorporates:
   *  Gain: '<S97>/Gain1'
   */
  TB3_ZeroForceDrag_Teaching_B.Add13 = 0.017453292519943295 *
    TB3_ZeroForceDrag_Teaching_B.Merge - TB3_ZeroForceDrag_Teachi_ConstB.Gain4;
}

/* System initialize for atomic system: '<S86>/读取电机角速度2' */
void TB3_ZeroForceDrag_Tea_u_cs_Init(void)
{
  /* SystemInitialize for Merge: '<S98>/Merge1' */
  TB3_ZeroForceDrag_Teaching_B.Merge1_n = 0.0;
}

/* Output and update for atomic system: '<S86>/读取电机角速度2' */
void TB3_ZeroForceDrag_Teaching_u_i(void)
{
  /* Outputs for IfAction SubSystem: '<S98>/Joint3' incorporates:
   *  ActionPort: '<S122>/Action Port'
   */
  /* SwitchCase: '<S98>/Switch Case' incorporates:
   *  DataStoreRead: '<S122>/Data Store Read7'
   *  Merge: '<S98>/Merge1'
   */
  TB3_ZeroForceDrag_Teaching_B.Merge1_n = JointVeloc[5];

  /* End of Outputs for SubSystem: '<S98>/Joint3' */

  /* Gain: '<S98>/Gain3' */
  TB3_ZeroForceDrag_Teaching_B.Add13 = 0.017453292519943295 *
    TB3_ZeroForceDrag_Teaching_B.Merge1_n;
}

/* System initialize for atomic system: '<S86>/读取电机角速度3' */
void TB3_ZeroForceDrag_Teac_u_h_Init(void)
{
  /* SystemInitialize for Merge: '<S99>/Merge1' */
  TB3_ZeroForceDrag_Teaching_B.Merge1_i = 0.0;
}

/* Output and update for atomic system: '<S86>/读取电机角速度3' */
void TB3_ZeroForceDrag_Teaching_u_j(void)
{
  /* Outputs for IfAction SubSystem: '<S99>/Joint2' incorporates:
   *  ActionPort: '<S127>/Action Port'
   */
  /* SwitchCase: '<S99>/Switch Case' incorporates:
   *  DataStoreRead: '<S127>/Data Store Read7'
   *  Merge: '<S99>/Merge1'
   */
  TB3_ZeroForceDrag_Teaching_B.Merge1_i = JointVeloc[3];

  /* End of Outputs for SubSystem: '<S99>/Joint2' */

  /* Gain: '<S99>/Gain3' */
  TB3_ZeroForceDrag_Teaching_B.Add7 = 0.017453292519943295 *
    TB3_ZeroForceDrag_Teaching_B.Merge1_i;
}

/* System initialize for atomic system: '<S86>/读取电机角速度4' */
void TB3_ZeroForceDrag_Teac_u_p_Init(void)
{
  /* SystemInitialize for Merge: '<S100>/Merge1' */
  TB3_ZeroForceDrag_Teaching_B.Merge1 = 0.0;
}

/* Output and update for atomic system: '<S86>/读取电机角速度4' */
void TB3_ZeroForceDrag_Teaching_u_j0(void)
{
  /* Outputs for IfAction SubSystem: '<S100>/Joint1' incorporates:
   *  ActionPort: '<S132>/Action Port'
   */
  /* SwitchCase: '<S100>/Switch Case' incorporates:
   *  DataStoreRead: '<S132>/Data Store Read7'
   *  Merge: '<S100>/Merge1'
   */
  TB3_ZeroForceDrag_Teaching_B.Merge1 = JointVeloc[1];

  /* End of Outputs for SubSystem: '<S100>/Joint1' */

  /* Gain: '<S100>/Gain3' */
  TB3_ZeroForceDrag_Teaching_B.Add10 = 0.017453292519943295 *
    TB3_ZeroForceDrag_Teaching_B.Merge1;
}

/* System initialize for atomic system: '<S45>/GetAngleVelocity1' */
void GetAngleVelocity_Init(void)
{
  /* SystemInitialize for Atomic SubSystem: '<S86>/读取电机角速度4' */
  TB3_ZeroForceDrag_Teac_u_p_Init();

  /* End of SystemInitialize for SubSystem: '<S86>/读取电机角速度4' */

  /* SystemInitialize for Atomic SubSystem: '<S86>/读取电机角速度3' */
  TB3_ZeroForceDrag_Teac_u_h_Init();

  /* End of SystemInitialize for SubSystem: '<S86>/读取电机角速度3' */

  /* SystemInitialize for Atomic SubSystem: '<S86>/读取电机角速度2' */
  TB3_ZeroForceDrag_Tea_u_cs_Init();

  /* End of SystemInitialize for SubSystem: '<S86>/读取电机角速度2' */

  /* SystemInitialize for Atomic SubSystem: '<S86>/获取电机角度1' */
  TB3_ZeroForceDrag_Teac_u_i_Init();

  /* End of SystemInitialize for SubSystem: '<S86>/获取电机角度1' */

  /* SystemInitialize for Atomic SubSystem: '<S86>/获取电机角度5' */
  TB3_ZeroForceDrag_Teac_u_o_Init();

  /* End of SystemInitialize for SubSystem: '<S86>/获取电机角度5' */

  /* SystemInitialize for Atomic SubSystem: '<S86>/获取电机角度6' */
  TB3_ZeroForceDrag_Teac_u_d_Init();

  /* End of SystemInitialize for SubSystem: '<S86>/获取电机角度6' */
}

/* Output and update for atomic system: '<S45>/GetAngleVelocity1' */
void GetAngleVelocity(void)
{
  real_T rtb_TmpSignalConversionAtOneOrd[3];

  /* Outputs for Atomic SubSystem: '<S86>/读取电机角速度4' */
  TB3_ZeroForceDrag_Teaching_u_j0();

  /* End of Outputs for SubSystem: '<S86>/读取电机角速度4' */

  /* Outputs for Atomic SubSystem: '<S86>/读取电机角速度3' */
  TB3_ZeroForceDrag_Teaching_u_j();

  /* End of Outputs for SubSystem: '<S86>/读取电机角速度3' */

  /* Outputs for Atomic SubSystem: '<S86>/读取电机角速度2' */
  TB3_ZeroForceDrag_Teaching_u_i();

  /* End of Outputs for SubSystem: '<S86>/读取电机角速度2' */

  /* SignalConversion generated from: '<S86>/OneOrderFilter1' */
  rtb_TmpSignalConversionAtOneOrd[0] = TB3_ZeroForceDrag_Teaching_B.Add10;
  rtb_TmpSignalConversionAtOneOrd[1] = TB3_ZeroForceDrag_Teaching_B.Add7;
  rtb_TmpSignalConversionAtOneOrd[2] = TB3_ZeroForceDrag_Teaching_B.Add13;

  /* Outputs for Atomic SubSystem: '<S86>/OneOrderFilter1' */
  TB3_ZeroForceDr_OneOrderFilter1(rtb_TmpSignalConversionAtOneOrd,
    TB3_ZeroForceDrag_Teaching_B.Sum,
    &TB3_ZeroForceDrag_Teaching_DW.OneOrderFilter1);

  /* End of Outputs for SubSystem: '<S86>/OneOrderFilter1' */

  /* Outputs for Atomic SubSystem: '<S86>/获取电机角度1' */
  TB3_ZeroForceDrag_Teaching_u_c();

  /* End of Outputs for SubSystem: '<S86>/获取电机角度1' */

  /* Outputs for Atomic SubSystem: '<S86>/获取电机角度5' */
  TB3_ZeroForceDrag_Teaching_u_g();

  /* End of Outputs for SubSystem: '<S86>/获取电机角度5' */

  /* Outputs for Atomic SubSystem: '<S86>/获取电机角度6' */
  TB3_ZeroForceDrag_Teaching_u_gt();

  /* End of Outputs for SubSystem: '<S86>/获取电机角度6' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
