/*
 * File: TB3_ZeroForceDrag_Teaching.h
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

#ifndef RTW_HEADER_TB3_ZeroForceDrag_Teaching_h_
#define RTW_HEADER_TB3_ZeroForceDrag_Teaching_h_
#include <math.h>
#include <string.h>
#include <stddef.h>
#ifndef TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_
#define TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "cs_udp.h"
#endif                         /* TB3_ZeroForceDrag_Teaching_COMMON_INCLUDES_ */

#include "TB3_ZeroForceDrag_Teaching_types.h"

/* Child system includes */
#include "Compensate.h"
#include "GetAngleVelocity.h"
#include "InverseSolverMDH.h"
#include "rt_nonfinite.h"
#include "rtGetInf.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* user code (top of header file) */
/* System '<Root>' */
/*
 * 	File: global.h
 *
 *  Created on: 2023年4月12日
 *  Author: zmx
 */
#ifndef COMDEF_H
#define COMDEF_H
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <sys/types.h>
#include <sys/socket.h>                //socket,bind,listen
#include <netinet/in.h>
#include <netinet/tcp.h>               //man 7 ip
#include <arpa/inet.h>                 //inet_addr
#include <sys/ipc.h>                   //ftok
#include <errno.h>                     //perror
#include <sys/msg.h>                   //msgget
#include <pthread.h>
#include <sys/socket.h>                //recv
#include <strings.h>
#include <sys/ioctl.h>                 //ioctl
#include <string.h>
#include <sys/stat.h>                  //open
#include <fcntl.h>
#include <signal.h>
#include <semaphore.h>                 //sem_post
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/shm.h>

/**********************************/
/*数据类型定义*/
#define int8                           signed char
#define int16                          short
#define int32                          int
#define uint8                          unsigned char
#define uint16                         unsigned short
#define uint32                         unsigned int

/*共享内存Key值路径，标识*/
#define SHM_PATH_A                     "/etc"
#define SHM_PATH_B                     "/bin"
#define SHM_FLAG_A                     'a'
#define SHM_FLAG_B                     'b'
#define SHM_Q_SIZE                     (128)

/***************************PDO配置参数***************************************/
typedef enum {
  MODEL_PP = 0x1,                      //位置曲线模式
  MODEL_PV = 0x3,                      //速度曲线模式
  MODEL_PT = 0x4,                      //力矩模式
  MODEL_BZ = 0x6,                      //回零模式
  MODEL_INP = 0x7,                     //插补位置模式
  MODEL_CSP = 0x8,                     //CSP:同步周期位置模式
  MODEL_CSV = 0x9,                     //CSV: 同步周期速度模式
  MODEL_CST = 0xa                      //CST：同步周期力矩模式
} ModelType;

typedef struct {
  uint8 cache[1024];
} ShmContext;

typedef struct shm_queue {
  int index,count;
  ShmContext shmBuf[SHM_Q_SIZE];
} ShmQueue;

#endif

/* System '<Root>' */
#define JOINTS_NUM                     3                         //支持关节数

typedef struct {
  unsigned int ctrl_word;           // Contorl word                slave_6040_00
  unsigned int status_word;         // status word                 slave_6041_00
  int actual_pos;                      // Actual motor position   slave_6064_00
  int target_pos;                     // Profile target position   slave_607a_00
  unsigned int actual_vel;             // Actual motor velocity   slave_606c_00
  unsigned int target_vel;             // Target motor velocity   slave_60ff_00
  unsigned int actual_torq;            // Torque actual value     slave_6077_00
  unsigned int target_torq;            // Target torque value      slave_6071_00
  unsigned int dig_outpus;
  unsigned int dig_inputs;
} PDOValue_Joint;

typedef struct {
  ModelType model_type;                // 控制模式
  unsigned int error;                  // 错误码
  unsigned int status;                 // 状态
  PDOValue_Joint pdo_val;              // 关节PDO配置参数
} ShmInfo_Joint;

typedef struct {
  unsigned int digit_out;              // DO1，亚信电子厂家	1，打开；2，关闭
  unsigned int digit_in;               // DI1，亚信电子厂家	1，打开；2，关闭
} ShmInfo_IO;

/* Block signals for system '<S44>/GotoPlay' */
typedef struct {
  real_T OutportBufferForOut1;         /* '<S62>/Constant3' */
} B_GotoPlay_TB3_ZeroForceDrag__T;

/* Block states (default storage) for system '<S44>/GotoPlay' */
typedef struct {
  uint32_T data_temp;                  /* '<S60>/MATLAB Function' */
  uint8_T enTRAJpoints;                /* '<S48>/Data Store Memory2' */
  uint8_T Reset;                       /* '<S48>/Data Store Memory3' */
} DW_GotoPlay_TB3_ZeroForceDrag_T;

/* Block signals (default storage) */
typedef struct {
  real_T Switch[8];                    /* '<S14>/Switch' */
  real_T DataStoreRead1_h[6];          /* '<S77>/Data Store Read1' */
  uint8_T DataTypeConversion1_fo[32];  /* '<S16>/Data Type Conversion1' */
  int32_T DataTypeConversion1_l[8];    /* '<S28>/Data Type Conversion1' */
  real_T Merge1;                       /* '<S100>/Merge1' */
  real_T Merge1_i;                     /* '<S99>/Merge1' */
  real_T Merge1_n;                     /* '<S98>/Merge1' */
  real_T Merge;                        /* '<S97>/Merge' */
  real_T Merge_e;                      /* '<S96>/Merge' */
  real_T Merge_a;                      /* '<S95>/Merge' */
  real_T Sum[3];                       /* '<S101>/Sum' */
  real_T DataStoreRead1;               /* '<S85>/Data Store Read1' */
  real_T out;                          /* '<S4>/Chart' */
  real_T Merge_h;                      /* '<S48>/Merge' */
  real_T Add10;                        /* '<S90>/Add10' */
  real_T Add7;                         /* '<S91>/Add7' */
  real_T Add13;                        /* '<S92>/Add13' */
  uint32_T DataStoreRead2[6];          /* '<S85>/Data Store Read2' */
  uint32_T TmpSignalConversionAtCSCommUDPS[23];
  int8_T CSCommUDPRecv1_o1[32];        /* '<S7>/CSCommUDPRecv1' */
  real_T Gain_f;                       /* '<S89>/Gain' */
  real_T Gain_fu;                      /* '<S88>/Gain' */
  real_T Gain_jm;                      /* '<S87>/Gain' */
  int32_T CSCommUDPRecv1_o2;           /* '<S7>/CSCommUDPRecv1' */
  int32_T i;
  uint16_T PTP;                        /* '<S85>/PTP' */
  B_GotoPlay_TB3_ZeroForceDrag__T GotoPlay;/* '<S44>/GotoPlay' */
} B_TB3_ZeroForceDrag_Teaching_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T CSCommUDPRecv1_DSTATE[100];   /* '<S7>/CSCommUDPRecv1' */
  real_T CSCommUDPSend_DSTATE[100];    /* '<S6>/CSCommUDPSend' */
  real_T JointIncPos[6];               /* '<Root>/Data Store Memory10' */
  real_T SendGUI_params[9];            /* '<Root>/Data Store Memory' */
  real_T q[3];                         /* '<S45>/Data Store Memory' */
  real_T dq[3];                        /* '<S45>/Data Store Memory1' */
  real_T Gostate;                      /* '<S4>/Chart' */
  uint16_T temporalCounter_i1;         /* '<S4>/Chart' */
  uint8_T Output_DSTATE;               /* '<S8>/Output' */
  uint8_T Output_DSTATE_g;             /* '<S9>/Output' */
  uint8_T is_active_c1_TB3_ZeroForceDrag_;/* '<S4>/Chart' */
  uint8_T is_c1_TB3_ZeroForceDrag_Teachin;/* '<S4>/Chart' */
  boolean_T PTX;                       /* '<Root>/消息使能' */
  DW_OneOrderFilter1_TB3_ZeroFo_T OneOrderFilter1;/* '<S86>/OneOrderFilter1' */
  DW_GotoPlay_TB3_ZeroForceDrag_T GotoPlay;/* '<S44>/GotoPlay' */
} DW_TB3_ZeroForceDrag_Teaching_T;

/* Invariant block signals for system '<S44>/GotoPlay' */
typedef struct {
  const real_T Constant3;              /* '<S62>/Constant3' */
} ConstB_GotoPlay_TB3_ZeroForce_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T Gain4;                  /* '<S97>/Gain4' */
  const real_T Gain4_b;                /* '<S96>/Gain4' */
  const real_T Gain4_m;                /* '<S95>/Gain4' */
  const real_T Constant;               /* '<S47>/Constant' */
  ConstB_GotoPlay_TB3_ZeroForce_T GotoPlay;/* '<S44>/GotoPlay' */
} ConstB_TB3_ZeroForceDrag_Teac_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Computed Parameter: Constant_Value_e
   * Referenced by: '<S85>/Constant'
   */
  uint16_T Constant_Value_e;
} ConstP_TB3_ZeroForceDrag_Teac_T;

/* Real-time Model Data Structure */
struct tag_RTM_TB3_ZeroForceDrag_Tea_T {
  const char_T *errorStatus;
};

/* Block signals (default storage) */
extern B_TB3_ZeroForceDrag_Teaching_T TB3_ZeroForceDrag_Teaching_B;

/* Block states (default storage) */
extern DW_TB3_ZeroForceDrag_Teaching_T TB3_ZeroForceDrag_Teaching_DW;
extern const ConstB_TB3_ZeroForceDrag_Teac_T TB3_ZeroForceDrag_Teachi_ConstB;/* constant block i/o */

/* Constant parameters (default storage) */
extern const ConstP_TB3_ZeroForceDrag_Teac_T TB3_ZeroForceDrag_Teachi_ConstP;

/*
 * Exported States
 *
 * Note: Exported states are block states with an exported global
 * storage class designation.  Code generation will declare the memory for these
 * states and exports their symbols.
 *
 */
extern real_T TorqueJointSensor[6];    /* '<Root>/Data Store Memory9' */
extern real_T Send_GUIdata[21];        /* '<Root>/Data Store Memory1' */
extern real_T GUIcomd;                 /* '<Root>/Data Store Memory19' */
extern real_T JointAbsPos[14];         /* '<Root>/Data Store Memory2' */
extern real_T JointVeloc[14];          /* '<Root>/Data Store Memory3' */
extern real_T JointTorque[14];         /* '<Root>/Data Store Memory4' */
extern real_T PosXYZ[14];              /* '<Root>/Data Store Memory5' */
extern real_T Jdata[42];               /* '<Root>/Data Store Memory6' */
extern real32_T SixAxisForceSensor[6]; /* '<Root>/Data Store Memory8' */
extern uint32_T zero[24];              /* '<Root>/Data Store Memory11' */
extern uint32_T Ethercomd[15];         /* '<Root>/Data Store Memory20' */
extern uint32_T Etherfeed[12];         /* '<Root>/Data Store Memory21' */
extern uint32_T Gripper[4];            /* '<Root>/Data Store Memory7' */
extern uint16_T ShiJiaostep;           /* '<Root>/示教' */
extern uint16_T ShiJiaoNumPoints;      /* '<Root>/示教个数' */

/* Model entry point functions */
extern void TB3_ZeroForceDrag_Teaching_initialize(void);
extern void TB3_ZeroForceDrag_Teaching_step(void);
extern void TB3_ZeroForceDrag_Teaching_terminate(void);

/* Real-time Model object */
extern RT_MODEL_TB3_ZeroForceDrag_Te_T *const TB3_ZeroForceDrag_Teaching_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S8>/Data Type Propagation' : Unused code path elimination
 * Block '<S40>/FixPt Data Type Duplicate' : Unused code path elimination
 * Block '<S41>/FixPt Data Type Duplicate1' : Unused code path elimination
 * Block '<S9>/Data Type Propagation' : Unused code path elimination
 * Block '<S42>/FixPt Data Type Duplicate' : Unused code path elimination
 * Block '<S43>/FixPt Data Type Duplicate1' : Unused code path elimination
 * Block '<S10>/Data Type Conversion13' : Eliminate redundant data type conversion
 * Block '<S14>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S14>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S14>/Data Type Conversion3' : Eliminate redundant data type conversion
 * Block '<S58>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S78>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S78>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S78>/Data Type Conversion4' : Eliminate redundant data type conversion
 * Block '<S95>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S95>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S96>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S96>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S97>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S97>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S98>/Data Type Conversion3' : Eliminate redundant data type conversion
 * Block '<S99>/Data Type Conversion3' : Eliminate redundant data type conversion
 * Block '<S100>/Data Type Conversion3' : Eliminate redundant data type conversion
 */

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
 * '<Root>' : 'TB3_ZeroForceDrag_Teaching'
 * '<S1>'   : 'TB3_ZeroForceDrag_Teaching/Subsystem1'
 * '<S2>'   : 'TB3_ZeroForceDrag_Teaching/上位机通信1'
 * '<S3>'   : 'TB3_ZeroForceDrag_Teaching/发送关节控制命令1'
 * '<S4>'   : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1'
 * '<S5>'   : 'TB3_ZeroForceDrag_Teaching/获取关节反馈数据'
 * '<S6>'   : 'TB3_ZeroForceDrag_Teaching/上位机通信1/  1'
 * '<S7>'   : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2'
 * '<S8>'   : 'TB3_ZeroForceDrag_Teaching/上位机通信1/广播周期'
 * '<S9>'   : 'TB3_ZeroForceDrag_Teaching/上位机通信1/广播周期1'
 * '<S10>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/  1/DynamicCalculation1'
 * '<S11>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/  1/DynamicCalculation2'
 * '<S12>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Compare To Constant1'
 * '<S13>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1'
 * '<S14>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem'
 * '<S15>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem'
 * '<S16>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2'
 * '<S17>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem1'
 * '<S18>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem2'
 * '<S19>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem3'
 * '<S20>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem4'
 * '<S21>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem5'
 * '<S22>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem6'
 * '<S23>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem7'
 * '<S24>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem8'
 * '<S25>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/GUIcmdProces'
 * '<S26>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata'
 * '<S27>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Nijie'
 * '<S28>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Zhengjie'
 * '<S29>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/夹爪打开'
 * '<S30>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/夹爪闭合'
 * '<S31>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Compare To Constant'
 * '<S32>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem'
 * '<S33>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint1'
 * '<S34>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint2'
 * '<S35>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint3'
 * '<S36>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint4'
 * '<S37>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint5'
 * '<S38>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint6'
 * '<S39>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint7'
 * '<S40>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/广播周期/Increment Real World'
 * '<S41>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/广播周期/Wrap To Zero'
 * '<S42>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/广播周期1/Increment Real World'
 * '<S43>'  : 'TB3_ZeroForceDrag_Teaching/上位机通信1/广播周期1/Wrap To Zero'
 * '<S44>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart'
 * '<S45>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1'
 * '<S46>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/Cmdclear'
 * '<S47>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/DynamicCal'
 * '<S48>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay'
 * '<S49>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/ModeSet'
 * '<S50>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunForwardProces'
 * '<S51>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces'
 * '<S52>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/StartProces'
 * '<S53>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/StopProces'
 * '<S54>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/Teaching_Step'
 * '<S55>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/GotoPos1'
 * '<S56>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/Playing'
 * '<S57>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/GotoPos1/Compare To Constant'
 * '<S58>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/GotoPos1/Enabled Subsystem12'
 * '<S59>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/GotoPos1/Enabled Subsystem13'
 * '<S60>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/Playing/轨迹跟踪点发送'
 * '<S61>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/Playing/轨迹跟踪点发送/Compare To Constant'
 * '<S62>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/Playing/轨迹跟踪点发送/Enabled Subsystem'
 * '<S63>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/GotoPlay/Playing/轨迹跟踪点发送/MATLAB Function'
 * '<S64>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/ModeSet/CSPmode'
 * '<S65>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/ModeSet/CSTmode'
 * '<S66>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/ModeSet/CSVmode'
 * '<S67>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/ModeSet/PPmode'
 * '<S68>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/ModeSet/PTmode'
 * '<S69>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/ModeSet/PVmode'
 * '<S70>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunForwardProces/Compare To Constant'
 * '<S71>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunForwardProces/Enabled Subsystem12'
 * '<S72>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunForwardProces/Enabled Subsystem13'
 * '<S73>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Compare To Constant'
 * '<S74>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Enabled Subsystem1'
 * '<S75>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Subsystem1'
 * '<S76>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Subsystem1/Subsystem'
 * '<S77>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Subsystem1/Subsystem1'
 * '<S78>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Subsystem1/Subsystem1/六自由度逆解（解析解）'
 * '<S79>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Subsystem1/Subsystem1/六自由度逆解（解析解）/MATLAB Function'
 * '<S80>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Chart/RunInverseProces/Subsystem1/Subsystem1/六自由度逆解（解析解）/MATLAB Function2'
 * '<S81>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Compare To Constant'
 * '<S82>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Compare To Constant1'
 * '<S83>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Compare To Constant2'
 * '<S84>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Compensate1'
 * '<S85>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Enabled Subsystem'
 * '<S86>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1'
 * '<S87>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/TorquJoint1Send'
 * '<S88>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/TorquJoint2Send'
 * '<S89>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/TorquJoint3Send'
 * '<S90>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Compensate1/Joint1'
 * '<S91>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Compensate1/Joint2'
 * '<S92>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Compensate1/Joint3'
 * '<S93>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/Enabled Subsystem/Subsystem'
 * '<S94>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/OneOrderFilter1'
 * '<S95>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度1'
 * '<S96>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度5'
 * '<S97>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度6'
 * '<S98>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度2'
 * '<S99>'  : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度3'
 * '<S100>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度4'
 * '<S101>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/OneOrderFilter1/filter2'
 * '<S102>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度1/Joint1'
 * '<S103>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度1/Joint2'
 * '<S104>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度1/Joint3'
 * '<S105>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度1/Joint4'
 * '<S106>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度1/Joint5'
 * '<S107>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度1/Joint6'
 * '<S108>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度5/Joint1'
 * '<S109>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度5/Joint2'
 * '<S110>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度5/Joint3'
 * '<S111>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度5/Joint4'
 * '<S112>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度5/Joint5'
 * '<S113>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度5/Joint6'
 * '<S114>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度6/Joint1'
 * '<S115>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度6/Joint2'
 * '<S116>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度6/Joint3'
 * '<S117>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度6/Joint4'
 * '<S118>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度6/Joint5'
 * '<S119>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/获取电机角度6/Joint6'
 * '<S120>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度2/Joint1'
 * '<S121>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度2/Joint2'
 * '<S122>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度2/Joint3'
 * '<S123>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度2/Joint4'
 * '<S124>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度2/Joint5'
 * '<S125>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度2/Joint6'
 * '<S126>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度3/Joint1'
 * '<S127>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度3/Joint2'
 * '<S128>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度3/Joint3'
 * '<S129>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度3/Joint4'
 * '<S130>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度3/Joint5'
 * '<S131>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度3/Joint6'
 * '<S132>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度4/Joint1'
 * '<S133>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度4/Joint2'
 * '<S134>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度4/Joint3'
 * '<S135>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度4/Joint4'
 * '<S136>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度4/Joint5'
 * '<S137>' : 'TB3_ZeroForceDrag_Teaching/控制逻辑与算法1/Enabled Subsystem1/GetAngleVelocity1/读取电机角速度4/Joint6'
 */
#endif                            /* RTW_HEADER_TB3_ZeroForceDrag_Teaching_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
