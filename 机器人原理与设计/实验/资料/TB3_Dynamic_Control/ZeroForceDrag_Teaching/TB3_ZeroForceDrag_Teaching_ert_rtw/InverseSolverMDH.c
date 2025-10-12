/*
 * File: InverseSolverMDH.c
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

#include "InverseSolverMDH.h"

/* Include model header file for global data */
#include "TB3_ZeroForceDrag_Teaching.h"
#include "TB3_ZeroForceDrag_Teaching_private.h"

/* Declare variables for internal data of system '<S77>/六自由度逆解（解析解）' */
B_InverseSolverMDH_T InverseSolverMDH_B;
real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  int32_T u0_0;
  int32_T u1_0;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    if (u0 > 0.0) {
      u0_0 = 1;
    } else {
      u0_0 = -1;
    }

    if (u1 > 0.0) {
      u1_0 = 1;
    } else {
      u1_0 = -1;
    }

    y = atan2(u0_0, u1_0);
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

/* Output and update for atomic system: '<S78>/MATLAB Function' */
void TB3_ZeroForceDra_MATLABFunction(void)
{
  real_T ForJudgment1;
  real_T ForJudgment1_tmp;
  real_T ForJudgment2;
  real_T s2_1;
  real_T s2_3;
  real_T theta2_4;
  int32_T i;
  int32_T j;

  /* Selector: '<S78>/Selector1' */
  memset(&InverseSolverMDH_B.Selector1[0], 0, sizeof(real_T) << 4U);
  InverseSolverMDH_B.theta2_1 = 0.0;
  InverseSolverMDH_B.theta2_2 = 0.0;
  InverseSolverMDH_B.theta2_3 = 0.0;
  theta2_4 = 0.0;
  ForJudgment1_tmp = TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[0] *
    TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[0] +
    TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[1] *
    TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[1];
  ForJudgment1 = ForJudgment1_tmp - 542.88999999999987;
  if ((!(ForJudgment1_tmp - 542.88999999999987 < -1.0E-6)) && ((ForJudgment1_tmp
        - 542.88999999999987 >= -1.0E-6) && (ForJudgment1_tmp -
        542.88999999999987 < 0.0))) {
    ForJudgment1 = 0.0;
  }

  InverseSolverMDH_B.theta1_2 = sqrt(ForJudgment1);
  ForJudgment2 = rt_atan2d_snf(TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[1],
    TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[0]);
  ForJudgment1 = ForJudgment2 - rt_atan2d_snf(-23.299999999999997,
    InverseSolverMDH_B.theta1_2);
  InverseSolverMDH_B.theta1_2 = ForJudgment2 - rt_atan2d_snf(-23.299999999999997,
    -InverseSolverMDH_B.theta1_2);

  /* Selector: '<S78>/Selector1' */
  InverseSolverMDH_B.Selector1[0] = ForJudgment1;
  InverseSolverMDH_B.Selector1[1] = ForJudgment1;
  InverseSolverMDH_B.Selector1[2] = InverseSolverMDH_B.theta1_2;
  InverseSolverMDH_B.Selector1[3] = InverseSolverMDH_B.theta1_2;
  ForJudgment2 = (TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[2] - 111.5) *
    (TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[2] - 111.5);
  ForJudgment1 = (-(ForJudgment1_tmp + ForJudgment2) + 142349.14) / -141750.0;
  if (fabs(ForJudgment1) > 1.0) {
    /* Selector: '<S78>/Selector1' */
    memset(&InverseSolverMDH_B.Selector1[0], 0, sizeof(real_T) << 4U);
  } else {
    if ((ForJudgment1 > 0.0) && (ForJudgment1 < 1.0)) {
      ForJudgment1_tmp = asin(ForJudgment1);
      InverseSolverMDH_B.theta1_2 = 141806.25 - -141750.0 * ForJudgment1;
      ForJudgment2 = InverseSolverMDH_B.theta1_2 - ForJudgment2;
      if ((!(ForJudgment2 < -1.0E-6)) && (ForJudgment2 >= -1.0E-6) &&
          (ForJudgment2 < 0.0)) {
        ForJudgment2 = 0.0;
      }

      ForJudgment2 = sqrt(ForJudgment2) * 262.5;
      s2_3 = (-270.0 - 262.5 * ForJudgment1) *
        (TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[2] - 111.5);
      s2_1 = (s2_3 - ForJudgment2 * cos(ForJudgment1_tmp)) /
        InverseSolverMDH_B.theta1_2;
      if (!(fabs(s2_1) > 1.0)) {
        if ((s2_1 > 0.0) && (s2_1 < 1.0)) {
          InverseSolverMDH_B.theta2_1 = asin(s2_1);
          InverseSolverMDH_B.theta2_2 = 3.1415926535897931 -
            InverseSolverMDH_B.theta2_1;
        } else {
          if ((s2_1 < 0.0) && (s2_1 > -1.0)) {
            InverseSolverMDH_B.theta2_1 = asin(s2_1);
            InverseSolverMDH_B.theta2_2 = -3.1415926535897931 -
              InverseSolverMDH_B.theta2_1;
          }
        }
      }

      InverseSolverMDH_B.theta1_2 = (s2_3 - ForJudgment2 * cos
        (3.1415926535897931 - ForJudgment1_tmp)) / InverseSolverMDH_B.theta1_2;
      if (!(fabs(InverseSolverMDH_B.theta1_2) > 1.0)) {
        if ((InverseSolverMDH_B.theta1_2 > 0.0) && (InverseSolverMDH_B.theta1_2 <
             1.0)) {
          InverseSolverMDH_B.theta2_3 = asin(InverseSolverMDH_B.theta1_2);
          theta2_4 = 3.1415926535897931 - InverseSolverMDH_B.theta2_3;
        } else {
          if ((InverseSolverMDH_B.theta1_2 < 0.0) &&
              (InverseSolverMDH_B.theta1_2 > -1.0)) {
            InverseSolverMDH_B.theta2_3 = asin(InverseSolverMDH_B.theta1_2);
            theta2_4 = -3.1415926535897931 - InverseSolverMDH_B.theta2_3;
          }
        }
      }

      /* Selector: '<S78>/Selector1' */
      InverseSolverMDH_B.Selector1[8] = ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[9] = 3.1415926535897931 - ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[10] = 3.1415926535897931 - ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[11] = ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[4] = InverseSolverMDH_B.theta2_2;
      InverseSolverMDH_B.Selector1[5] = theta2_4;
      InverseSolverMDH_B.Selector1[6] = InverseSolverMDH_B.theta2_1;
      InverseSolverMDH_B.Selector1[7] = InverseSolverMDH_B.theta2_3;
      InverseSolverMDH_B.Selector1[4] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[8] -= 1.5707963267948966;
      InverseSolverMDH_B.Selector1[5] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[9] -= 1.5707963267948966;
      InverseSolverMDH_B.Selector1[6] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[10] -= 1.5707963267948966;
      InverseSolverMDH_B.Selector1[7] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[11] -= 1.5707963267948966;
      for (i = 0; i < 16; i++) {
        InverseSolverMDH_B.Selector1[i] = InverseSolverMDH_B.Selector1[i] *
          180.0 / 3.1415926535897931;
      }
    }

    if ((ForJudgment1 < 0.0) && (ForJudgment1 > -1.0)) {
      ForJudgment1_tmp = asin(ForJudgment1);
      InverseSolverMDH_B.theta1_2 = (141806.25 - -141750.0 * ForJudgment1) -
        (TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[2] - 111.5) *
        (TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[2] - 111.5);
      if ((!(InverseSolverMDH_B.theta1_2 < -1.0E-6)) &&
          (InverseSolverMDH_B.theta1_2 >= -1.0E-6) &&
          (InverseSolverMDH_B.theta1_2 < 0.0)) {
        InverseSolverMDH_B.theta1_2 = 0.0;
      }

      InverseSolverMDH_B.theta1_2 = sqrt(InverseSolverMDH_B.theta1_2) * 262.5;
      ForJudgment2 = (-270.0 - 262.5 * ForJudgment1) *
        (TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[2] - 111.5);
      ForJudgment1 = 141806.25 - -141750.0 * ForJudgment1;
      s2_3 = (ForJudgment2 - InverseSolverMDH_B.theta1_2 * cos(ForJudgment1_tmp))
        / ForJudgment1;
      if (fabs(s2_3) > 1.0) {
        InverseSolverMDH_B.theta2_1 = 0.0;
        InverseSolverMDH_B.theta2_2 = 0.0;
      } else if ((s2_3 > 0.0) && (s2_3 < 1.0)) {
        InverseSolverMDH_B.theta2_1 = asin(s2_3);
        InverseSolverMDH_B.theta2_2 = 3.1415926535897931 -
          InverseSolverMDH_B.theta2_1;
      } else {
        if ((s2_3 < 0.0) && (s2_3 > -1.0)) {
          InverseSolverMDH_B.theta2_1 = asin(s2_3);
          InverseSolverMDH_B.theta2_2 = -3.1415926535897931 -
            InverseSolverMDH_B.theta2_1;
        }
      }

      ForJudgment1 = (ForJudgment2 - InverseSolverMDH_B.theta1_2 * cos
                      (-3.1415926535897931 - ForJudgment1_tmp)) / ForJudgment1;
      if (fabs(ForJudgment1) > 1.0) {
        InverseSolverMDH_B.theta2_3 = 0.0;
        theta2_4 = 0.0;
      } else if ((ForJudgment1 > 0.0) && (ForJudgment1 < 1.0)) {
        InverseSolverMDH_B.theta2_3 = asin(ForJudgment1);
        theta2_4 = 3.1415926535897931 - InverseSolverMDH_B.theta2_3;
      } else {
        if ((ForJudgment1 < 0.0) && (ForJudgment1 > -1.0)) {
          InverseSolverMDH_B.theta2_3 = asin(ForJudgment1);
          theta2_4 = -3.1415926535897931 - InverseSolverMDH_B.theta2_3;
        }
      }

      /* Selector: '<S78>/Selector1' */
      InverseSolverMDH_B.Selector1[8] = ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[9] = -3.1415926535897931 - ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[10] = -3.1415926535897931 - ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[11] = ForJudgment1_tmp;
      InverseSolverMDH_B.Selector1[4] = InverseSolverMDH_B.theta2_2;
      InverseSolverMDH_B.Selector1[5] = theta2_4;
      InverseSolverMDH_B.Selector1[6] = InverseSolverMDH_B.theta2_1;
      InverseSolverMDH_B.Selector1[7] = InverseSolverMDH_B.theta2_3;
      InverseSolverMDH_B.Selector1[4] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[8] -= 1.5707963267948966;
      InverseSolverMDH_B.Selector1[5] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[9] -= 1.5707963267948966;
      InverseSolverMDH_B.Selector1[6] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[10] -= 1.5707963267948966;
      InverseSolverMDH_B.Selector1[7] -= -1.5707963267948966;
      InverseSolverMDH_B.Selector1[11] -= 1.5707963267948966;
      for (i = 0; i < 16; i++) {
        InverseSolverMDH_B.Selector1[i] = InverseSolverMDH_B.Selector1[i] *
          180.0 / 3.1415926535897931;
      }
    }
  }

  for (j = 0; j < 4; j++) {
    i = j << 2;

    /* Selector: '<S78>/Selector1' */
    InverseSolverMDH_B.theta2_1 = InverseSolverMDH_B.Selector1[i];
    if (InverseSolverMDH_B.theta2_1 <= -180.0) {
      /* Selector: '<S78>/Selector1' */
      InverseSolverMDH_B.Selector1[i] = InverseSolverMDH_B.theta2_1 + 360.0;
    } else {
      if (InverseSolverMDH_B.theta2_1 > 180.0) {
        /* Selector: '<S78>/Selector1' */
        InverseSolverMDH_B.Selector1[i] -= 360.0;
      }
    }

    /* Selector: '<S78>/Selector1' */
    InverseSolverMDH_B.theta2_1 = InverseSolverMDH_B.Selector1[i + 1];
    if (InverseSolverMDH_B.theta2_1 <= -180.0) {
      /* Selector: '<S78>/Selector1' */
      InverseSolverMDH_B.Selector1[i + 1] = InverseSolverMDH_B.theta2_1 + 360.0;
    } else {
      if (InverseSolverMDH_B.theta2_1 > 180.0) {
        /* Selector: '<S78>/Selector1' */
        InverseSolverMDH_B.Selector1[i + 1] -= 360.0;
      }
    }

    /* Selector: '<S78>/Selector1' */
    if (InverseSolverMDH_B.Selector1[i + 2] <= -180.0) {
      InverseSolverMDH_B.Selector1[i + 2] += 360.0;
    } else {
      if (InverseSolverMDH_B.Selector1[i + 2] > 180.0) {
        InverseSolverMDH_B.Selector1[i + 2] -= 360.0;
      }
    }

    if (InverseSolverMDH_B.Selector1[i + 3] <= -180.0) {
      InverseSolverMDH_B.Selector1[i + 3] += 360.0;
    } else {
      if (InverseSolverMDH_B.Selector1[i + 3] > 180.0) {
        InverseSolverMDH_B.Selector1[i + 3] -= 360.0;
      }
    }
  }
}

/* Output and update for atomic system: '<S78>/MATLAB Function2' */
void TB3_ZeroForceDr_MATLABFunction2(void)
{
  real_T Theta;
  int32_T Theta_tmp;
  int32_T j;

  /* Selector: '<S78>/Selector1' */
  memcpy(&InverseSolverMDH_B.Theta[0], &InverseSolverMDH_B.Selector1[0], sizeof
         (real_T) << 4U);
  for (j = 0; j < 4; j++) {
    Theta_tmp = j << 2;
    Theta = InverseSolverMDH_B.Theta[Theta_tmp];
    if ((-1.0E-6 < Theta) && (Theta < 0.0)) {
      Theta = 0.0;
    } else {
      if ((Theta > 0.0) && (Theta < 1.0E-6)) {
        Theta = 0.0;
      }
    }

    InverseSolverMDH_B.THETA[Theta_tmp] = Theta;
    InverseSolverMDH_B.Theta[Theta_tmp] = Theta;
    Theta = InverseSolverMDH_B.Theta[Theta_tmp + 1];
    if ((-1.0E-6 < Theta) && (Theta < 0.0)) {
      Theta = 0.0;
    } else {
      if ((Theta > 0.0) && (Theta < 1.0E-6)) {
        Theta = 0.0;
      }
    }

    InverseSolverMDH_B.THETA[Theta_tmp + 1] = Theta;
    InverseSolverMDH_B.Theta[Theta_tmp + 1] = Theta;
    Theta = InverseSolverMDH_B.Theta[Theta_tmp + 2];
    if ((-1.0E-6 < Theta) && (Theta < 0.0)) {
      Theta = 0.0;
    } else {
      if ((Theta > 0.0) && (Theta < 1.0E-6)) {
        Theta = 0.0;
      }
    }

    InverseSolverMDH_B.THETA[Theta_tmp + 2] = Theta;
    InverseSolverMDH_B.Theta[Theta_tmp + 2] = Theta;
    Theta = InverseSolverMDH_B.Theta[Theta_tmp + 3];
    if ((-1.0E-6 < Theta) && (Theta < 0.0)) {
      Theta = 0.0;
    } else {
      if ((Theta > 0.0) && (Theta < 1.0E-6)) {
        Theta = 0.0;
      }
    }

    InverseSolverMDH_B.THETA[Theta_tmp + 3] = Theta;
    InverseSolverMDH_B.Theta[Theta_tmp + 3] = Theta;
  }
}

/* Output and update for atomic system: '<S77>/六自由度逆解（解析解）' */
void InverseSolverMDH(void)
{
  /* MATLAB Function: '<S78>/MATLAB Function' */
  TB3_ZeroForceDra_MATLABFunction();

  /* MATLAB Function: '<S78>/MATLAB Function2' */
  TB3_ZeroForceDr_MATLABFunction2();

  /* Selector: '<S78>/Selector1' */
  InverseSolverMDH_B.Selector1[0] = InverseSolverMDH_B.THETA[0];
  InverseSolverMDH_B.Selector1[1] = InverseSolverMDH_B.THETA[4];
  InverseSolverMDH_B.Selector1[2] = InverseSolverMDH_B.THETA[8];
  InverseSolverMDH_B.Selector1[3] = InverseSolverMDH_B.THETA[12];
}

/* Initialize for atomic system: '<S77>/六自由度逆解（解析解）' */
void InverseSolverMDH_initialize(void)
{
  (void) memset((void *) &InverseSolverMDH_B, 0,
                sizeof(B_InverseSolverMDH_T));
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
