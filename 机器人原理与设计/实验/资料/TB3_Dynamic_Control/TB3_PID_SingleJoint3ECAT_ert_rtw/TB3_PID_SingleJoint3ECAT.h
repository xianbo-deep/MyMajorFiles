/*
 * File: TB3_PID_SingleJoint3ECAT.h
 *
 * Code generated for Simulink model 'TB3_PID_SingleJoint3ECAT'.
 *
 * Model version                  : 5.199
 * Simulink Coder version         : 9.4 (R2020b) 29-Jul-2020
 * C/C++ source code generated on : Tue Apr 29 18:45:55 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_TB3_PID_SingleJoint3ECAT_h_
#define RTW_HEADER_TB3_PID_SingleJoint3ECAT_h_
#include <math.h>
#include <string.h>
#include <stddef.h>
#ifndef TB3_PID_SingleJoint3ECAT_COMMON_INCLUDES_
#define TB3_PID_SingleJoint3ECAT_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "cs_udp.h"
#endif                           /* TB3_PID_SingleJoint3ECAT_COMMON_INCLUDES_ */

#include "TB3_PID_SingleJoint3ECAT_types.h"

/* Child system includes */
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

/* Block signals (default storage) */
typedef struct {
  real_T Switch[8];                    /* '<S14>/Switch' */
  real_T KP;                           /* '<S45>/KP' */
  real_T KI;                           /* '<S45>/KI' */
  real_T Merge;                        /* '<S73>/Merge' */
  real_T Product;                      /* '<S71>/Product' */
  real_T Sum5;                         /* '<S71>/Sum5' */
  real_T out;                          /* '<S4>/Chart' */
  real_T DataStoreRead1[6];            /* '<S66>/Data Store Read1' */
  uint8_T DataTypeConversion1_e[32];   /* '<S16>/Data Type Conversion1' */
  int32_T DataTypeConversion1_l[8];    /* '<S28>/Data Type Conversion1' */
  real_T Sum1;                         /* '<S70>/Sum1' */
  uint32_T TmpSignalConversionAtCSCommUDPS[23];
  real_T Gain7;                        /* '<S45>/Gain7' */
  real_T Gain_po;                      /* '<S72>/Gain' */
  int32_T CSCommUDPRecv1_o2;           /* '<S7>/CSCommUDPRecv1' */
  int8_T CSCommUDPRecv1_o1[32];        /* '<S7>/CSCommUDPRecv1' */
  int32_T i;
} B_TB3_PID_SingleJoint3ECAT_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T ref_signal_AccFreqNorm;       /* '<S71>/ref_signal' */
  real_T UD_DSTATE;                    /* '<S74>/UD' */
  real_T DiscreteTimeIntegrator_DSTATE;/* '<S70>/Discrete-Time Integrator' */
  real_T CSCommUDPRecv1_DSTATE[100];   /* '<S7>/CSCommUDPRecv1' */
  real_T CSCommUDPSend_DSTATE[100];    /* '<S6>/CSCommUDPSend' */
  real_T SendGUI_params[4];            /* '<Root>/Data Store Memory' */
  real_T JointIncPos[6];               /* '<Root>/Data Store Memory10' */
  uint16_T temporalCounter_i1;         /* '<S4>/Chart' */
  uint8_T Output_DSTATE;               /* '<S8>/Output' */
  uint8_T Output_DSTATE_b;             /* '<S9>/Output' */
  uint8_T is_active_c2_TB3_PID_SingleJoin;/* '<S4>/Chart' */
  uint8_T is_c2_TB3_PID_SingleJoint3ECAT;/* '<S4>/Chart' */
  boolean_T PTX;                       /* '<Root>/消息使能' */
} DW_TB3_PID_SingleJoint3ECAT_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T Gain14;                 /* '<S45>/Gain14' */
  const real_T Gain4;                  /* '<S73>/Gain4' */
  const real_T u;                      /* '<S71>/限幅' */
  const real_T Constant;               /* '<S47>/Constant' */
} ConstB_TB3_PID_SingleJoint3EC_T;

/* Real-time Model Data Structure */
struct tag_RTM_TB3_PID_SingleJoint3E_T {
  const char_T *errorStatus;
};

/* Block signals (default storage) */
extern B_TB3_PID_SingleJoint3ECAT_T TB3_PID_SingleJoint3ECAT_B;

/* Block states (default storage) */
extern DW_TB3_PID_SingleJoint3ECAT_T TB3_PID_SingleJoint3ECAT_DW;
extern const ConstB_TB3_PID_SingleJoint3EC_T TB3_PID_SingleJoint3ECAT_ConstB;/* constant block i/o */

/*
 * Exported States
 *
 * Note: Exported states are block states with an exported global
 * storage class designation.  Code generation will declare the memory for these
 * states and exports their symbols.
 *
 */
extern real_T Send_GUIdata[21];        /* '<Root>/Data Store Memory1' */
extern real_T GUIcomd;                 /* '<Root>/Data Store Memory19' */
extern real_T JointAbsPos[14];         /* '<Root>/Data Store Memory2' */
extern real_T JointVeloc[14];          /* '<Root>/Data Store Memory3' */
extern real_T JointTorque[14];         /* '<Root>/Data Store Memory4' */
extern real_T PosXYZ[14];              /* '<Root>/Data Store Memory5' */
extern real_T Jdata[42];               /* '<Root>/Data Store Memory6' */
extern real_T TorqueJointSensor[6];    /* '<Root>/Data Store Memory9' */
extern real32_T SixAxisForceSensor[6]; /* '<Root>/Data Store Memory8' */
extern uint32_T Ethercomd[15];         /* '<Root>/Data Store Memory20' */
extern uint32_T Etherfeed[12];         /* '<Root>/Data Store Memory21' */
extern uint32_T Gripper[4];            /* '<Root>/Data Store Memory7' */

/* Model entry point functions */
extern void TB3_PID_SingleJoint3ECAT_initialize(void);
extern void TB3_PID_SingleJoint3ECAT_step(void);
extern void TB3_PID_SingleJoint3ECAT_terminate(void);

/* Real-time Model object */
extern RT_MODEL_TB3_PID_SingleJoint3_T *const TB3_PID_SingleJoint3ECAT_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S8>/Data Type Propagation' : Unused code path elimination
 * Block '<S40>/FixPt Data Type Duplicate' : Unused code path elimination
 * Block '<S41>/FixPt Data Type Duplicate1' : Unused code path elimination
 * Block '<S9>/Data Type Propagation' : Unused code path elimination
 * Block '<S42>/FixPt Data Type Duplicate' : Unused code path elimination
 * Block '<S43>/FixPt Data Type Duplicate1' : Unused code path elimination
 * Block '<S74>/Data Type Duplicate' : Unused code path elimination
 * Block '<S14>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S14>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S14>/Data Type Conversion3' : Eliminate redundant data type conversion
 * Block '<S67>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S67>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S67>/Data Type Conversion4' : Eliminate redundant data type conversion
 * Block '<S70>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S70>/Data Type Conversion2' : Eliminate redundant data type conversion
 * Block '<S70>/Data Type Conversion3' : Eliminate redundant data type conversion
 * Block '<S70>/Data Type Conversion4' : Eliminate redundant data type conversion
 * Block '<S73>/Data Type Conversion1' : Eliminate redundant data type conversion
 * Block '<S73>/Data Type Conversion2' : Eliminate redundant data type conversion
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
 * '<Root>' : 'TB3_PID_SingleJoint3ECAT'
 * '<S1>'   : 'TB3_PID_SingleJoint3ECAT/Subsystem1'
 * '<S2>'   : 'TB3_PID_SingleJoint3ECAT/上位机通信'
 * '<S3>'   : 'TB3_PID_SingleJoint3ECAT/发送关节控制命令'
 * '<S4>'   : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法'
 * '<S5>'   : 'TB3_PID_SingleJoint3ECAT/获取关节反馈数据'
 * '<S6>'   : 'TB3_PID_SingleJoint3ECAT/上位机通信/  1'
 * '<S7>'   : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2'
 * '<S8>'   : 'TB3_PID_SingleJoint3ECAT/上位机通信/广播周期'
 * '<S9>'   : 'TB3_PID_SingleJoint3ECAT/上位机通信/广播周期1'
 * '<S10>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/  1/DynamicCalculation1'
 * '<S11>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/  1/DynamicCalculation2'
 * '<S12>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Compare To Constant1'
 * '<S13>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1'
 * '<S14>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem'
 * '<S15>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem'
 * '<S16>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2'
 * '<S17>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem1'
 * '<S18>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem2'
 * '<S19>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem3'
 * '<S20>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem4'
 * '<S21>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem5'
 * '<S22>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem6'
 * '<S23>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem7'
 * '<S24>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Enabled Subsystem/Subsystem2/Subsystem8'
 * '<S25>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/GUIcmdProces'
 * '<S26>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata'
 * '<S27>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Nijie'
 * '<S28>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Zhengjie'
 * '<S29>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/夹爪打开'
 * '<S30>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/夹爪闭合'
 * '<S31>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Compare To Constant'
 * '<S32>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem'
 * '<S33>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint1'
 * '<S34>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint2'
 * '<S35>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint3'
 * '<S36>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint4'
 * '<S37>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint5'
 * '<S38>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint6'
 * '<S39>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/Subsystem2/Subsystem1/Subsystem/Jdata/Subsystem/Joint7'
 * '<S40>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/广播周期/Increment Real World'
 * '<S41>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/广播周期/Wrap To Zero'
 * '<S42>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/广播周期1/Increment Real World'
 * '<S43>'  : 'TB3_PID_SingleJoint3ECAT/上位机通信/广播周期1/Wrap To Zero'
 * '<S44>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart'
 * '<S45>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem'
 * '<S46>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/Cmdclear'
 * '<S47>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/DynamicCal'
 * '<S48>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/ModeSet'
 * '<S49>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunForwardProces'
 * '<S50>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces'
 * '<S51>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/StartProces'
 * '<S52>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/StopProces'
 * '<S53>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/ModeSet/CSPmode'
 * '<S54>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/ModeSet/CSTmode'
 * '<S55>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/ModeSet/CSVmode'
 * '<S56>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/ModeSet/PPmode'
 * '<S57>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/ModeSet/PTmode'
 * '<S58>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/ModeSet/PVmode'
 * '<S59>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunForwardProces/Compare To Constant'
 * '<S60>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunForwardProces/Enabled Subsystem12'
 * '<S61>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunForwardProces/Enabled Subsystem13'
 * '<S62>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Compare To Constant'
 * '<S63>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Enabled Subsystem1'
 * '<S64>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Subsystem1'
 * '<S65>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Subsystem1/Subsystem'
 * '<S66>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Subsystem1/Subsystem1'
 * '<S67>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Subsystem1/Subsystem1/六自由度逆解（解析解）'
 * '<S68>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Subsystem1/Subsystem1/六自由度逆解（解析解）/MATLAB Function'
 * '<S69>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Chart/RunInverseProces/Subsystem1/Subsystem1/六自由度逆解（解析解）/MATLAB Function2'
 * '<S70>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/PID_Controller'
 * '<S71>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/Subsystem'
 * '<S72>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/TorquJoint3Send'
 * '<S73>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/获取电机角度1'
 * '<S74>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/PID_Controller/Discrete Derivative1'
 * '<S75>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/获取电机角度1/Joint1'
 * '<S76>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/获取电机角度1/Joint2'
 * '<S77>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/获取电机角度1/Joint3'
 * '<S78>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/获取电机角度1/Joint4'
 * '<S79>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/获取电机角度1/Joint5'
 * '<S80>'  : 'TB3_PID_SingleJoint3ECAT/控制逻辑与算法/Enabled Subsystem/获取电机角度1/Joint6'
 */
#endif                              /* RTW_HEADER_TB3_PID_SingleJoint3ECAT_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
