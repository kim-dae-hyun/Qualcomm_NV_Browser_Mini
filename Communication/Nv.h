#ifndef NV_H
#define NV_H
/*----------------------------------------------------------
                       수정이력
------------------------------------------------------------
2002.03.20    NV ITEM 추가 (454, 455, 511, 512, 513, 514, 515,
                            516, 517)
*/

/*==========================================================================

              N V    T A S K    H E A D E R    F I L E

DESCRIPTION

  This header file contains all the definitions necessary for any task
  to interface with the Non Volatile Memory task, in order to access
  the NV EEPROM to read, write, and start.

Copyright (c) 1990,1991,1992,1993,1994,1995,1996 by QUALCOMM Incorporated.
All Rights Reserved.
===========================================================================*/
/*===========================================================================

                           EDIT HISTORY FOR FILE

$Header:   Z:/Download/LGWDP/LGWDP_PVCS/Nv.h-arc   1.3   Jul 18 2000 15:23:56   jbchoi  $
   
when       who     what, where, why
--------   ---     ----------------------------------------------------------
02/28/96   ls      Changed types of RF Cal items NV_LNA_RANGE_RISE_I and
                   NV_LNA_RANGE_FALL_I to int1
02/27/96   ls      Added N1M nv item
02/26/96   ls      Increased NV_SMS_DATA_SIZ to 388
02/20/96   ls      Added RF Calibration items
01/30/96   ras     Pre-code review cleanup
12/12/95   ras     added NV_CHKPNT_ENA_F and NV_CHKPNT_DIS_F
11/29/95   ras     changed NV_SYS_SID_ONLY to NV_SYS_HOME_PREF
11/22/95   ras     added NV_HW_CONFIG. Fixed sizing of WDC.
10/31/95   ras     added #if's for initial CSS build from ref. "spooky"
10/02/95   ras     added fm_agc,fsc2,fsc2_chksum,wdc, moved lcd to fixed item.
09/18/95   ras     changed pwr_up_cnt to pwr_dwn_cnt
09/11/95   ras     added fm_lna,life_timer_g,call_timer_g, pwr_up_tmr
09/08/95   ras     added support for ALARMS, STANDING_ALARMS, DIALING_PLAN,
                   ISD_STD_PASSWD, ISD_STD_RESTRICT
09/05/95   ras     all ISS2 speed dials are 21. Added NV_FSC_I.
08/31/95   dak     Changed NV_MAX_SPEED_DIALS to be 21 in ISS2/INDIA and
                   20 in ISS2/US.
08/23/95   ras     added DIR_NAME
08/17/95   jmk     Took out the T_SP conditionally excluded stuff.  Kept in
                   the T_SP added at the same place as T_DM.
08/11/95   jmk     Added T_SP conditional compilation (exclude rex, protos, etc)
08/08/95   ras     lint cleanup, IMSI, bad pwr down structures
07/17/95   ras     added support for sms
06/11/95   ras     added support for 20 new rf & ui items
05/22/95   ras     Gemini back to 102 stored numbers
05/12/95   ras     rf item additions + NV_LCD_I - NV_BRIGHT_I
05/09/95   ras     Initial next generation nv checkin
12/17/93   jjw     Added DM address item
11/08/93   jjw     uncommented the External Port mode values
11/04/93   jjw     Fixed a boo-boo (sony_atten_2)
08/22/93   jjw     Added data services items and several other items
05/14/93   jjw     Added compile-time directive for Beta II target
05/10/93   jjw     Changed FM_RSSI to a min_max type
04/06/93   jjw     Major upgrade: Added numerous new items, changed numerous 
                   items, removed ESN from poke, disallowed changing ESN after
                   it becomes non-zero
02/05/93   jjw     Added new items: 1) FM TX power levels (8) and 2) V Battery
                   minimum and maximum values.
10/29/92    ip     Modified items: err_log, sid_acq, auto_answer,
                   auto_redial, page_set, stack_idx.  Added items:
                   unit_id, name_nam, roam_timer, freq_adj.
10/07/92    ip     Removed boot_err item.
07/18/92    ip     Release after code review and initial unit test.
07/03/92    ip     Released per CAI 2.0 plus several items changes.
04/10/92    ip     Changes after code review and per CAI Rev 1.14.
02/24/92    ip     First porting of file from brassboard to DMSS.

===========================================================================*/

/*===========================================================================
 
                           INCLUDE FILES

===========================================================================*/
#include "comdef.h"


#define TG	T_DM
#define LDP300 1

/*===========================================================================
 
                           DATA DECLARATIONS

===========================================================================*/

/*  Signals declarations.                                                  */

#define  NV_RPT_TIMER_SIG     0x0001      /* Watchdog report signal */
#define  NV_WRITE_TIMER_SIG   0x0002      /* Write timer signal */
#define  NV_CMD_Q_SIG         0x0004      /* Command queue signal */
#define  NV_ERR_LOG_SIG       0x0008      /* error log buffer siganl */

/* Reserved signals.                                                       */

#define  NV_RSVD_0010_SIG     0x0010
#define  NV_RSVD_0020_SIG     0x0020
#define  NV_RSVD_0040_SIG     0x0040
#define  NV_RSVD_0080_SIG     0x0080
#define  NV_RSVD_0100_SIG     0x0100
#define  NV_RSVD_0200_SIG     0x0200
#define  NV_RSVD_0400_SIG     0x0400
#define  NV_RSVD_0800_SIG     0x0800

/* Signals 0x1000 thru 0x8000 are system wide and defined in task.h.       */

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/*  Command codes when command is issued to the NV task.                   */

typedef enum {
  NV_READ_F,            /* Read item */
  NV_WRITE_F,           /* Write item */
  NV_PEEK_F,            /* Peek at a location */
  NV_POKE_F,            /* Poke into a location */
  NV_FREE_F,            /* Free an nv item's memory allocation */
  NV_CHKPNT_DIS_F,      /* Disable cache checkpointing for glitch recovery */
  NV_CHKPNT_ENA_F,       /* Enable cache checkpointing for glitch recovery */
//  NV_OTASP_COMMIT_F,  /* Commit (write) OTASP parameters to nv *//*SP-510*/
//#ifdef AB_ALL /*jskang 99/09/01*//*SP-510*/
//#ifdef FEATURE_OTASP_AUTH        /*SP-510*/
  NV_OTASP_AUTH_COMMIT_F,  /* Commit (write) A_KEY,SSD to nv. jskang 99/09/01 *//*SP-510*/
//#endif						/*SP-510*/	
//#endif /*AB_ALL*//*SP-510*/
//  NV_REPLACE_F,       /* Replace (overwrite) a dynamic pool item *//*SP-510*/
//  NV_INCREMENT_F,     /* Increment the rental timer item *//*SP-510*/
  NV_FUNC_ENUM_PAD = 0x7FFF     /* Pad to 16 bits on ARM *//*SP-510*/            
} nv_func_enum_type;

/*  Returned status codes for requested operation.                         */

//typedef enum {
 // NV_DONE_S,            /* Request completed okay */
 // NV_BUSY_S,            /* Request is queued */
 // NV_BADCMD_S,          /* Unrecognizable command field */
 // NV_FULL_S,            /* The NVM is full */
 // NV_FAIL_S,            /* Command failed, reason other than NVM was full */
//  NV_NOTACTIVE_S,       /* Variable was not active */
//  NV_BADPARM_S,         /* Bad parameter in command block */
 // NV_READONLY_S,        /* Parameter is write-protected and thus read only */
 // NV_BADTG_S,           /* Item not valid for Target */
 // NV_NOMEM_S,           /* free memory exhausted */
 // NV_NOTALLOC_S         /* address is not a valid allocation */
//} nv_stat_enum_type;


#define  NV_DONE_S       0     /* Request completed okay */
#define  NV_BUSY_S       1     /* Request is queued */
#define  NV_BADCMD_S     2     /* Unrecognizable command field */
#define  NV_FULL_S       3     /* The NVM is full */
#define  NV_FAIL_S       4     /* Command failed, reason other than NVM was full */
#define  NV_NOTACTIVE_S  5     /* Variable was not active */
#define  NV_BADPARM_S    6     /* Bad parameter in command block */
#define  NV_READONLY_S   7     /* Parameter is write-protected and thus read only */
#define  NV_BADTG_S      8     /* Item not valid for Target */
#define  NV_NOMEM_S      9     /* free memory exhausted */
#define  NV_NOTALLOC_S   10    /* address is not a valid allocation */
#define  NV_STAT_ENUM_PAD 0x7FFF     /* Pad to 16 bits on ARM       *//*SP-510*/
typedef WORD nv_stat_enum_type;

/*  INT16   :   16 bit signed integer   2002.03.25 by dune */
typedef signed short    int16;
typedef signed long     int32;

/* IO operation type */
typedef enum {
  NV_WRITE_IO,          /* io write operation */
  NV_READ_IO,            /* io read operation */
  NV_IO_ENUM_PAD = 0x7FFF  /* Pad to  16 bits on ARM *//*SP-510*/ 
} nv_io_enum_type;

/*  Dynamic Pool Reservation return type.  *//*SP-510*/
//typedef struct {
//  word    amount_reserved;      /* number of bytes actually reserved */
//  dword   confirmation_code;    /* confirmation code for the reservation */
//} nv_reservation_type;          /*SP-510*/

#define  NV_INVALID_CONF_CODE   0xFFFFFFFF    /*SP-510*/
#define  NV_MAX_RSVD_AMOUNT     0x01C0       /* largest valid request  *//*SP-510*/
/*=========================================================================*/

/* Enumerators of items to access.  Each command to the NV task specifies  */
/* the command type with an emumerator from the list below.                */
/* Items for all targets must be specified here, to create a consistant    */
/* numbering of items for external tools such as the PST and DM            */

typedef enum {

/*-------------------------------------------------------------------------*/

/* Electronic Serial Number.                                               */

  NV_ESN_I = 0,            /* Electronic Serial Number                     */
  NV_ESN_CHKSUM_I = 1,         /* Electronic Serial Number checksum            */

/*-------------------------------------------------------------------------*/

/* NV version numbers.                                                     */

  NV_VERNO_MAJ_I = 2,          /* NV Major version number                      */
  NV_VERNO_MIN_I = 3,          /* NV Minor version number                      */

/*-------------------------------------------------------------------------*/

/* Permanent physical station configuration parameters.                    */

  NV_SCM_I = 4,                /* SCMp                                         */
  NV_SLOT_CYCLE_INDEX_I = 5,   /* Slot cycle index                             */
  NV_MOB_CAI_REV_I = 6,        /* Mobile CAI revision number                   */
  NV_MOB_FIRM_REV_I = 7,       /* Mobile firmware revision number              */
  NV_MOB_MODEL_I = 8,          /* Mobile model                                 */
  NV_CONFIG_CHKSUM_I = 9,      /* Checksum of physical configuration parameters*/

/*-------------------------------------------------------------------------*/

/* Permanent general NAM items.  Each of these is associated with a        */
/* particular NAM (there are up to four NAMs per unit).  The NAM id is     */
/* specified in the request.  Certain analog parameters are truly          */
/* associated with the MIN, but since there is only one MIN per NAM        */
/* in analog mode they are defined as a NAM item.                          */

  NV_PREF_MODE_I = 10,          /* Digital/Analog mode preference        */ /*10*/
  NV_CDMA_PREF_SERV_I = 11,     /* CDMA preferred serving system (A/B)          */
  NV_ANALOG_PREF_SERV_I = 12,   /* Analog preferred serving system (A/B)        */

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* The NAM parameters in the block below are protected by the NAM          */
/* checksum and can only be programmed via service programming.            */
/* The NAM parameters in the block above are not protected by checksum     */
/* and may be changed by the user 'on the fly'.                            */

  NV_CDMA_SID_LOCK_I = 13,      /* CDMA SID(s) to lockout                       */
  NV_CDMA_SID_ACQ_I = 14,       /* CDMA SID to acquire                          */
  NV_ANALOG_SID_LOCK_I = 15,    /* ANALOG SID(s) to lockout                     */
  NV_ANALOG_SID_ACQ_I = 16,     /* ANALOG SID to acquire                        */
  NV_ANALOG_FIRSTCHP_I = 17,    /* Analog FIRSTCHPp                             */
  NV_ANALOG_HOME_SID_I = 18,    /* Analog HOME_SIDp                             */
  NV_ANALOG_REG_I = 19,         /* Analog registration setting                  */
  NV_PCDMACH_I = 20,            /* Primary CDMA channel   */                /*20*/
  NV_SCDMACH_I = 21,            /* Secondary CDMA channel                       */
  NV_PPCNCH_I = 22,             /* Primary PCN channel                          */
  NV_SPCNCH_I = 23,             /* Secondary PCN channel                        */
  NV_NAM_CHKSUM_I = 24,         /* NAM checksum                                 */

/*-------------------------------------------------------------------------*/

/* Authentication NAM items.  Each of these is associated with a NAM       */
/* authentication (there are up to four NAMs per unit).  The NAM id is     */
/* specified in the request.                                               */

  NV_A_KEY_I = 25,              /* Authentication A key                         */
  NV_A_KEY_CHKSUM_I = 26,       /* Authentication A key checksum                */
  NV_SSD_A_I = 27,              /* SSD_Asp                                      */
  NV_SSD_A_CHKSUM_I = 28,       /* SSD_Asp checksum                             */
  NV_SSD_B_I = 29,              /* SSD_Bsp                                      */
  NV_SSD_B_CHKSUM_I = 30,       /* SSD_Bsp checksum        */               /*30*/
  NV_COUNT_I = 31,              /* COUNTsp                                      */

/*-------------------------------------------------------------------------*/

//temp imei
NV_UE_IMEI_I																	 = 550,

/* MIN items.  Each of these is associated with a particular MIN within    */
/* the NAM (there are up to 2 MINs per NAM).  The MIN id itself is         */
/* specified in the request.  When operating in analog mode the first MIN  */
/* is the one and only meaningfull one.                                    */

  NV_MIN1_I = 32,               /* MIN1p                                        */
  NV_MIN2_I = 33,               /* MIN2p                                        */
  NV_MOB_TERM_HOME_I = 34,      /* CDMA MOB_TERM_HOMEp registration flag        */
  NV_MOB_TERM_FOR_SID_I = 35,   /* CDMA MOB_TERM_FOR_SIDp registration flag     */
  NV_MOB_TERM_FOR_NID_I = 36,   /* CDMA MOB_TERM_FOR_NIDp registration flag     */
  NV_ACCOLC_I = 37,             /* ACCOLCp                                      */
  NV_SID_NID_I = 38,            /* CDMA SID/NID pairs                           */
  NV_MIN_CHKSUM_I = 39,         /* MIN checksum                                 */

/*-------------------------------------------------------------------------*/

/* Operational NAM settings.                                               */

  NV_CURR_NAM_I = 40,           /* Current NAM     */                       /*40*/
  NV_ORIG_MIN_I = 41,           /* Call origination MIN within NAM              */
  NV_AUTO_NAM_I = 42,           /* Select NAM automatically on roaming          */
  NV_NAME_NAM_I = 43,           /* A user selectable name for each NAM          */

/*-------------------------------------------------------------------------*/

/* Semi-permanent analog registration parameters.                          */

  NV_NXTREG_I = 44,             /* NXTREGsp                                     */
  NV_LSTSID_I = 45,             /* SIDsp (last SID registered)                  */
  NV_LOCAID_I = 46,             /* LOCAIDsp                                     */
  NV_PUREG_I = 47,              /* PUREGsp                                      */

/*-------------------------------------------------------------------------*/

/* Semi-permanent CDMA registration and channel parameters.                */

  NV_ZONE_LIST_I = 48,          /* ZONE_LISTsp                                  */
  NV_SID_NID_LIST_I = 49,       /* SID_NID_LISTsp                               */
  NV_DIST_REG_I = 50,           /* Distance registration variables   */     /*50*/
  NV_LAST_CDMACH_I = 51,        /* Last CDMA channel acquired                   */

/*-------------------------------------------------------------------------*/

/* Timers, each associated with a specific NAM.                            */

  NV_CALL_TIMER_I = 52,      /* Last call time                                  */
  NV_AIR_TIMER_I = 53,       /* Air time (resettable cummulative call timer)    */
  NV_ROAM_TIMER_I = 54,      /* Roam time (resettable cummulative roam timer)   */
  NV_LIFE_TIMER_I = 55,      /* Life time (non-resettable cumm. call timer)     */

/*-------------------------------------------------------------------------*/

/* Run timer, independent of NAM.                                          */

  NV_RUN_TIMER_I = 56,       /* Run timer (time hardware has been running)      */

/*-------------------------------------------------------------------------*/

/* Memory (speed) dial numbers.                                            */

  NV_DIAL_I = 57,            /* Speed dial number                               */
  NV_STACK_I = 58,           /* Call stack number                               */
  NV_STACK_IDX_I = 59,       /* Call stack last number index                    */

/*-------------------------------------------------------------------------*/

/* Telephone pages (obsolete).                                             */

  NV_PAGE_SET_I = 60,        /* OBSOLETE Page setting     */                /*60*/
  NV_PAGE_MSG_I = 61,        /* OBSOLETE Page message and time                  */

/*-------------------------------------------------------------------------*/

/* Volumes.                                                                */

  NV_EAR_LVL_I = 62,         /* Handset ear piece volume level                  */
  NV_SPEAKER_LVL_I = 63,     /* Handsfree speaker volume level                  */
  NV_RINGER_LVL_I = 64,      /* Ringer volume level                             */
  NV_BEEP_LVL_I = 65,        /* Key beep volume level                           */

/*-------------------------------------------------------------------------*/

/* Tones.                                                                  */

  NV_CALL_BEEP_I = 66,       /* One minute call beeper select                   */
  NV_CONT_KEY_DTMF_I = 67,   /* Continuous keypad DTMF tones select             */
  NV_CONT_STR_DTMF_I = 68,   /* Continuous string (memory) DTMF tones select    */
  NV_SVC_AREA_ALERT_I = 69,  /* Service area enter/exit alert select            */
  NV_CALL_FADE_ALERT_I = 70, /* Call fade alert select     */               /*70*/

/*-------------------------------------------------------------------------*/

/* Various phone settings.                                                 */

  NV_BANNER_I = 71,          /* Idle banner to display                          */
  NV_LCD_I = 72,             /* Display brightness setting                      */
  NV_AUTO_POWER_I = 73,      /* Auto power settings (power savings)             */
  NV_AUTO_ANSWER_I = 74,     /* Auto answer setting                             */
  NV_AUTO_REDIAL_I = 75,     /* Auto redial setting                             */
  NV_AUTO_HYPHEN_I = 76,     /* Auto hyphen setting                             */
  NV_BACK_LIGHT_I = 77,      /* Backlighting manual/auto mode                   */
  NV_AUTO_MUTE_I = 78,       /* Auto radio mute setting                         */

/*-------------------------------------------------------------------------*/

/* Locks and restrictions values.                                          */

  NV_MAINTRSN_I = 79,    /* Base station maintance required reason              */
  NV_LCKRSN_P_I = 80,    /* Base station lock reason, until power cycled */ /*80*/
  NV_LOCK_I = 81,        /* Indicator of whether user locked the phone          */
  NV_LOCK_CODE_I = 82,   /* Lock code string                                    */
  NV_AUTO_LOCK_I = 83,   /* Auto lock setting                                   */
  NV_CALL_RSTRC_I = 84,  /* Call restrictions                                   */
  NV_SEC_CODE_I = 85,    /* Security code                                       */
  NV_HORN_ALERT_I = 86,  /* Horn alert setting                                  */

/*-------------------------------------------------------------------------*/

/* Error log.                                                              */

  NV_ERR_LOG_I = 87,         /* Error log                                       */

/*-------------------------------------------------------------------------*/

/* Miscellaneous items.                                                    */

  NV_UNIT_ID_I = 88,         /* Unit hardware id  (obsolete)                    */
  NV_FREQ_ADJ_I = 89,        /* Frequency adjust values  (obsolete)             */

/*-------------------------------------------------------------------------*/

/* V Battery Min/Max.   (Portable Only Item)                               */

  NV_VBATT_I = 90,           /* V battery regulator array for min/max */    /*90*/

/*-------------------------------------------------------------------------*/

/* Analog (FM) Transmit power levels                                       */

  NV_FM_TX_PWR_I = 91,       /* Analog TX power level array                     */

/*-------------------------------------------------------------------------*/

/* Frequency/temperature offset table item                                 */

  NV_FR_TEMP_OFFSET_I = 92,   

/*-------------------------------------------------------------------------*/

/* DM Port Mode (Mobiles only) NOTE: Use to be NV_EXT_PORT_MODE_I          */

  NV_DM_IO_MODE_I = 93,      /* External port (I/O) mode for DM service         */

/*-------------------------------------------------------------------------*/

/* Portable Turnaround Compensation Tables  (Portable Only)                */

  NV_CDMA_TX_LIMIT_I = 94,   /* To limit TX_GAIN_ADJ when output exceeded       */
  NV_FM_RSSI_I = 95,         /* Analog RSSI adjustment                          */
  NV_CDMA_RIPPLE_I = 96,     /* CDMA UHF Ripple Compensation                    */
  NV_CDMA_RX_OFFSET_I = 97,  /* CDMA RX Offset compensation                     */
  NV_CDMA_RX_POWER_I = 98,   /* CDMA True RX Power Table                        */
  NV_CDMA_RX_ERROR_I = 99,   /* CDMA RX Linear and Non-linear error table       */
  NV_CDMA_TX_SLOPE_1_I = 100, /* CDMA TX Gain Comp Slope Compensation tbl*/ /*100*/
  NV_CDMA_TX_SLOPE_2_I = 101, /* CDMA TX Gain Adjust Slope Compensation table    */
  NV_CDMA_TX_ERROR_I = 102,   /* CDMA TX Non-linear Error Compensation table     */
  NV_PA_CURRENT_CTL_I = 103,  /* PA Current Control table                        */
/*-------------------------------------------------------------------------*/

/* Audio Adjustment values                                                 */

  NV_SONY_ATTEN_1_I = 104,
  NV_SONY_ATTEN_2_I = 105,
  NV_VOC_GAIN_I = 106,

/*-------------------------------------------------------------------------*/

/* Spare items (2) for developer                                           */

  NV_SPARE_1_I = 107,
  NV_SPARE_2_I = 108,

/*-------------------------------------------------------------------------*/

/* Data Services items                                                     */

  NV_DATA_SRVC_STATE_I = 109,   /* Data Service(Task) Enabled/Disabled           */
  NV_DATA_IO_MODE_I = 110,      /* External port (I/O) mode for Data svc */ /*110*/
  NV_IDLE_DATA_TIMEOUT_I = 111, /* Data service idle time in seconds             */

/*-------------------------------------------------------------------------*/

/* Maximum TX adjustment                                                   */

  NV_MAX_TX_ADJ_I = 112,

/*-------------------------------------------------------------------------*/

/* Initial Muting Modes                                                    */

  NV_INI_MUTE_I = 113,

/*-------------------------------------------------------------------------*/

/* Factory free format test buffer                                         */

  NV_FACTORY_INFO_I = 114,

/*-------------------------------------------------------------------------*/

/* Additional Sony Attenuation values                                      */

  NV_SONY_ATTEN_3_I = 115,
  NV_SONY_ATTEN_4_I = 116,
  NV_SONY_ATTEN_5_I = 117,

/*-------------------------------------------------------------------------*/

/* DM address item (for multi-drop HDLC)                                   */

  NV_DM_ADDR_I = 118,
  NV_CDMA_PN_MASK_I = 119,
  NV_SEND_TIMEOUT_I = 120,                                                  /*120*/

/*-------------------------------------------------------------------------*/
/* MSM2P and beyond NV items. */

  NV_FM_AGC_SET_VS_PWR_I = 121,        /* FM TX_AGC_ADJ setting vs power         */
  NV_FM_AGC_SET_VS_FREQ_I = 122,       /* FM TX_AGC_ADJ setting vs frequency     */
  NV_FM_AGC_SET_VS_TEMP_I = 123,       /* FM TX_AGC_ADJ setting vs temperature   */
                                 
  NV_FM_EXP_HDET_VS_PWR_I = 124,       /* FM expected HDET reading vs power      */
  NV_FM_ERR_SLP_VS_PWR_I = 125,        /* FM HDET error slope vs power           */
  NV_FM_FREQ_SENSE_GAIN_I = 126,       /* deviation adj. trim                    */

  NV_CDMA_RX_LIN_OFF_0_I = 127,        /* CDMA Rx linearizer offset              */
  NV_CDMA_RX_LIN_SLP_I = 128,          /* CDMA Rx linearizer slope               */

  NV_CDMA_RX_COMP_VS_FREQ_I = 129,     /* CDMA Rx gain comp vs frequency         */
  NV_CDMA_TX_COMP_VS_FREQ_I = 130,     /* CDMA Tx gain comp vs frequency */ /*130*/
  NV_CDMA_TX_COMP_VS_VOLT_I = 131,     /* CDMA Tx gain comp vs voltage           */

  NV_CDMA_TX_LIN_MASTER_OFF_0_I = 132, /* CDMA Tx linearizer master offset       */
  NV_CDMA_TX_LIN_MASTER_SLP_I = 133,   /* CDMA Tx linearizer master slope        */
  NV_CDMA_TX_LIN_VS_TEMP_I = 134,      /* CDMA Tx linearizer trim vs temp        */
  NV_CDMA_TX_LIN_VS_VOLT_I = 135,      /* CDMA Tx linearizer trim vs voltage     */                                          

  NV_CDMA_TX_LIM_VS_TEMP_I = 136,      /* CDMA Tx power limit vs temperature     */
  NV_CDMA_TX_LIM_VS_VOLT_I = 137,      /* CDMA Tx power limit vs voltage         */
  NV_CDMA_TX_LIM_VS_FREQ_I = 138,      /* CDMA Tx power limit vs frequency       */
  NV_CDMA_EXP_HDET_VS_AGC_I = 139,     /* CDMA expected HDET reading vs AGC PDM  */
  NV_CDMA_ERR_SLP_VS_HDET_I = 140,  /*CDMA HDET err slope vs HDET reading*/ /*140*/

  NV_THERM_I = 141,                    /* RF & LCD temp. based compensation      */
  NV_VBATT_PA_I = 142,                 /* RF comp. based on voltage              */
  NV_HDET_OFF_I = 143,                 /* ADC HDET reading offset                */
  NV_HDET_SPN_I = 144,                 /* ADC HDET reading span                  */
  NV_ONETOUCH_DIAL_I = 145,            /* ena/dis UI one touch dialing           */

  NV_FM_AGC_ADJ_VS_FREQ_I = 146,
  NV_FM_AGC_ADJ_VS_TEMP_I = 147,
  NV_RF_CONFIG_I = 148,
  NV_R1_RISE_I = 149,
  NV_R1_FALL_I = 150,                                                       /*150*/
  NV_R2_RISE_I = 151,                                                
  NV_R2_FALL_I = 152,
  NV_R3_RISE_I = 153,
  NV_R3_FALL_I = 154,

  NV_PA_RANGE_STEP_CAL_I = 155,
  NV_LNA_RANGE_POL_I = 156,
  NV_LNA_RANGE_RISE_I = 157,
  NV_LNA_RANGE_FALL_I = 158,
  NV_LNA_RANGE_OFFSET_I = 159,

  NV_POWER_CYCLES_I = 160,                                                  /*160*/
  NV_ALERTS_LVL_I = 161,
  NV_ALERTS_LVL_SHADOW_I = 162,
  NV_RINGER_LVL_SHADOW_I = 163,
  NV_BEEP_LVL_SHADOW_I = 164,
  NV_EAR_LVL_SHADOW_I = 165,
  NV_TIME_SHOW_I = 166,
  NV_MESSAGE_ALERT_I = 167,
  NV_AIR_CNT_I = 168,
  NV_ROAM_CNT_I = 169,
  NV_LIFE_CNT_I = 170,                                                      /*170*/
  NV_SEND_PIN_I = 171,
  NV_AUTO_ANSWER_SHADOW_I = 172,
  NV_AUTO_REDIAL_SHADOW_I = 173,
  NV_SMS_I = 174,
  NV_SMS_DM_I = 175,
  NV_IMSI_MCC_I = 176,
  NV_IMSI_11_12_I = 177,
  NV_DIR_NUMBER_I = 178,
  NV_VOICE_PRIV_I = 179,
  NV_SPARE_B1_I = 180,                                                      /*180*/
  NV_SPARE_B2_I = 181, 
  NV_SPARE_W1_I = 182,                         
  NV_SPARE_W2_I = 183,
  NV_FSC_I = 184,
  NV_ALARMS_I = 185,
  NV_STANDING_ALARM_I = 186,
  NV_ISD_STD_PASSWD_I = 187,
  NV_ISD_STD_RESTRICT_I = 188,
  NV_DIALING_PLAN_I = 189,
  NV_FM_LNA_CTL_I = 190,                                                    /*190*/
  NV_LIFE_TIMER_G_I = 191,
  NV_CALL_TIMER_G_I = 192,                    
  NV_PWR_DWN_CNT_I = 193,
  NV_FM_AGC_I = 194,
  NV_FSC2_I = 195,
  NV_FSC2_CHKSUM_I = 196,
  NV_WDC_I = 197,
  NV_HW_CONFIG_I = 198,

/*-------------------------------------------------------------------------*/
/* MSM2P and beyond NV items. (continued)  */

  NV_CDMA_RX_LIN_VS_TEMP_I = 199,            /* CDMA Rx linearizer vs temperature*/
  NV_CDMA_ADJ_FACTOR_I = 200,                /* CDMA adjustment factor */   /*200*/
  NV_CDMA_TX_LIM_BOOSTER_OFF_I = 201,
  NV_CDMA_RX_SLP_VS_TEMP_I = 202,            
  NV_CDMA_TX_SLP_VS_TEMP_I = 203,
  NV_PA_RANGE_VS_TEMP_I = 204,
  NV_LNA_SWITCH_VS_TEMP_I = 205,
  NV_FM_EXP_HDET_VS_TEMP_I = 206,
  NV_N1M_I = 207,  

/*-------------------------------------------------------------------------*/
/* TMSI NAM parameters and extensions.                                     */

  NV_IMSI_I = 208,                        /* OBSOLETE InternationaMobileStationID*/
  NV_IMSI_ADDR_NUM_I = 209,                  /* Length of IMSI                   */
  NV_ASSIGNING_TMSI_ZONE_LEN_I = 210,        /* TMSI_ZONE_LENs-p  */        /*210*/
  NV_ASSIGNING_TMSI_ZONE_I = 211,            /* TMSI_ZONEs-p                     */
  NV_TMSI_CODE_I = 212,                      /* TMSI_CODEs-p                     */
  NV_TMSI_EXP_I = 213,                       /* TMSI expiration time             */
  NV_HOME_PCS_FREQ_BLOCK_I = 214,            /* Subscriber's home block          */
  NV_DIR_NUMBER_PCS_I = 215,                 /* Directory number, PCS format     */

/*-------------------------------------------------------------------------*/
/* Roaming List and MRU Table.                                             */

  NV_ROAMING_LIST_I = 216,                   /* The roaming list                 */
  NV_MRU_TABLE_I = 217,                      /* Most recently used channels      */
                                       /*  NOTE: This item is obsolete     */

/*-------------------------------------------------------------------------*/

  NV_REDIAL_I = 218,                 /* Last number redial                       */
  NV_OTKSL_I = 219,                  /* One-time keypad subsidy lock             */
  NV_TIMED_PREF_MODE_I = 220,        /* To allow analog-only operation */   /*220*/

/*-------------------------------------------------------------------------*/

  NV_RINGER_TYPE_I = 221,            /* Ringer type setting                      */
  NV_ANY_KEY_ANSWER_I = 222,         /* Answer call with any key                 */
  NV_BACK_LIGHT_HFK_I = 223,         /* Hands Free Kit backlight setting         */
  NV_RESTRICT_GLOBAL_I = 224,        /* Global phone book restriction            */
  NV_KEY_SOUND_I = 225,              /* Type of keypress sound emitted           */
  NV_DIALS_SORTING_METHOD_I = 226,   /* Phone book sorting method                */
  NV_LANGUAGE_SELECTION_I = 227,     /* Language for user interface              */
  NV_MENU_FORMAT_I = 228,            /* Type of user interface menus             */

/*-------------------------------------------------------------------------*/

  NV_RINGER_SPKR_LVL_I = 229,        /* External speaker ringer volume           */
  NV_BEEP_SPKR_LVL_I = 230,          /* External speaker key beep volume */ /*230*/

/*-------------------------------------------------------------------------*/

  NV_MRU2_TABLE_I = 231,             /* New format, Most Recently Used channels  */
  NV_VIBRATOR_I = 232,               /* Use vibrator instead of ringer           */
  NV_FLIP_ANSWERS_I = 233,           /* Opening clamshell answers call           */

/*-------------------------------------------------------------------------*/

  NV_DIAL_RESTRICT_LVLS_I = 234,     /* ISS2 dialing restriction levels          */
  NV_DIAL_STATE_TABLE_LEN_I = 235,   /* Number elements in state table           */
  NV_DIAL_STATE_TABLE_I = 236,       /* ISS2 dialing plan state table            */

/*-------------------------------------------------------------------------*/

  NV_VOICE_PRIV_ALERT_I = 237,       /* Voice privacy alert for TGP              */

/*-------------------------------------------------------------------------*/

  NV_IP_ADDRESS_I = 238,             /* IP/Port address  (obsolete)              */
  NV_CURR_GATEWAY_I = 239,           /* Last active IP address (obsolete)        */

/*-------------------------------------------------------------------------*/

  NV_DATA_QNC_ENABLED_I = 240,       /* QNC enabled flag                 */ /*240*/
  NV_DATA_SO_SET_I = 241,            /* Which Service Option set is in effect    */

/*-------------------------------------------------------------------------*/

  NV_UP_LINK_INFO_I = 242,           /* IP addresses and key data                */
  NV_UP_PARMS_I = 243,               /* Current gateway, alert state, etc.       */
  NV_UP_CACHE_I = 244,               /* The Unwired Planet cache                 */

/*-------------------------------------------------------------------------*/

  NV_ELAPSED_TIME_I = 245,           /* Timer for formal test use                */

/*-------------------------------------------------------------------------*/

  NV_PDM2_I = 246,                   /* For RF Cal use                           */
  NV_RX_AGC_MINMAX_I = 247,          /* Receiver AGC min-max                     */
  NV_VBATT_AUX_I = 248,              /* Auxillary VBATT min-max                  */

  NV_DTACO_CONTROL_I = 249,            /* DTACO enabled/disabled control         */
  NV_DTACO_INTERDIGIT_TIMEOUT_I = 250, /* DTACO interdigit timeout       */ /*250*/

  NV_PDM1_I = 251,                   /* For RF Cal use                           */
  NV_BELL_MODEM_I = 252,             /* Flag for ISS2                            */

  NV_PDM1_VS_TEMP_I = 253,           /* For RF Cal use                           */
  NV_PDM2_VS_TEMP_I = 254,           /* For RF Cal use                           */

/*-------------------------------------------------------------------------*/

  NV_SID_NID_LOCK_I = 255,           /* CDMA SID(s) and NID(s) to lockout        */
  NV_PRL_ENABLED_I = 256,            /* If the roaming list is enabled or not    */
  NV_ROAMING_LIST_683_I = 257,       /* IS-683-A format roaming list             */  
  NV_SYSTEM_PREF_I = 258,            /* System Preference, per NAM               */
  NV_HOME_SID_NID_I = 259,           /* "Home" SID/NID list                      */
  NV_OTAPA_ENABLED_I = 260,          /* Whether OTAPA is enabled, per NAM*/ /*260*/
  NV_NAM_LOCK_I = 261,               /* SPASM protection per NAM                 */
  NV_IMSI_T_S1_I = 262,              /* True IMSI - MIN1                         */
  NV_IMSI_T_S2_I = 263,              /* True IMSI - MIN2                         */
  NV_IMSI_T_MCC_I = 264,             /* True IMSI - MCC                          */
  NV_IMSI_T_11_12_I = 265,           /* True IMSI - 11th & 12th digits           */
  NV_IMSI_T_ADDR_NUM_I = 266,        /* True IMSI - Addr num                     */

/*-------------------------------------------------------------------------*/

  NV_UP_ALERTS_I = 267,              /* Unwired Planet alert records             */
  NV_UP_IDLE_TIMER_I = 268,          /* Idle time timer                          */

  NV_SMS_UTC_I = 269,                /* Specifies format of SMS time display     */
  NV_ROAM_RINGER_I = 270,            /* Specifies roam ringer on or off  */ /*270*/
  NV_RENTAL_TIMER_I = 271,           /* The rental timer item                    */
  NV_RENTAL_TIMER_INC_I = 272,       /* The rental timer increment value         */
  NV_RENTAL_CNT_I = 273,             /* The rental counter                       */
  NV_RENTAL_TIMER_ENABLED_I = 274,   /* Enables/disables the rental timer        */
  NV_FULL_SYSTEM_PREF_I = 275,       /* Controls system pref display options     */

/*-------------------------------------------------------------------------*/

  NV_BORSCHT_RINGER_FREQ_I = 276,    /* Ringer freq used for BORSCHT port (RJ-11)*/
  NV_PAYPHONE_ENABLE_I = 277,        /* Enable/disable payphone support          */
  NV_DSP_ANSWER_DET_ENABLE_I = 278,  /* Enable/disable dsp answer detection      */
  NV_EVRC_PRI_I = 279,               /* EVRC/13K priority: EVRC first, 13K first */
  NV_AFAX_CLASS_20_I = 280,          /* Obsolete item                    */ /*280*/
  NV_V52_CONTROL_I = 281,            /* V52 control option                       */
  NV_CARRIER_INFO_I = 282,           /* Bitmap and ASCII name info for carrier   */
  NV_AFAX_I = 283,                   /* Analog FAX type: end to end or class 2.0 */
  NV_SIO_PWRDWN_I = 284,             /* Distinguishes old/new UART hardware      */

/*-------------------------------------------------------------------------*/

  NV_PREF_VOICE_SO_I = 285,          /* EVRC voice service options               */

  NV_VRHFK_ENABLED_I = 286,          /* Voice recognition hands free kit enabled */
  NV_VRHFK_VOICE_ANSWER_I = 287,     /* Voice recognition voice answer           */
  NV_PDM1_VS_FREQ_I = 288,           /* For RF Cal use                           */
  NV_PDM2_VS_FREQ_I = 289,           /* For RF Cal use                           */
  NV_SMS_AUTO_DELETE_I = 290,        /* SMS auto-deletion enabled status */ /*290*/
  NV_SRDA_ENABLED_I = 291,           /* Silent redial enabled status             */
  NV_OUTPUT_UI_KEYS_I = 292,         /* Enable-disable sending UI keystrokes     */
  NV_POL_REV_TIMEOUT_I = 293,        /* Timeout for polarity reversal            */

/*-------------------------------------------------------------------------*/
 
  NV_SI_TEST_DATA_1_I = 294,         /* First stack-checker diagnostic buffer    */
  NV_SI_TEST_DATA_2_I = 295,         /* Second stack-checker diagnostic buffer   */
  NV_SPC_CHANGE_ENABLED_I = 296,     /* Enable-disable OTASP SPC change          */

  NV_DATA_MDR_MODE_I = 297,          /* Select the MDR mode                      */
  NV_DATA_PKT_ORIG_STR_I = 298,      /* Dial string for originating packet calls */

  NV_UP_KEY_I = 299,                 /* Unwired Planet access key item           */
  NV_DATA_AUTO_PACKET_DETECTION_I = 300, /* Packet data configuration item       */
  NV_AUTO_VOLUME_ENABLED_I = 301,    /* Enable-disable auto volume               */
  NV_WILDCARD_SID_I = 302,           /* Allow wildcard SID                       */
  NV_ROAM_MSG_I = 303,               /* Downloadable roaming messages            */
  NV_OTKSL_FLAG_I = 304,             /* OTKSL Flag                               */
  NV_BROWSER_TYPE_I = 305,           /* Browser identifier                       */ 
  NV_SMS_REMINDER_TONE_I = 306,      /* Reminder tone is on or off               */
   
/*-------------------------------------------------------------------------*/
  
  NV_UBROWSER_I = 307,               /* Micro browser data                       */
  NV_BTF_ADJUST_I = 308,             /* BTF adjustment value                     */
  NV_FULL_PREF_MODE_I = 309,         /* Controls pref display options            */
  NV_UP_BROWSER_WARN_I = 310,        /* Confirmation screen option       */ /*310*/
  NV_FM_HDET_ADC_RANGE_I = 311,      /* ADC range for HDET sampling (analog)     */
  NV_CDMA_HDET_ADC_RANGE_I = 312,    /* ADC range for HDET sampling (CDMA)       */
  NV_PN_ID_I = 313,                  /* PN code selection                        */
  NV_USER_ZONE_ENABLED_I = 314,      /* Enable-disable User Zone table           */
  NV_USER_ZONE_I = 315,              /* User Zone table                          */
  NV_PAP_DATA_I = 316,               /* Password Authentication Protocol data    */
  NV_DATA_DEFAULT_PROFILE_I = 317,   /* Default user AT command profile          */
  NV_PAP_USER_ID_I = 318,            /* User_ID for Password Auth. Protocol      */
  NV_PAP_PASSWORD_I = 319,           /* Actual password for PAP                  */
  NV_STA_TBYE_I = 320,               /* Num wakeup samples below thrshld */ /*320*/
  NV_STA_MIN_THR_I = 321,            /* Threshold for Rx+Ec/Io (RSSI) trigger    */
  NV_STA_MIN_RX_I = 322,             /* Threshold for Rx trigger                 */
  NV_STA_MIN_ECIO_I = 323,           /* Threshold for Rx-Only idle trigger       */
  NV_STA_PRI_I = 324,                /* Switch to AMPS PRI setting               */

/*-------------------------------------------------------------------------*/

  NV_PCS_RX_LIN_OFF_0_I = 325,       /* PCS Rx linearizer offset                 */
  NV_PCS_RX_LIN_SLP_I = 326,         /* PCS Rx linearizer slope                  */
  NV_PCS_RX_COMP_VS_FREQ_I = 327,    /* PCS Rx gain comp vs frequency            */
  NV_PCS_TX_COMP_VS_FREQ_I = 328,    /* PCS Tx gain comp vs frequency            */
  NV_PCS_TX_LIN_MASTER_OFF_0_I = 329,/* PCS Tx linearizer master offset          */
  NV_PCS_TX_LIN_MASTER_SLP_I = 330,  /* PCS Tx linearizer master slope   */ /*330*/
  NV_PCS_TX_LIN_VS_TEMP_I = 331,     /* PCS Tx linearizer trim vs temp           */
  NV_PCS_TX_LIM_VS_TEMP_I = 332,     /* PCS Tx power limit vs temperature        */
  NV_PCS_TX_LIM_VS_FREQ_I = 333,     /* PCS Tx power limit vs frequency          */
  NV_PCS_EXP_HDET_VS_AGC_I = 334,    /* PCS expected HDET reading vs AGC PDM     */
  NV_PCS_HDET_OFF_I = 335,           /* ADC HDET reading offset                  */
  NV_PCS_HDET_SPN_I = 336,           /* ADC HDET reading span                    */
  NV_PCS_R1_RISE_I = 337,            /* TX pwr lvl at which PA is stepped up     */
  NV_PCS_R1_FALL_I = 338,            /* TX pwr lvl at which PA is stepped down   */
  NV_PCS_R2_RISE_I = 339,            /* TX pwr lvl at which PA is stepped up     */
  NV_PCS_R2_FALL_I = 340,            /* TX pwr lvl at which PA stpd down */ /*340*/
  NV_PCS_R3_RISE_I = 341,            /* TX pwr lvl at which PA is stepped up     */
  NV_PCS_R3_FALL_I = 342,            /* TX pwr lvl at which PA is stepped down   */
  NV_PCS_PA_RANGE_STEP_CAL_I = 343,  /* Calibrate PA Range gain step             */
  NV_PCS_PDM1_VS_FREQ_I = 344,       /* PDM1 vs frequency compensation table     */
  NV_PCS_PDM2_VS_FREQ_I = 345,       /* PDM2 vs frequency compensation table     */
  NV_PCS_LNA_RANGE_POL_I = 346,      /* Polarity of LNA range control signal     */
  NV_PCS_LNA_RANGE_RISE_I = 347,     /* Rx pwr lvl for: LNA bypass               */
  NV_PCS_LNA_RANGE_FALL_I = 348,     /* Rx pwr lvl for: LNA turned on            */
  NV_PCS_LNA_RANGE_OFFSET_I = 349,   /* Rx pwr lvl offset when LNA is bypassed   */
  NV_PCS_RX_LIN_VS_TEMP_I = 350,     /* PCS Rx linearizer vs temperature */ /*350*/
  NV_PCS_ADJ_FACTOR_I = 351,         /* PCS adjustment factor                    */
  NV_PCS_PA_RANGE_VS_TEMP_I = 352,   /* Changes in PA_RANGE_STEP over temp       */
  NV_PCS_PDM1_VS_TEMP_I = 353,       /* TX temperature compensation using PDM1   */
  NV_PCS_PDM2_VS_TEMP_I = 354,       /* TX temperature compensation using PDM2   */
  NV_PCS_RX_SLP_VS_TEMP_I = 355,     /* Slope of RX linearizer over temperature  */
  NV_PCS_TX_SLP_VS_TEMP_I = 356,     /* Slope of TX linearizer over temperature  */
  NV_PCS_RX_AGC_MINMAX_I = 357,      /* Receiver AGC min-max                     */

/*-------------------------------------------------------------------------*/

  NV_PA_OFFSETS_I = 358,
  NV_CDMA_TX_LIN_MASTER_I = 359,     /* Obsolete tx linearizer item              */

  NV_VEXT_I = 360,                                                          /*360*/
  NV_VLCD_ADC_CNT_I = 361,
  NV_VLCD_DRVR_CNT_I = 362,
  NV_VREF_ADJ_PDM_CNT_I = 363,
  NV_IBAT_PER_LSB_I = 364,
  NV_IEXT_I = 365,
  NV_IEXT_THR_I = 366,

  NV_CDMA_TX_LIN_MASTER0_I = 367,
  NV_CDMA_TX_LIN_MASTER1_I = 368,
  NV_CDMA_TX_LIN_MASTER2_I = 369,
  NV_CDMA_TX_LIN_MASTER3_I = 370,                                           /*370*/
  NV_TIME_FMT_SELECTION_I = 371,

/*-------------------------------------------------------------------------*/

  NV_SMS_BC_SERVICE_TABLE_SIZE_I = 372,
  NV_SMS_BC_SERVICE_TABLE_I = 373,
  NV_SMS_BC_CONFIG_I = 374,
  NV_SMS_BC_USER_PREF_I = 375,

/*-------------------------------------------------------------------------*/

/* RFR3100 items */
  NV_LNA_RANGE_2_RISE_I = 376,
  NV_LNA_RANGE_2_FALL_I = 377,
  NV_LNA_RANGE_12_OFFSET_I = 378,
  NV_NONBYPASS_TIMER_I = 379,
  NV_BYPASS_TIMER_I = 380,                                                  /*380*/
  NV_IM_LEVEL1_I = 381,
  NV_IM_LEVEL2_I = 382,
  NV_CDMA_LNA_OFFSET_VS_FREQ_I = 383,
  NV_CDMA_LNA_12_OFFSET_VS_FREQ_I = 384,
  NV_AGC_PHASE_OFFSET_I = 385,
  NV_RX_AGC_MIN_11_I = 386,

/*-------------------------------------------------------------------------*/

/* Trimode - RFR3100 items */
  NV_PCS_LNA_RANGE_2_RISE_I = 387,
  NV_PCS_LNA_RANGE_2_FALL_I = 388,
  NV_PCS_LNA_RANGE_12_OFFSET_I = 389,
  NV_PCS_NONBYPASS_TIMER_I = 390,                                           /*390*/
  NV_PCS_BYPASS_TIMER_I = 391,                                              
  NV_PCS_IM_LEVEL1_I = 392,
  NV_PCS_IM_LEVEL2_I = 393,
  NV_PCS_CDMA_LNA_OFFSET_VS_FREQ_I = 394,
  NV_PCS_CDMA_LNA_12_OFFSET_VS_FREQ_I = 395,
  NV_PCS_AGC_PHASE_OFFSET_I = 396,
  NV_PCS_RX_AGC_MIN_11_I = 397,
  
  NV_RUIM_CHV_1_I = 398,                 /* Card holder verification 1 for R-UIM */
  NV_RUIM_CHV_2_I = 399,                 /* Card holder verification 2 for R-UIM */
  
  NV_GPS1_CAPABILITIES_I = 400,                          /* GPS One Capabilities */
  NV_GPS1_PDE_ADDRESS_I = 401,                        /* GPS One PDE TCP Address */ 
  //KCH--2001.08.09
  //TM520 측에서 요구함 
  NV_GPS1_ALLOWED_I = 402,   /* GPS One Position Determination Services Lock-out */
  //NV_PRL_VERSION_I	= 402,
  //--KCH
  NV_GPS1_PDE_TRANSPORT_I = 403,        /* GPS One Preferred transport mechanism */
  NV_GPS1_MOBILE_CALC_I = 404,
                      /* GPS One Mobile vs PDE based Position Calculations */

  NV_PREF_FOR_RC_I = 405,        /* IS2000 CAI radio configuration RC preference */
  NV_DS_DEFAULT_BAUD_I = 406,             /* DATA SERVICES default SIO baud rate */  
  NV_DIAG_DEFAULT_BAUD_I = 407,                    /* DIAG default SIO baud rate */                
  NV_SIO_DEV_MAP_MENU_ITEM_I = 408,
               /* Serial Device Mapper configuration menu item information */
  
  NV_TTY_I = 409,                /* Specifies whether TTY is enabled or disabled */
  NV_PA_RANGE_OFFSETS_I = 410,                                                
      /* Digitally compensate for PA gain steps in each of the 4 PA states */
  NV_TX_COMP0_I = 411,  /* For temp. and freq. compensation of the Tx linearizer */  
  
  NV_MM_SDAC_LVL_I = 412,                  /* Stereo DAC Multimedia volume level */
  NV_BEEP_SDAC_LVL_I = 413,                  /* Stereo DAC key beep volume level */
  NV_SDAC_LVL_I = 414,                                /* Stereo DAC volume level */
  NV_MM_LVL_I = 415,                          /* Handset Multimedia volume level */  
  NV_MM_LVL_SHADOW_I = 416,                   /* Headset Multimedia volume level */
  NV_MM_SPEAKER_LVL_I = 417,                      /* HFK Multimedia volume level */
  NV_MM_PLAY_MODE_I = 418,                               /* Multimedia play mode */
  NV_MM_REPEAT_MODE_I = 419,                           /* Multimedia repeat mode */
  NV_TX_COMP1_I = 420,  /* For temp. and freq. compensation of the Tx linearizer */  
  NV_TX_COMP2_I = 421,  /* For temp. and freq. compensation of the Tx linearizer */  
  NV_TX_COMP3_I = 422,  /* For temp. and freq. compensation of the Tx linearizer */
  NV_PRIMARY_DNS_I = 423,           /* Contains the IP Address of the DNS Server */  
  NV_SECONDARY_DNS_I = 424,
                    /* Contains the IP Address of the Secondary DNS Server */
  NV_DIAG_PORT_SELECT_I = 425,              /* Info for DIAG boot port selection */
  NV_GPS1_PDE_PORT_I = 426,        /* Listening port associated with PDE address */
  NV_MM_RINGER_FILE_I = 427,                       /* Multimedia ringer filename */
  NV_MM_STORAGE_DEVICE_I = 428,                      /* Multimedia file location */
  
  NV_DATA_SCRM_ENABLED_I = 429, /* Enables/disables the mobile's ability to SCRM */
  NV_RUIM_SMS_STATUS_I = 430,                                              
         /* For storing information required by R-UIM SMSS Elementary File */
  NV_PCS_TX_LIN_MASTER0_I = 431,        /* PCS Tx linearizer with internal PA=00 */
  NV_PCS_TX_LIN_MASTER1_I = 432,        /* PCS Tx linearizer with internal PA=01 */
  NV_PCS_TX_LIN_MASTER2_I = 433,        /* PCS Tx linearizer with internal PA=10 */
  NV_PCS_TX_LIN_MASTER3_I = 434,        /* PCS Tx linearizer with internal PA=11 */
                                 
  NV_PCS_PA_RANGE_OFFSETS_I = 435,                       /* PCS PA range offsets */
  NV_PCS_TX_COMP0_I = 436,        /* PCS transmit frequency compensation table 0 */  
  NV_PCS_TX_COMP1_I = 437,        /* PCS transmit frequency compensation table 1 */  
  NV_PCS_TX_COMP2_I = 438,        /* PCS transmit frequency compensation table 2 */  
  NV_PCS_TX_COMP3_I = 439,        /* PCS transmit frequency compensation table 3 */
  
  NV_DIAG_RESTART_CONFIG_I = 440, 
                       /* One-time startup configuration for DIAG services */
  
  NV_BAND_PREF_I = 441,   /* Stores the band-class preference on a per NAM basis */
  NV_ROAM_PREF_I = 442,      /* Stores the roaming preference on a per NAM basis */
  
  NV_GPS1_GPS_RF_DELAY_I = 443,                           /* GPS RF Signal Delay */
  /* The len. of time taken for a GPS signal to pass through the RF chain  */
   
  NV_GPS1_CDMA_RF_DELAY_I = 444,                         /* CDMA RF Signal Delay */
  /* The len. of time taken for a CDMA signal to pass through the RF chain */
  
  NV_PCS_ENC_BTF_I = 445,
   /* CHIPX8 delay for SYNC80M via 1900mhz PCS path in RF card, biased +25 */
  NV_CDMA_ENC_BTF_I = 446,
   /* CHIPX8 delay for SYNC80M via 800mhz CDMA path in RF card, biased +25 */
  NV_BD_ADDR_I = 447,               /* Holds the Bluetooth address of the mobile */
  NV_SUBPCG_PA_WARMUP_DELAY_I = 448,
                      /* Provides the less-than-one-PCG warm-up for the PA */
  NV_GPS1_GPS_RF_LOSS_I = 449,        /* RF Loss in GPR RF Chain in 0.1 DB Units */
  NV_DATA_TRTL_ENABLED_I = 450, 
                        /* In IS2000, if mobile should self-throttle R-SCH */
  NV_AMPS_BACKSTOP_ENABLED_I = 451,       /* AMPS backstop system enabled status */

  //TM540 2002.07.09 by dune-1Gr백창현 요구사항
  NV_GPS1_LOCK_I = 452,                                   /* GPS One */
  //End 02.07.09

  //KCH--2002.03.20 추가
  NV_DS_DEFAULT_BAUDRATE_I = 454,
  NV_DIAG_DEFAULT_BAUDRATE_I = 455,
  //--KCH

   
  NV_RSVD_ITEM_518_I = 518,            /* Reserved item                            */
  NV_RSVD_ITEM_519_I = 519,            /* Reserved item                            */
  NV_RSVD_ITEM_520_I = 520,            /* Reserved item                            */
//---------------------------------------------------------------------------

/* ----------------------------------------------------------------------- */
//LG_SYS part에서 추가한 NV ITEM (521 - 530)

  NV_VOCODER_I = 521,                /* Vocoder selection                  */
  NV_ENHANCED_RC_I = 522,              /* for ENHANCED_RC field of Origiantion msg */
  NV_PREF_REV_RC_I = 523,              /* for REV_RC_PREF fidld of Origination msg */
  NV_RSVD_ITEM_524_I = 524,            /* Reserved item                            */
  NV_RSVD_ITEM_525_I = 525,            /* Reserved item                            */
  NV_RSVD_ITEM_526_I = 526,            /* Reserved item                            */
  NV_RSVD_ITEM_527_I = 527,            /* Reserved item                            */
  NV_RSVD_ITEM_528_I = 528,            /* Reserved item                            */
  NV_RSVD_ITEM_529_I = 529,            /* Reserved item                            */
  NV_RSVD_ITEM_530_I = 530,            /* Reserved item                            */
//---------------------------------------------------------------------------
  NV_GPS1_LO_CAL_I = 555,   // 02.03.25 dune 추가 - nv_list.cfg 파일에 의거
  NV_GPS1_PCS_RF_DELAY_I = 557, // 02.03.25 dune 추가 - nv_list.cfg 파일에 의거

  NV_RSVD_ITEM_565_I = 565,            /* Reserved item                        */
  NV_RSVD_ITEM_566_I = 566,            /* Reserved item                        */
  NV_RSVD_ITEM_567_I = 567,            /* Reserved item                        */
  NV_RSVD_ITEM_568_I = 568,            /* Reserved item                        */
  NV_RSVD_ITEM_569_I = 569,            /* Reserved item                        */
  NV_RSVD_ITEM_570_I = 570,            /* Reserved item                        */
  NV_RSVD_ITEM_571_I = 571,            /* Reserved item                        */
  NV_RSVD_ITEM_572_I = 572,            /* Reserved item                        */
  NV_RSVD_ITEM_573_I = 573,            /* Reserved item                        */
  NV_RSVD_ITEM_574_I = 574,            /* Reserved item                        */
  NV_RSVD_ITEM_575_I = 575,            /* Reserved item                        */
  NV_RSVD_ITEM_576_I = 576,            /* Reserved item                        */
  NV_RSVD_ITEM_577_I = 577,            /* Reserved item                        */
  NV_RSVD_ITEM_578_I = 578,            /* Reserved item                        */
  NV_RSVD_ITEM_579_I = 579,            /* Reserved item                        */
  NV_RSVD_ITEM_580_I = 580,            /* Reserved item                        */

  NV_GPS_DOPP_SDEV_I = 736,	// [Added] by KOK 02.08.14


  NV_ACQ_ORDER_PREF_I                            = 848,
  NV_NET_SEL_MODE_PREF_I                         = 849,
  NV_SERVICE_DOMAIN_PREF_I                       = 850,

  NV_RRC_INTEGRITY_ENABLED_I                     = 880,
  NV_RRC_CIPHERING_ENABLED_I                     = 881,
  NV_RRC_FAKE_SECURITY_ENABLED_I                 = 882,


  NV_BAND_PREF_16_31_I                           = 946,
  NV_GPRS_ANITE_GCF_I                            = 947,

//---------------------------------------------------------------------------
	NV_CARRIER_LOGO_I = 1006, // by kok 02.09.03
// [Added] for TM540C   by KOK 02.07.19 

  NV_LOGO_MELODY_I = 1011,			
  NV_BREW_PRIMARY_IP_I = 1010,   
  /* tm525 brew version에서 brew기능에 따른 nv item*/
  // dune - 2002.03.27 TM540
  NV_BREW_SECONDARY_IP_I = 1012,	
  //NV_BREW_SERVER_I = 1013,	
  NV_BREW_PRIMARY_SERVER_IP_I = 1008,	
  NV_BREW_SECONDARY_SERVER_IP_I = 1009,  // temparary 02.08.29			
  NV_BREW_CARRIER_ID_I = 1014,		
  NV_BREW_BKEY_I = 1015,			
  NV_BREW_WFLAGS_I = 1016,			
  NV_BREW_USER_AUTH_I = 1017,		
  NV_BREW_APP_POLICY_I = 1018,	
  
// [Added] for TM540C   by KOK 02.08.18 
  NV_BREW_KEY_EXP_I = 1019,
  NV_BREW_PLATFORM_ID_I = 1020,
// ---------------------------------

  // 2002.04.15 by dune
  NV_ERI_VERSION_I = 1021,	// 02.07.23 by kok  [1065 -> 1021]
  // end 

  //KCH--2002.03.20 추가
  //--KCH
 

/* ----------------------------------------------------------------------- */
//LG_COMMON part에서 추가한 NV ITEM (531 - 550)
//LG_SYS_SMS file://bhs 2000.5.30  // TM540 Enum val 수정 2002.03.27 by dune

  NV_SMS_ALERT_SEL_I  = 1031,
  NV_SMS_2MIN_ALERT_I  = 1032,
  NV_SMS_DEFERRED_SEL_I  = 1033,
  NV_SMS_VALIDITY_SEL_I  = 1034,
  NV_SMS_PRIORITY_SEL_I  = 1035,
  //KCH--2001.06.14
  //NV_SMS_REPLY_SEL_I  = 536,
  NV_SMS_DELIVERY_SEL_I  = 1036,
  //NV_SMS_DEST_ALERT_SEL_I  = 537,
  NV_SMS_DEFAULT_CB_I  = 1037,
  //--KCH
  NV_SMS_ORIG_MSG_ID_I  = 1038,

  //KCH--2001.06.14
  NV_SMS_AUTO_DELETE_MENU_I = 1039,
  NV_SMS_AUTO_SAVE_SEL_I = 1040,
  NV_SMS_MO_MAX_USERDATA_I = 1041,
  //--KCH
//LG_SYS_SMS file://bhs 2000.5.30
  //KCH--2001.06.26
  NV_SMS_MO_EDIT_MODE_I = 1042,
  NV_SMS_MO_L3_ACK_I = 1043,
  NV_SMS_MO_SO_I = 1044,
  NV_SMS_VOICE_RECORD_I = 1045,	// 02.07.23 by kok [NV_SMS_VOICE_MAIL_I -> NV_SMS_VOICE_RECORD_I]
  //--KCH
  // dune-2002.05.14 추가
  NV_SMS_SIGNATURE_SEL_I  = 1046, // sjchang 2002.04.18 Add
  NV_SMS_DIRECTVIEW_SEL_I = 1047, // sjchang 2002.05.02 Add
  //NV_SMS_DIRECT_VIEW_I = 1086, // 02.07.23 by kok [NV_SMS_DIRECTVIEW_SEL_I->NV_SMS_DIRECT_VIEW_I]


//  NV_RSVD_ITEM_546_I = 1046,            /* Reserved item                            */
//  NV_RSVD_ITEM_547_I = 1047,            /* Reserved item                            */
  NV_RSVD_ITEM_549_I = 1049,            /* Reserved item                            */
//  NV_RSVD_ITEM_550_I = 1050,            /* Reserved item                            */
  
  // 2002.04.15 by dune
  NV_WAP_IP_PORT_I = 1050,	
  // End


//---------------------------------------------------------------------------

/* ----------------------------------------------------------------------- */
//LG_FW part에서 추가한 NV ITEM (551 - 580)

  NV_LNA_GAIN_POL_I = 1051 , // 02.03.25 dune 수정 551->1051
  NV_LNA_GAIN_PWR_MIN_I = 1052 ,// 02.03.25 dune 수정 552->1052
  NV_LNA_GAIN_PWR_MAX_I = 1053 ,// 02.03.25 dune 수정 553->1053
  NV_CDMA_LNA_LIN_OFF_0_I = 1054 ,// 02.03.25 dune 수정 554->1054
  NV_CDMA_LNA_LIN_SLP_I = 1055 ,// 02.03.25 dune 수정 555->1055
  NV_LNA_GAIN_VS_TEMP_I = 1056 ,// 02.03.25 dune 수정 556->1056
  NV_CDMA_LNA_COMP_VS_FREQ_I = 1057,// 02.03.25 dune 수정 557->1057
  NV_FM_RVC_COMP_VS_FREQ_I = 1058,   // 02.03.25 dune 수정 558->1058
  //KCH--2001.04.18
  NV_FM_FSG_VS_TEMP_I = 1059,   //추가
  NV_QDSP_SND_CTRL_I=1060,      // 02.03.25 dune 수정 560->1060
  NV_AUDIO_ADJ_PHONE_I  = 1061, // 02'03.25 dune 561->1061로 수정
  NV_AUDIO_ADJ_EARJACK_I= 1062, // 02'03.25 dune 562->1062로 수정
  NV_AUDIO_ADJ_HFK_I    = 1063, // 02'03.25 dune 563->1063로 수정

  // NV_RSVD_ITEM_563_I = 563,         /* Reserved item                            */
  //--KCH
  NV_PRL_VERSION_I	 = 1064,

    NV_SMS_VOICEMAIL_ALERT_I = 1081,// 02.09.18 by kok
	NV_SMS_TEXTMSG_ALERT_I = 1082,	// 02.09.18 by kok
	NV_SMS_EMAIL_ALERT_I = 1083,	// 02.09.18 by kok
	NV_SMS_PAGE_ALERT_I = 1084,		// 02.09.18 by kok
	NV_SMS_INFO_ALERT_I = 1085,		// 02.09.18 by kok
	NV_SMS_READ_ACK_I = 1087,		// 02.09.18 by kok
	
  NV_SMS_CB_I = 1089,             // 02.07.23 by kok [1048 -> 1089] & whitecrow 2002.07.16 Add
	NV_SMS_AUTO_PLAY_I = 1090,		// 02.09.18 by kok
	NV_SMS_EMS_SEG_WAITING_I = 1092, // 02.11.04 by kok 
	NV_SMS_EMS_ENABLE_I = 1091, // 02.11.04 by kok 
	NV_SMS_EMS_OBJ_ENABLE_I = 1094, // 02.11.04 by kok 
	NV_SMS_EMS_SEG_NUM_I = 1093, // 02.11.04 by kok 
  NV_SMS_CBS_ENABLE_I = 1095, //Added for tm540c by kok 02.08.26

	NV_SMS_URGENT_VOICE_RECORD_I = 1096, //02.10.17 by kok 
	NV_SOUND_RINGERS_I	= 1120,		// 1001 Sound -> Ringers
	NV_SILENCE_ALL_I	= 1121,		// 1002	Sound -> Silence all 
	NV_SOUND_ALERTS_I	= 1122,		// 1003	Sound -> Alerts
	NV_KEY_LIGHT_I		= 1123,		// 1004	Display -> key Light 
	NV_EDIT_FONT_I		= 1124,		// 1005	Display -> Edit Font 
	NV_DISPLAY_SET_I	= 1125,		// 1006	Display -> Menu Icon, Clock, Themes 
	NV_DISPLAY_SCREEN_I	= 1126,		// 1007	Display -> Screens?? 
	NV_CONTRAST_LVL_I	= 1127,		// 1008	Display -> Contrast  
	NV_CALL_GUARD_I		= 1128,		// 1009	Roam -> Call Guard   
	NV_LOCATION_SET_I	= 1129,		// 1010	Location   
	NV_MESSAGING_SET_I	= 1130,		// 1011	Messaging  
	NV_PHONE_SETUP_I	= 1131,		// 1012	 Setup 
	NV_WCLOCK_CHOICE_I	= 1132,		// 1013	wclock default setup 
	NV_SOUND_ETC_I		= 1133,		// 1014	Voice Guide, Theme Effect 
	NV_WEB_SET_I		= 1134,		// 1015	Reserved item   
	NV_MAINLCD_BRIGHTNESS_I = 1135,		// 1016	Main LED Backlight   
	NV_SUBLCD_COLOR_I	= 1136,		// 1017	Sub LED Backlight    
//	NV_KEYLIGHT_I		= ,		// 1018	Keypad light  
//	NV_LOGO_LVL_I		= ,		// 1019	Logo Volume Lvl
	NV_CALL_CONNECT_ALERT_I	= 1004,		// 1101 NV_CALL_CONNECT_ALERT_I -> NV_CALL_CONNECT_I
	NV_SMS_SOUND_I		= 1137,		// 1103	[Added] 02.07.23 by kok
// ---------------------------------
// [Added] for TM540C   by KOK 02.08.18 
  NV_MANNER_MODE_I = 1138,
  NV_NUMBER_SIZE_I = 1139,
  //NV_EMERGENCY_NUM_I = 1140, 
  NV_EMERGENCY_NUM1_I = 1140, 
  NV_EMERGENCY_NUM2_I = 1141, 
  NV_EMERGENCY_NUM3_I = 1142,  
  NV_BACKTOP_BEEP_I = 1143,
  NV_DEFAULT_CONTRAST_ADJUST_I = 1144,    //by kok 03.04.14
// ---------------------------------
  NV_MEID_I                                      = 1943,
// ---------------------------------
  NV_BAND_PREF_32_63_I                           = 2954,
  NV_WCDMA_RX_DIVERSITY_CTRL_I                   = 3851,
  NV_MAX_I,                    /* Size of this enum, MUST be the last item */
                               /* (except for padding)                     */
/*-------------------------------------------------------------------------*/
	NV_CD_THEME_I = 50035, // LGE_WCP_CALL_TDR

	NV_WCDMA_CH_SET_I                              = 50002,//dll 에서도 사용 enum 값 fix
	NV_PRODUCTION_TEST_MODE_I = 50020,
  	NV_INTERNAL_LOGGING_CONFIG_I	= 50060, 				// 내부 로깅 동작 여부..
	NV_INTERNAL_LOGGING_ITEM_I 	= 50061,
	NV_INTERNAL_MSG_ITEM_I 			= 50062,
	NV_INTERNAL_EVENT_ITEM_I 		= 50063,
	
	NV_NW_PERSO_CONTROL_KEY_I		= 50071,
	NV_NW_PERSO_CONTROL_RAW_KEY_I		=	50073,
	NV_NW_PERSO_ON_OFF_I			=	50075,

  NV_ITEMS_ENUM_PAD = 0x7FFF   /* Pad to 16 bits on ARM                    */

} nv_items_enum_type; 


/*=========================================================================*/

/* Following are all the types to be used in message.  Unless otherwise    */
/* specified all fields are right justified.  All nv.h structures are      */
/* packed(1).  This is done so that external and internal NV storage       */
/* representation is as identical as possible and it minimizes storage     */
/* requirements.                                                           */

/*-------------------------------------------------------------------------*/


#pragma pack(1)

/* Various definitions to be used in subsequent types.                     */

/* maximum 102 speed dials for Gemini   */
#define  NV_MAX_SPEED_DIALS  203 //102		
#define  NV_MAX_SPEED_DIALS_GP  300		  
//#define  NV_MAX_LTRS         12			/* With up to 12 letters name */
#define  NV_MAX_LTRS         16 //KYT       /* With up to 12 letters name */
#define  NV_MAX_NAM_NAME         40
#define  NV_MAX_STACK_DIALS  10				/* Maximum 10 call stack numbers */
#define  NV_MAX_NAMS          4				/* Up to 4 NAMs allowed */
	
#define     NV_WDC_LTRS          5		    /* With up to 5 letters wdc */
#define     NV_FSC_SIZ           6			/*number digits in FSC */
#define     NV_DIR_NUMB_SIZ     10			/*number digits in imsi_dir_numb */

#define     NV_DIR_NUMB_PCS_SIZ 15			/* num digits in dir_number_pcs */
#define     NV_MAX_PAGE_MSGS    20			/* Maximum 20 page messages */
#define     NV_MAX_DIAL_DIGITS  32			/* Maximum 32 digit number */    

#define		NV_

#define     NV_SMS_DATA_SIZ    388			/* Max bytes in SMS data buffer */
/* DM uses a reduced data size to avoid *huge* packets for serial interface */
#define     NV_SMS_DM_DATA_SIZ 100			/* Max bytes in SMS DM data buffer */

#define     NV_MAX_MINS          2        /* Up to 2 MINs per NAM allowed */
#define     NV_MAX_SID_LOCK      6        /* Up to 6 SIDs to lock out */
#define     NV_MAX_SID_ACQ       6        /* Up to 6 SIDs to acquire */
#define     NV_MAX_SID_NID       4        /* Up to 4 SID+NID pairs */
#define     NV_MAX_ERR_LOG      40        /* Maximum 20 logs in error log */
#define     NV_ERR_FILE_NAME_LEN 8        /* 8 characters file name length */
#define     NV_CDMA_MIN_INDEX    1        /* CDMA MIN index */
#define     NV_ANALOG_MIN_INDEX  0        /* Analog MIN index */
#define     NV_MAX_ALARMS        6        /* One time alarms for DOT */
#define     NV_ISD_STD_PASSWD_SIZ 4       /* Bytes in passwd */

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* All items marked by a checksum, except the ESN take a simple checksum.  */
/* If set as defined below it denotes that the item has been programmed    */
/* to NV and is valid.  Any other value denotes that the item is invalid.  */
/* The ESN checksum is hidden from the user, and the flag returned, as     */
/* defined below, indicates if the ESN checksum is valid.                  */

#define     NV_VALID_GEN_CHKSUM     0xFFFF
#define     NV_VALID_ESN_CHKSUM     0xFFFFFFFFL

/*-------------------------------------------------------------------------*/

/* Type to hold ESN.  The ESN and its checksum are write-once protected    */
/* and the NV task will not write to NV an ESN or its checksum if the      */
/* stored ESN or its checksum are non-zero.                                */

typedef struct {
  dword     esn;
} nv_esn_type;

typedef struct {
  dword     fsc2;
} nv_fsc2_type;

/*-------------------------------------------------------------------------*/

/* Type to hold ESN checksum.  The checksum is 30 bit CRC with generator   */
/* polynomial as used for CDMA sync channel signaling, per CAI section     */
/* 7.7.1.2.2.  The ESN and its checksum are write-once protected and the   */
/* NV task will not write to NV an ESN or its checksum if the stored ESN,  */
/* or its checksum, or the internal valid flag are not valid.  This item   */
/* can be written only internally, by the NV task.  The status of this     */
/* item can be read externally by other tasks to verify that the ESN has   */
/* been correctly programmed to NV.  An NV_VALID_ESN_CHKSUM value returned */
/* indicates valid ESN checksum.                                           */    

typedef struct {
  dword     chksum;
} nv_esn_chksum_type;

typedef struct {
  dword     fsc2_chksum;
} nv_fsc2_chksum_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold configuration checksum.  The checksum is a simple 0xFFFF   */
/* marker which indicates that configuration parameters have been          */
/* programmed and are valid.                                               */

typedef struct {
  word      chksum;
} nv_config_chksum_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SID and associated NAM.  The SID is 15 bits, per CAI       */
/* section 2.3.8.                                                          */

typedef struct {
  byte      nam;            /* NAM id 0-N */
  word      sid;            /* SID */
} nv_sid_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold analog/digital preferred mode, and the associated NAM.     */
/* The type is per CAI section 2.3.10.2.                                   */

typedef enum {
  NV_MODE_DIGITAL_PREF,     /* CDMA then Analog */
  NV_MODE_DIGITAL_ONLY,     /* CDMA only */
  NV_MODE_ANALOG_PREF,      /* Analog then CDMA */
  NV_MODE_ANALOG_ONLY,       /* Analog only */   
  NV_MODE_AUTOMATIC,        /* Determine mode automatically *//*SP-510*/
  NV_MODE_E911,             /* Emergency mode *//*SP-510*/
  NV_MODE_HOME_ONLY,        /* Restrict to home only *//*SP-510*/
  NV_MODE_PCS_CDMA_ONLY,
  NV_MODE_CELL_CDMA_ONLY,
  NV_MODE_ENUM_PAD = 0x7FFF /* Pad to 16 bits on ARM *//*SP-510*/       
} nv_mode_enum_type; 

typedef struct {
  byte               nam;        /* NAM id 0-N */
//  nv_mode_enum_type  mode;       /* Preferred mode per enum above */
  WORD  mode;       /* Preferred mode per enum above */
} nv_pref_mode_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold preferred serving system and the associated NAM.           */
/* Type is per CAI section 2.3.10.1.                                       */

typedef enum {
  NV_SYS_A_ONLY=0,            /* A only */
  NV_SYS_A_PREF,            /* A then B */
  NV_SYS_B_ONLY,            /* B only */
  NV_SYS_B_PREF,            /* B then A */
  NV_SYS_HOME_ONLY,         /* Home SID only */
  NV_SYS_HOME_PREF,          /* Home SID preferred */ // ==Standard
  NV_SYS_ER_MODE,
  NV_SYS_ENUM_PAD = 0x7FFF   /* Pad to 16 bits on ARM *//*SP-510*/
} nv_sys_enum_type;

typedef struct {
  byte               nam;   /* NAM id 0-N */
//  nv_sys_enum_type   sys;   /* Preferred system per above enum */
    WORD   sys;   /* Preferred system per above enum */
} nv_pref_serv_type;

// nv_sys_pref_enum_type is only used for SP-510 
typedef enum {
  NV_SP_A_ONLY=0,          /* A only */
  NV_SP_B_ONLY,            /* B only */
  NV_SP_HOME_ONLY,         /* Home only */
  NV_SP_STANDARD,          /* Home preferred */
  NV_SP_AUTOMATIC_A,
  NV_SP_AUTOMATIC_B,
  NV_SYS_PREF_ENUM_PAD = 0x7FFF /* Pad to 16 bits on ARM */
} nv_sys_pref_enum_type;


typedef struct {
  byte   nam;   /* NAM id 0-N */
  //nv_sys_pref_enum_type   sys;   /* Preferred system per above enum */
  WORD sys;
} nv_sys_pref_type;
// nv_sys_pref_type is only used for SP-510

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SID(s) for lockout.  The phone will reject acquisition if  */
/* any of these SID(s) is acquired.                                        */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word      sid[NV_MAX_SID_LOCK];   /* SID */
} nv_sid_lock_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SID(s) for acquisition.  The phone will allow acquisition  */
/* only on these SID(s).                                                   */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word      sid[NV_MAX_SID_ACQ];    /* SID */
} nv_sid_acq_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold FIRSTCHPp and associated NAM.  Value is 11 bits, per       */
/* CAI section 2.3.7.                                                      */

typedef struct {
  byte      nam;            /* NAM id 0-N */
  word      channel;        /* FIRSTCHPp channel */
} nv_firstchp_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold analog registration type, along with associated NAM id.    */
/* Type includes enumeration for possible registration values.             */

typedef enum {
  NV_DISABLED,           /* Autonomous registration disabled */
  NV_WHEREABOUTS_KNOWN,  /* Autonomuos registration enabled, tell location */
  NV_WHEREABOUTS_UNKNOWN, /* Autonomous registration enabled, hide location */
  NV_ANALOG_REG_ENUM_PAD = 0x7FFF /* Pad to 16 bits on ARM *//*SP-510*/
} nv_analog_reg_enum_type;

typedef struct {
  byte	 nam;    /* NAM id 0-N */
//  nv_analog_reg_enum_type   kind;   /* Registration kind per enum above */
  WORD   kind;   /* Registration kind per enum above */
} nv_analog_reg_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold CDMA channel and associated NAM.  Value is 11 bits for     */
/* Primary and Secondary channels, per CAI section 6.1.1.                  */

typedef struct {
  byte      nam;                 /* NAM id 0-N */
  word      channel_a;           /* A carrier channel number */
  word      channel_b;           /* B carrier channel number */
} nv_cdmach_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold NAM data checksum.  The checksum is a simple 0xFFFF marker */
/* which is set to indicate that NAM parameters have been programmed and   */
/* are valid.                                                              */

typedef struct {
  byte      nam;                 /* NAM id 0-N */
  word      chksum;              /* The checksum */
} nv_nam_chksum_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold authentication A key and the associated NAM id.  The       */
/* number is 64 bits, per IS-54 appendix A (CAI Appendix X).               */

typedef struct {
  byte      nam;                 /* NAM id 0-N */
  qword     key;                 /* A key array */
} nv_a_key_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold authentication A key 16 bit CRC checksum with generator    */
/* polynomial as used for CDMA reverse and forward traffic signaling       */
/* messages, per CAI sections 6.7.2.2.2 and 7.7.3.2.  Exact security       */
/* and protection of the A-Key is for now TBD.                             */

typedef struct {
  byte      nam;                 /* NAM id 0-N */
  word      chksum;              /* Checksum */
} nv_a_key_chksum_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SSD (A or B) variable and the associated NAM id.  Each     */
/* SSD is 64 bits, per CAI sections 2.3.12.1.1. and 6.3.12.1.1.            */

typedef struct {
  byte      nam;                 /* NAM id 0-N */
  qword     ssd;                 /* SSD array */
} nv_ssd_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SSD (A or B) 16 bit CRC checksum with generator polynomial */
/* as used for CDMA reverse and forward traffic signaling messages, per    */
/* CAI sections 6.7.2.2.2 and 7.7.3.2.                                     */

typedef struct {
  byte      nam;                 /* NAM id 0-N */
  word      chksum;              /* Checksum */
} nv_ssd_chksum_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the call history COUNT parameter and the associated NAM    */
/* id, per CAI section 2.3.12.1.3.                                         */

typedef struct {
  byte      nam;                 /* NAM id 0-N */
  byte      count;               /* COUNTsp */
} nv_count_type;

//temp imei
/* Size of UE IMEI */
#define  NV_UE_IMEI_SIZE																				 9

//temp imei
/* Type to hold UE IMEI */
typedef  struct { 
	/* International Mobile Equipment Identity */
	byte																						 ue_imei[NV_UE_IMEI_SIZE];
} nv_ue_imei_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold MIN1p for 2 MINs, along with the associated NAM id.        */
/* The number is 24 bits, per CAI section 2.3.1.                           */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  dword     min1[NV_MAX_MINS];      /* MIN1 (NV_MAX_MINS == 2) */
} nv_min1_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold MIN2p for 2 MINs, along with the associated NAM id.        */
/* The number is 10 bits, per CAI section 2.3.1.                           */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word      min2[NV_MAX_MINS];      /* MIN2 */
} nv_min2_type;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold IMSI MCC , along with the associated NAM id.               */
/* The number is 24 bits                                                   */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word     imsi_mcc;                          
} nv_imsi_mcc_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold DIR_NUMBER  with the associated NAM id.                    */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  byte      dir_number[NV_DIR_NUMB_SIZ];                          
} nv_dir_number_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold IMSI_11_12 for 4 MINs, along with the associated NAM id.   */
/* The number is 8 bits.                                                   */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  byte      imsi_11_12;                          
} nv_imsi_11_12_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold CDMA mobile termination type, along with associated NAM,   */
/* to be used for the MOB_TERM_... variables for registration.             */

typedef struct {
  byte               nam;                    /* NAM id 0-N */
  boolean            enabled[NV_MAX_MINS];   /* Registration enabled */
} nv_mob_term_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold ACCOLCp, along with associated NAM id.  Value is 4 bits,   */
/* per CAI section 2.3.5.                                                  */

typedef struct {
  byte      nam;                         /* NAM id 0-N */
  byte      class_[NV_MAX_MINS];          /* ACCOLCp class */
} nv_accolc_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SID+NID pairs.  The SID is 15 bits, per CAI 2.3.8, and the */
/* NID is 16 bits, per CAI section 2.3.10.3.                               */

typedef struct {
  word      sid;
  word      nid;
} nv_sid_nid_pair_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SID+NID pairs for CDMA acquisition, along with NAM id      */
/* NID is 16 bits, per CAI section 2.3.10.3.  There are up to 4 SID+NID    */
/* pairs, in descending preferrence (0=first, 3=last).                     */

typedef struct {
  byte                 nam;                               /* NAM id 0-N */
  nv_sid_nid_pair_type pair[NV_MAX_MINS][NV_MAX_SID_NID]; /* SID+NID Pair */
} nv_sid_nid_type;

/*SP-510 start*/
/* Type to hold "home" SID+NID pairs for CDMA acquisition, along with NAM  */
/* id.  Note that this item is NOT "per-MIN."                              */
#define     NV_MAX_HOME_SID_NID 20 
typedef struct {
  byte                 nam;                               /* NAM id 0-N */
  nv_sid_nid_pair_type  pair[NV_MAX_HOME_SID_NID];         /* SID+NID Pair */
} nv_home_sid_nid_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold SID+NID pairs to be locked out from CDMA acquisition.      */
#define     NV_MAX_SID_NID_LOCK 10        /* Up to 10 SID/NIDs to lock out */
typedef struct {
  byte                 nam;                               /* NAM id 0-N */
  nv_sid_nid_pair_type pair[NV_MAX_SID_NID_LOCK];         /* SID+NID Pair */
} nv_sid_nid_lock_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Generic "enabled/disabled per NAM" type used to hold both the roaming   */
/* list enabled indicator and the OTAPA enabled indicator.                 */

typedef struct {
  byte         nam;                               /* NAM id 0-N */
  boolean      enabled;
} nv_enabled_type;
/* SP-510 end */                   
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold MIN data checksum.  The checksum is a simple 0xFFFF marker */
/* which specifies that MIN parameters have been programmed and are valid. */

typedef struct {
  byte      nam;                             /* NAM id 0-N */
  word      chksum[NV_MAX_MINS];             /* Checksum */
} nv_min_chksum_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold ORIG_MIN id, along with the associated NAM id.             */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  byte      id;                     /* MIN id 0-N */
} nv_orig_min_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the name of each NAM, along with the associated NAM id.    */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  byte      name[NV_MAX_LTRS];      /* NAM name string */
} nv_name_nam_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
/*-------------KYH modify end---------------------*/
 
/* lgc600f199 insert */
typedef enum {
  NV_PCS_BLOCK_A,
  NV_PCS_BLOCK_B,
  NV_PCS_BLOCK_C,
  NV_PCS_BLOCK_D,
  NV_PCS_BLOCK_E,
  NV_PCS_BLOCK_F,
  NV_CELLULAR_SYS_A,
  NV_CELLULAR_SYS_B,
  NV_BLOCK_OR_SYS_INVALID,     /*SP-510*/
  NV_BLOCK_OR_SYS_ENUM_PAD = 0x7FFF /* Pad to 16 bits on ARM *//*SP-510*/   
} nv_block_or_sys_enum_type;

/* Type to hold SID_NID_LIST, per IS-95A section 6.3.4.                    */

typedef struct {
  word                       sid;
  word                       nid;
  nv_block_or_sys_enum_type  block_or_sys;
  byte                       band_class;
} nv_sid_nid_list_type;             
/* lgc600f199 end */

/* Type to hold ZONE_LIST, per CAI section 6.3.4.                          */

typedef struct {
  word      reg_zone;            /* REG_ZONEsp */
  word      sid;                 /* SIDsp */
  word      nid;                 /* NIDsp */
  nv_block_or_sys_enum_type  block_or_sys;    /*SP-510*/
  byte                       band_class;      /*SP-510*/
} nv_zone_list_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold distance based registration paremeters, per CAI            */
/* section 6.3.4.                                                          */

typedef struct {
  dword     base_lat_reg;        /* BASE_LAT_REGsp */
  dword     base_long_reg;       /* BASE_LONG_REGsp */
  word      reg_dist_reg;        /* BASE_DIST_REGsp */
} nv_dist_reg_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold call timers and associated NAM id.  Each NAM has its own   */
/* set of these timers, with units as shown.   The range of these timers   */
/* is more then 100 years.                                                 */
/*                                                                         */
/*    Timer             units                                              */
/*    -----             -----                                              */
/*    Call Time         seconds                                            */
/*    Air Time          minutes                                            */
/*    Roam Time         minutes                                            */
/*    Life Time         minutes                                            */

typedef struct {
  byte      nam;            /* NAM id 0-N */
  dword     time;           /* Time */
} nv_call_time_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold run timer, with units as shown.  The range is a zillion    */
/* years.                                                                  */
/*                                                                         */
/*    Timer             units                                              */
/*    -----             -----                                              */
/*    Run Time          minutes                                            */

typedef struct
{
  dword     time;       /* Time */
} nv_run_time_type;

typedef struct {
  byte      nam;            /* NAM id 0-N */
  dword     cnt;            /* count */
} nv_call_cnt_type;

/* Type for rental timer./*Only SP-510 */                           

typedef struct {
  dword     ticks;            /* total number of "ticks" of the clock */
} nv_rental_timer_type;     /*SP-510*/
 
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold speed dial number.  'num_digits' and 'num_letters'         */
/* indicate the actual number of digits and letters, or zero if none.      */
/* The storage address is in the range 0-99 for speed dial numbers         */

typedef struct {
  byte      address;                      /* Storage address */
#if ((TG==T_G) || (TG==T_PC) || (TG==T_DM) || (TG==T_SP))
  byte      status;                       /* flag bits */
#endif /* TG==T_G || TG==T_PC || TG==T_DM || TG==T_SP */
  byte      num_digits;                   /* Number of digits */
  //byte      voiced; //KYT
  byte      digits[NV_MAX_DIAL_DIGITS];   /* Array of digits */
  byte      letters[NV_MAX_LTRS];         /* Name associated with number */
} nv_dial_type;

typedef struct {
  byte      address;                      /* Storage address */
#if ((TG==T_G) || (TG==T_PC) || (TG==T_DM) || (TG==T_SP))
  byte      status;                       /* flag bits */
#endif /* TG==T_G || TG==T_PC || TG==T_DM || TG==T_SP */
  byte      num_digits;                   /* Number of digits */
  byte      voiced; //KYT
  byte      digits[NV_MAX_DIAL_DIGITS];   /* Array of digits */
  byte      letters[NV_MAX_LTRS];         /* Name associated with number */
} nv_dial_type_x;

typedef struct {    // CJB 00.06.24 GP Speed dial은 PC Sync 때문에 record id가 있음.
//#ifdef FEATURE_EFS
  dword     record_id;
//#endif//FEATURE_EFS
  byte      address;                      /* Storage address */
//#ifdef FEATURE_NV_FULL_DIAL_TYPE
  byte      status;                       /* flag bits */
//#endif
  byte      num_digits;                   /* Number of digits */
  byte      digits[NV_MAX_DIAL_DIGITS];   /* Array of digits */
  byte      letters[NV_MAX_LTRS];         /* Name associated with number */
// #ifdef FEATURE_PHONE_VR //yjs post abv302
  byte      voiced;
//#endif
//#ifdef AB_ALL //yjs post abv302
  byte      label;
  byte      idringer;
#ifdef FEATURE_EMAIL
  byte      email_addr;
#endif
//#endif
//sjyeo 2000.03.03 - removed  byte      fdringer; //sjyeo
} nv_dial_type_gp;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold stack dial number.  'num_digits' and 'num_letters'         */
/* indicate the actual number of digits and letters, or zero if none.      */
/* The storage address is in the range 0-9 for a stack number              */
 
#define NV_TEMP_TABLE2_SIZ   16  /* size of all tables based on temperature */

typedef struct {
  byte      address;                      /* Storage address */
#if ((TG==T_G) || (TG==T_PC) || (TG==T_DM) || (TG==T_SP))
  byte      status;                       /* flag bits */
  dword     time_stamp;                   /* years to seconds */
#endif /* TG==T_G || TG==T_PC || TG==T_DM || TG==T_SP */
  byte      num_digits;                   /* Number of digits */
  byte      digits[NV_MAX_DIAL_DIGITS];   /* Array of digits */
  byte      letters[NV_MAX_LTRS];         /* Name associated with number */
#ifdef FEATURE_NV_EXTENDED_UI
  dword     duration;                     /* Duration of call in seconds */
#endif  /*SP-510*/
} nv_stdial_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* PJI INSERT LDP500F 1997/04/28 BEG ------------------------------------- */
typedef struct {
  byte      address;                      /* Storage address */
  byte      status;                       /* flag bits */
  word      month;
  word      day;
/*-------LGIC KYH Modify of KOR LCD---------------*/
#ifdef KOR_LCD
  byte      letter[16];
#else
  byte      letter[12];
#endif
/*---------------KYH modify end-------------------*/
} nv_anniversary_type;

typedef struct {
  byte      status;                       /* flag bits */
  word      hour;
  word      minute;
  boolean    am_pm;               /* am == TRUE, pm == FALSE  */
  byte      num_digits;
  byte      number[32];   /* Array of digits */
} nv_reservation_type;

/* ----------------------------------------------------------------------- */

/* LDP500F PJI 1997.06.07 DDD DIAL --------------------------------------- */
typedef struct{
  byte     address;
  boolean  status;
  byte     num_digits;
  byte     digits[4];
} nv_ddd_dial_type;

typedef struct{
  boolean   status;
  byte      address;
  byte      num_digits;
  byte      digits[4];
} nv_ddd_sto_type;
/* ----------------------------------------------------------------------- */



/* Type to hold call stack index.  The array of bytes allows sorting the   */
/* call stack by order of dialing and resorting as it is being used.  The  */
/* secret field indicates if a secret number is in that stack location.    */

typedef struct {
  byte      index[NV_MAX_STACK_DIALS];   /* Index array NV_MAX_STACK_DIALS:10*/
  boolean   secret[NV_MAX_STACK_DIALS];  /* TRUE if a secret number */
} nv_stack_idx_type;


#define NV_MAX_STACK_DIALS_2300W 40
typedef struct {
  byte      index[NV_MAX_STACK_DIALS_2300W];   /* Index array */
  boolean   secret[NV_MAX_STACK_DIALS_2300W];  /* TRUE if a secret number */
} nv_stack_idx_2300w_type;

#define NV_MAX_STACK_DIALS_DM110 30
typedef struct{
  byte      index[NV_MAX_STACK_DIALS_DM110];    /* Index array */
  boolean   secret[NV_MAX_STACK_DIALS_DM110];   /* TRUE if a secret number */
} nv_stack_idx_dm110_type;


  typedef enum {
    ABAND,
    BBAND,
    ABLOCK,
    BBLOCK,
    CBLOCK,
    DBLOCK,
    EBLOCK,
    FBLOCK,
    PREFERRED     
  } nv_activation_default_type ; //mc_activate_code_type;

  typedef struct{
	  word Band;
  }nv_activation_type;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */ 
/* Only SP-510  */
/* Type for holding the dial string used for originating packet data calls */
#define     NV_MAX_PKT_ORIG_DIGITS  16    /* Maximum 16 digit number */

typedef struct {
  byte      num_digits;                     /* Number of digits */
  byte      digits[NV_MAX_PKT_ORIG_DIGITS]; /* The digit array */
} nv_data_pkt_orig_str_type;    /*SP-510*                                          
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to specify page answer rings and answer mode.                      */

#define NV_PAGE_DISABLE 0
#define NV_PAGE_SILENT  1
#define NV_PAGE_AUDIBLE 2

typedef struct {
  byte   enable;            /* paging mode */
  byte   rings;             /* Number of rings when to accept page */
} nv_page_set_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold page message.  The page characters are stored as ASCII     */
/* string.                                                                 */

#define  NV_MAX_PAGE_CHARS 20            /* Up to 20 characters in a page */

typedef struct {
  byte               address;                      /* Storage address 0-19 */
  dword              time_stamp;                   /* Time stamp */
  boolean            new_;                          /* New page status */
  byte               num_chars;                    /* Number of characters */
  byte               chars[NV_MAX_PAGE_CHARS];     /* Array of characters */
} nv_page_msg_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold _ banner.  The banner is fixed length and is stored  */
/* as ASCII string.                                                        */

typedef struct {
  byte      letters[NV_MAX_LTRS];            /* Banner */
} nv_banner_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

typedef struct {
        
  byte      wdc[NV_WDC_LTRS];            /* Warranty date code */
  byte      extra[3];                    /* in case the wdc def. changes */
} nv_wdc_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold Field Service Code is fixed length and is stored           */
/* as ASCII string.                                                        */

typedef struct {
  byte      fsc[NV_FSC_SIZ];            /* Field Service Code */
} nv_fsc_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the standing alarms for India DOT                          */

typedef struct {
  byte       alarm_id;                  /* which standing alarm */
  dword      alarms;                    /* DOT alarms */
} nv_alarms_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the standing alarms for India DOT                          */

typedef struct {
  byte      isd_std_passwd[NV_ISD_STD_PASSWD_SIZ];     
} nv_isd_std_passwd_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to specify auto answer rings and enable/disable.                   */

typedef struct {
  boolean   enable;            /* TRUE if auto answer enabled */
  byte      rings;             /* Number of rings when to answer call */
} nv_auto_answer_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to specify auto redial rings and enable/disable.                   */

typedef struct {
  boolean   enable;      /* TRUE if auto redial enabled */
  byte      rings;       /* Number of 10 seconds system busy before redial */
} nv_auto_redial_type;

// dune-2002.05.14 추가
typedef struct {
  boolean   active;
  boolean   value;
} nv_boolean_type;
// TM540 dune-2002.06.21 A.
typedef enum {
  NV_BAND_PREF_BC0_A = 0x0001, /* Acquire band class 0, A-Side systems only */
  NV_BAND_PREF_BC0_B = 0x0002, /* Acquire band class 0, B-Side systems only */
  NV_BAND_PREF_BC0   = 0x0003, /* Acquire band class 0 systems only */            
  NV_BAND_PREF_BC1   = 0x0004, /* Acquire band class 1 systems only */
  NV_BAND_PREF_BC3   = 0x0010, /* Acquire band class 3 systems only */
  NV_BAND_PREF_BC4   = 0x0020, /* Acquire band class 4 systems only */
  NV_BAND_PREF_BC5   = 0x0040, /* Acquire band class 5 systems only */
  NV_BAND_PREF_ANY   = 0xFFFF, /* Acquire any band class systems */
} nv_band_pref_enum_type;
 
typedef struct {
  byte  nam;                    /* NAM id 0-N */
//  nv_band_pref_enum_type  band;                   /* prefered band */
  word	band;
} nv_band_pref_type;

typedef struct { 
  /* Bits 32 to 63 of Band Pref */
  uint8                                            nam;
  /* band */
  uint32                                           band;
} nv_band_pref_32_63_type;




typedef enum {
  NV_ROAM_PREF_HOME  = 0x01, /* Acquire band class 0, A-Side systems only */
  NV_ROAM_PREF_AFFIL = 0x03, /* Acquire band class 0, B-Side systems only */
  NV_ROAM_PREF_ANY   = 0xFF, /* Acquire band class 0 systems only */            
  NV_ROAM_PREF_ENUM_PAD = 0x7FFF               /* Pad to 16 bits on ARM */
} nv_roam_pref_enum_type;

typedef struct {
  byte  nam;                    /* NAM id 0-N */
//  nv_roam_pref_enum_type  roam;                   /* prefered roam */
  word	roam;
} nv_roam_pref_type;
// End 2002.06.21

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold maintenance order and reason code.  Maintenance reason is  */
/* per IS-95 section 7.7.4.                                                */

typedef struct {
  boolean maint_order;   /* Set when maintenance order received            */
  byte    maint_reason;  /* Maintenance reason received in the order       */
} nv_maintrsn_type;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold lock order and reason code.  Lock reason is per CAI        */
/* section 7.7.4.                                                          */

typedef struct {
  boolean lock_order;   /* Set when lock order received and until unlocked */
  byte    lock_reason;  /* Lock reason received in the order */
} nv_lckrsn_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold user lock code.  The lock code is fixed length and is      */
/* stored as ASCII string.                                                 */

#define  NV_LOCK_CODE_SIZE 4              /* 4 digit lock code */

typedef struct {
  byte      digits[NV_LOCK_CODE_SIZE];    /* Lock code array */
} nv_lock_code_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold security code.  The security code is fixed length and is   */
/* stored as ASCII string.                                                 */

#define  NV_SEC_CODE_SIZE 6               /* 6 digit security code */

typedef struct {
  byte      digits[NV_SEC_CODE_SIZE];     /* Security code array */
} nv_sec_code_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold error log.  Up to NV_MAX_ERR_LOG error codes are stored,   */
/* each with number of times detected, file name, and line number.         */

typedef struct {
  byte      address;                         /* Storage address 0 to       */
                                             /*  NV_MAX_ERR_LOG-1          */
  byte      err_count;                       /* Number of occurances       */
                                             /* (0=empty,FF=full)          */
  byte      file_name[NV_ERR_FILE_NAME_LEN]; /* File name string */
  word      line_num;                        /* Line number in file */  
  boolean   fatal;                           /* TRUE if fatal error */
} nv_err_log_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for peek.  Can peek at up to 32 bytes in one request.              */

#define  NV_MAX_PEEK_SIZE  32 

typedef struct {
  word      address;                   /* Where to start peek from */
  byte      length;                    /* How many bytes to peek */
  byte      mem[NV_MAX_PEEK_SIZE];     /* Returned peek data */
} nv_peek_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for poke.  Can poke up to 32 bytes in one request.                 */

#define  NV_MAX_POKE_SIZE  32 

typedef struct {
  word      address;                   /* Where to start poke */
  byte      length;                    /* How many bytes to poke */
  byte      mem[NV_MAX_POKE_SIZE];     /* Poke data */
} nv_poke_type;


/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for real sms item                                                 */

typedef struct {
  dword       confirmation_code;       /* reservation confirmation code *//*SP-510*/
  dword       deletion_list;           /* sms msgs to delete prior to write *//*SP-510*/
  byte        address;                 /* sms entry [0..23] */
  byte        status;                  /* status mask */
  byte        user_data_length;
  byte        call_back_length; 
  qword       param_mask;
  word        length;                  /* bytes in 'data', [8..388] */
  byte        data[NV_SMS_DATA_SIZ];   /* generic sms data, variable size */
} nv_sms_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for real dm sms item                                               */

typedef struct {
  dword       confirmation_code;       /*SP-510*/
  dword       deletion_list;           /*SP-510*/
  byte        address;                 /* sms entry [0..23] */
  byte        status;                  /* status mask */
  byte        user_data_length;
  byte        call_back_length; 
  qword       param_mask;
  word        length;                  /* bytes in 'data', [8..325] */
  byte        data[NV_SMS_DM_DATA_SIZ];   /* generic sms data, variable size */
} nv_sms_dm_type;
/* Total size of header fields within nvi_sms_type (i.e., excluding "data")*/
//#define  NV_SMS_HEADER_SIZE  14     /*SP-510*/
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for generic minimum/maximum type                                   */

typedef struct {
  byte        min;                      
  byte        max;
} nv_minmax_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for Analog (FM) TX power levels                                    */

typedef struct {
  byte        level_0;                               /* power level 0 (max)*/
  byte        level_1;                                    /* power level 1 */
  byte        level_2;                                    /* power level 2 */
  byte        level_3;                                    /* power level 3 */
  byte        level_4;                                    /* power level 4 */
  byte        level_5;                                    /* power level 5 */
  byte        level_6;                                    /* power level 6 */
  byte        level_7;                                    /* power level 7 */
} nv_fm_tx_pwr_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for Frequency/Temperature Offset Table                             */

#define NV_FR_TEMP_OFFSET_TABLE_SIZ 64

typedef struct {
  byte   item[NV_FR_TEMP_OFFSET_TABLE_SIZ];
} nv_fr_temp_offset_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for Frequency Adjustment Table                                     */

#define NV_FREQ_ADJ_TABLE_SIZ 32

typedef struct {
  byte item[ NV_FREQ_ADJ_TABLE_SIZ];
} nv_freq_adj_type;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold IMSI, along with the associated NAM id.                    */
/* The number is 51 bits, per J-STD-008 section 2.3.1.                     */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  qword     imsi;                   /* International Mobile Station ID */
} nv_imsi_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold IMSI length, along with the associated NAM id.             */
/* The number is 3 bits, per J-STD-008 section 2.3.1.                      */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  byte      num;                    /* Length of the IMSI for this NAM */
} nv_imsi_addr_num_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold TMSI zone length, along with the associated NAM id.               */
/* The number is 4 bits, per J-STD-008 section 2.3.15.                    */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  byte      length;                 /* The TMSI zone length */
} nv_tmsi_zone_length_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold TMSI zone, along with the associated NAM id.               */
/* The number is 64 bits, per J-STD-008 section 2.3.15.                    */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  qword     zone;                   /* The TMSI zone */
} nv_tmsi_zone_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold TMSI code, along with the associated NAM id.               */
/* The number is 32 bits, per J-STD-008 section 2.3.15.                    */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  dword     code;                   /* The TMSI code */
} nv_tmsi_code_type;

///////////////////////////// Er_mode ///////////////////////
typedef struct {
  byte nam;
  boolean enabled;
} nv_er_mode_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold TMSI expiration timer, along with the associated NAM id.   */
/* The number is 24 bits, per J-STD-008 section 2.3.15.                    */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  dword     time;                   /* The TMSI expiration timer */
} nv_tmsi_exp_time_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the subscriber's home block (3 bits), along with the       */
/* associated NAM id.                                                      */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  byte      block;                  /* Home block */
} nv_home_block_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the roaming list, along with the associated NAM id.        */
/* Roaming list is bit-packed.                                             */

#ifdef FEATURE_NV_ONE_NAM_RL_LARGE
#else
#define  NV_ROAMING_LIST_MAX_SIZE  200     
#endif

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word      prl_version;            /*SP-510*/
  word      size;                 
  boolean   valid;                  /*SP-510*/
  byte      roaming_list[NV_ROAMING_LIST_MAX_SIZE]; 
} nv_roaming_list_type;


#define NV_RAM_PRL_BUF_BYTES  6     /* buffer bytes to account for uneven
                                     * bit in PRL system table, ni_pr area,
                                     * ni2bit area, and word alignment in
                                     * geo_sid area.Only SP-510
                                     */            

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word      prl_version;
  word      size;
  boolean   valid;
  byte      roaming_list[NV_ROAMING_LIST_MAX_SIZE + NV_RAM_PRL_BUF_BYTES];
} nv_ram_roaming_list_type;    /*SP-510*/
/* Same structure as roaming_list_type but for use in union nv_item_type */
typedef struct {
  byte      nam;
  word prl_version;       /*SP-510*/
  word      size;                 
  boolean   valid;        /*SP-510*/
  byte      roaming_list[1]; 
} nv_roaming_list_union_type;

/* Only the roaming_list_type header */ /*SP-510*/
typedef struct {
  byte      nam;
  word      prl_version;
  word      size;
  boolean   valid;
} nv_roaming_list_header_type;

/* Total size of header fields within nv_roaming_list_type */
#define NV_ROAMING_LIST_HEADER_SIZE  (sizeof(nv_roaming_list_header_type))

/* An always-invalid prl version number */
#define NV_PRL_VERSION_INVALID   0xFFFF                            
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the MRU table, along with the associated NAM id.           */

#define  NV_MRU_TABLE_SIZE 12       /* Table consists of 12 words */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word      table[NV_MRU_TABLE_SIZE]; 
} nv_mru_table_type;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type to hold the MRU table, along with the associated NAM id.           */

#define  NV_PCS_CHAN_TABLE_SIZE 42       /* Table consists of 12 words */

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  word      pcs_chan_table[NV_PCS_CHAN_TABLE_SIZE];
} nv_pcs_chan_table_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* For OTASP "commit" operation -- type to hold the mobile directory       */
/* number (per IS-683 section 3.5.2.2).                                    */

typedef struct {
  byte      nam;                          /* NAM id 0-N       */
  byte      n_digits;                     /* Number of digits */
  byte      digitn[NV_DIR_NUMB_PCS_SIZ];  /* The digits       */
} nv_mob_dir_data_type;

// 2002.04.15 by dune
#define PORT_NUMBER_LEN           2
#define IP_ADDR_LEN               4
typedef struct {
    byte    index;
    byte    portNum[2];
    byte    bearerAddress[IP_ADDR_LEN];
} nv_wap_ip_port_type;
// End
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* For OTASP "commit" operation -- type to hold the PCS indicator data     */
/* parameter block (per IS-683 section 4.5.2.3).                           */

typedef struct {
  byte     imsi_addr_num;     /* Number of IMSI address digits             */
  word     mcc;               /* Mobile country code                       */
  byte     imsi_11_12;        /* 11th and 12th digits of IMSI              */
  qword    imsi_s;            /* Last 10 digits of IMSI, encoded           */
  dword    imsi_s1;           /* Corresponds to old min1                   */
  word     imsi_s2;           /* Corresponds to old min2                   */
  byte     accolc;            /* Access overload class                     */
  boolean  mob_term_home;     /* Termination indicator for the home system */
  boolean  mob_term_for_sid;  /* Termination indicator for SID roaming     */
  boolean  mob_term_for_nid;  /* Termination indicator for NID roaming     */
  struct {
    word   sid;               /* System identification                     */
    word   nid;               /* Network identification                    */
  } pair[NV_MAX_SID_NID];
} nv_pcs_data_type;  
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
typedef struct {
  byte     imsi_addr_num;     /* Number of IMSI address digits             */
  word     mcc;               /* Mobile country code                       */
  byte     imsi_11_12;        /* 11th and 12th digits of IMSI              */
  dword    imsi_s1;           /* Corresponds to old min1                   */
  word     imsi_s2;           /* Corresponds to old min2                   */
  byte     accolc;            /* Access overload class                     */
  boolean  mob_term_home;     /* Termination indicator for the home system */
  boolean  mob_term_for_sid;  /* Termination indicator for SID roaming     */
  boolean  mob_term_for_nid;  /* Termination indicator for NID roaming     */
  struct {
    word   sid;               /* System identification                     */
    word   nid;               /* Network identification                    */
#ifdef NV_FEATURE_SSPR_ENHANCEMENTS
  } pair[NV_MAX_HOME_SID_NID];
#else
  } pair[NV_MAX_SID_NID];
#endif
} nv_cdma_data_type;     /*Only SP-510*/

/* - - - - - - - - - - - - - - -- - - - - - -- - - - -- - - - -- - - -- - -*/
/* For OTASP "commit" operation -- type to hold the AMPS NAM information   */
/* for 800 MHz cellular.  Includes information from the Cellular parameter */
/* block (IS-683 section 4.5.2.1).                                         */

typedef  struct {
  word     firstchp;          /* First paging channel for the home system  */
  word     home_sid;          /* Analog home system identification         */
} nv_amps_data_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
/* For OTASP "commit" operation -- type to hold the IMSI-T parameters.     */

typedef  struct {
  dword    s1;
  word     s2;
  byte     imsi_t_11_12;
  word     mcc;
  byte     addr_num;
} nv_imsi_t_data_type;
                                                                             
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* For OTASP "commit" operation -- type to hold the consolidated data to   */
/* be committed, along with control flags.                                 */

typedef struct {
  byte nam;                      /* Which NAM the data is for              */
  boolean commit_mob_dir;        /* Commit mobile directory number if set  */
  boolean commit_ftc_pcs;        /* Commit PCS indicator data block if set */
  boolean commit_ftc_cdma; /*SP-510*//* Commit CDMA NAM information if set     */
  boolean commit_roam_list;      /* Commit roaming list if set             */
  boolean commit_ftc_amps; /*SP-510*//* Commit AMPS NAM information if set     */  
	//nv_mob_dir_data_type mob_dir; 					/* The data to commit to nv               */
  nv_pcs_data_type ftc_pcs;              /* The data to commit to nv       */
  nv_roaming_list_type *roam_list_ptr;   /* The data to commit to nv       */
//#ifdef AB_ALL /*jskang 99/09/01*/ /*SP-510*/
//#ifdef FEATURE_OTAPA              /*SP-510*/
  boolean commit_nam_lock;      /*SP-510*//* Commit NAM_LOCK parms if set           */
//#endif                          /*SP-510*/
//#endif /*AB_ALL*/               /*SP-510*/
	//nv_mob_dir_data_type mob_dir;          /* The data to commit to nv       */
  nv_cdma_data_type ftc_cdma;    /*SP-510*//* The data to commit to nv       */
  nv_amps_data_type ftc_amps;    /*SP-510*//* The data to commit to nv       */
//  nv_roaming_list_type *roam_list_ptr;   /* The data to commit to nv       */
  nv_sec_code_type spc;          /*SP-510*//* The data to commit to nv       */
  nv_imsi_t_data_type imsi_t;    /*SP-510*//* The data to commit to nv       */
//#ifdef AB_ALL /*jskang 99/09/01*//*SP-510*/
//#ifdef FEATURE_OTAPA             /*SP-510*/
  nv_enabled_type nam_lock;      /*SP-510*//* The data to commit to nv       */
//#endif                           /*SP-510*/
//#endif /*AB_ALL*/                /*SP-510*/
} nv_otasp_commit_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/*yim*/ /*Rsvd_Alarm*/
/* Type for reserved call                                                  */

typedef struct {
  byte        seq;                         /* reserved call entry[0..6] */
  byte        dial_num[NV_MAX_DIAL_DIGITS];/* dial number */
  byte        pos;                         /* number of digits */
  byte        month;                       /* month */
  byte        date;                        /* date */
  byte        time;                        /* time */
  byte        min;                         /* min */
  boolean     enable;                      /* enable? disable? */
} nv_rsvd_call_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
/* Type for alarm set                                                      */

typedef struct {
  byte        seq;                         /* alarm entry[0..6] */
  byte        month;                       /* month */
  byte        date;                        /* date */
  byte        time;                        /* time */
  byte        min;                         /* min */
  boolean     enable;                      /* enable? disable? */
} nv_alarm_type;


/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Values for NV_MAX_TX_ADJ_I                                              */

#define NV_MUTE_NORM 0
#define NV_MUTE_MUTE 1
#define NV_MUTE_SPKR 2
#define NV_AB_SPARE_SIZE 16 //lko 99.11.30
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Array size for NV_FACTORY_INFO_I                                        */

// Kim Yang-Ho (1996.12.16)  ==>
#define NV_FACTORY_INFO_SIZ  86
#define SYS_TIME_SIZ         12
#define CODE_SIZ              2 

// Kim Yang-Ho (1996.12.16)  <==
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* factory  information */
typedef  struct {
  byte      pc_code[CODE_SIZ];
  byte      sys_time[SYS_TIME_SIZ];
  byte      fac_info[NV_FACTORY_INFO_SIZ];
} nv_factory_info_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
  typedef struct
  {
    byte priority;          /* Broadcasting message priority */
 //   word service;           /* Broadcasting service category */
    byte language;          /* Broadcasting message language indicator */
  } nv_bcast_config_type;



/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
typedef struct {
  byte    alarm_time[4];
} nv_alarm_time_type;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
#define ROAM_NUM_SYS      9
/*--------------------------------------------------------------------------*/
typedef struct {
  byte      nam;                          /* NAM id 0-N       */
  byte  pref_only;
  byte  avail_sys_roam_ind;
  byte  num_records;
  byte  reserved;
} nv_roam_main_type;

/*--------------------------------------------------------------------------*/
typedef struct {
  byte      nam;                          /* NAM id 0-N       */
  byte  roam_sub_id;  // 0 to 9 -> 1,,10
  byte  system_type;
  byte  freq_type;
  byte  block;
  word  channel_num;
  byte  nid_include;
  byte  num_sys;

  struct {
     word  sid;
     word  nid;
     byte  roam_ind;
  } roam_num_sys[ROAM_NUM_SYS];
} nv_roam_sub_type;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
//////////////////////////////////////// 2300W ///////////////////////////////
#define  NV_MRU2_TABLE_SIZE 12

/* Specifies the mode: AMPS or CDMA */ /*SP-510*/
#define  NV_MODE_INACTIVE  0
#define  NV_MODE_ANALOG    1
#define  NV_MODE_CDMA      2       
typedef enum {
  NV_SYSTEM_A,
  NV_SYSTEM_B,
  NV_SYSTEM_PAD = 0x7FFF             /* Pad to 16 bits on ARM *//*SP-510*/
} nv_system_type;

typedef  struct {
  word          cdma_channel;     /* The CDMA channel to acquire */
  //nv_system_type  cellular_system;  /* The cellular system: A or B */
  word			cellular_system;  /* The cellular system: A or B */
} nv_cs_union_type;

/* An MRU2 Table entry */
typedef struct {
  byte              mode;           /* The mode: AMPS or CDMA */  
  byte              band_class;     /* The band class: cellular or PCS */
  nv_cs_union_type  cs;             /* The CDMA channel or cellular system */
} nv_mru2_table_entry_type;

/* The MRU2 Table */
typedef struct {
  byte                      nam;     /* NAM id 0-N */
  nv_mru2_table_entry_type  entry[NV_MRU2_TABLE_SIZE]; 
} nv_mru2_table_type;

#define NV_DIAL_RESTRICT_LVLS_SIZE  10         /* Ten entries in the table */

typedef struct {
  byte  restriction_level[NV_DIAL_RESTRICT_LVLS_SIZE];
} nv_dial_restrict_lvls_type;

typedef struct {
  word  length;          /* Number of "elem_type" entries currently stored */
} nv_dial_state_table_len_type;

#define  NV_DIAL_STATE_TABLE_NEXT_STATES 12    /* 12 bytes per table entry */
#define  NV_DIAL_STATE_TABLE_MAX_SIZE   125    /* Number entries in table */

/* Type of the elements within the table.                                  */
typedef struct {
  byte  address;                                          /* Storage index */
  char  next_state[NV_DIAL_STATE_TABLE_NEXT_STATES];
  byte  timeout;
  byte  restriction_level;
  byte  remaining_digits;
} nv_dial_state_table_elem_type;

#define  NV_UP_LINK_INFO_TABLE_SIZE    2  /* For 2 link info table records */
#define  NV_IP_ADDRESS_TABLE_SIZE      2  /* For 2 IP address records      */
#define  NV_IP_ADDRESSES_PER_ENTRY     4  /* For 4 IP addresses per record */
#define  NV_UP_MAX_KEY_SIZE           16  /* Max size of key field         */
#define  NV_UP_MAX_PERM_STORE_SIZE     6  /* Max size of perm_store field  */
#define  NV_UP_ALERT_NAME_SIZE        11  /* Max size of alert_name field  *//*SP-510*/
#define  NV_UP_MAX_ALERT_RECORDS       9  /* Number of alert records       *//*SP-510*/
#define  NV_UP_MAX_CACHE_SIZE       3000  /* Max size of the UP cache      */

typedef  struct {
  byte   ip[NV_IP_ADDRESSES_PER_ENTRY];   /* IP address table              */
  word   port;                            /* Port address                  */
} nv_ip_address_type;

/* Type for NV_UP_LINK_INFO_I                                              */
typedef  struct {
  byte   index;                           /* UP link info table index      */
  nv_ip_address_type  addr[NV_IP_ADDRESS_TABLE_SIZE];
  byte   key_length;                      /* Length of key field           */
  byte   key[NV_UP_MAX_KEY_SIZE];         /* Access key                    */
} nv_up_link_info_type;

/* Type for NV_UP_KEY_I                                                    */
typedef  struct {
  byte   index;                           /* UP link info table index      */
  byte   key[NV_UP_MAX_KEY_SIZE];         /* Access key                    */
} nv_up_key_type; /* SP-510*/
/* Type for NV_UP_PARMS_I                                                  */
typedef  struct {
  byte   curr_gateway;                    /* Last active IP address        */
  byte   alert_state;                     /* Last alert state              */
  byte   disconnect_timer;                /* Disconnect time-out value     */
  byte   perm_storage[NV_UP_MAX_PERM_STORE_SIZE];  /* "permanent storage"  */
} nv_up_parms_type;

typedef struct {
  byte      nam;                    /* NAM id 0-N */
  boolean   evrc_capability_enabled;
  word      home_page_voice_so;
  word      home_orig_voice_so;
  word      roam_orig_voice_so;
} nv_pref_voice_so_type;
////////////// UP BROWSER ////////////////////////////
typedef struct {
	unsigned char ip[4];
	unsigned short port;
} IPAddress;


typedef struct {
	IPAddress ipaddr;
} NetAddress;


typedef struct {
	int version;
	int numAddr;
	IPAddress addr[NV_IP_ADDRESS_TABLE_SIZE];
	int keyLen;
    unsigned char key[NV_UP_MAX_KEY_SIZE];
} nv_up_link_info_type_6800;

/* Type for NV_UP_PARMS_I                                                  */
typedef struct {
  byte   disconnect_timer;                /* Disconnect time-out value     */
  int    currentLink;
  byte   perm_storage[NV_UP_MAX_PERM_STORE_SIZE];  /* "permanent storage"  */
} nv_up_parms_type_6800;

/* Type for NV_UP_CACHE_I												   */
typedef struct {
  byte	 cache[NV_UP_MAX_CACHE_SIZE];	  /* The UP cache				   */
} nv_up_cache_type_6800;

typedef struct {
  dword  tot_time;
  dword  last_time;
  dword  month_time;
  byte   month;
} nv_up_use_time_type_6800;

#define  NV_UP_MAX_ACCESSNUM_SIZE     15  /* Max size of the access number */ //eakim 

typedef struct {
  int      digits;                    /* NAM id 0-N */
  unsigned char    up_number[NV_UP_MAX_ACCESSNUM_SIZE];                          
} nv_up_access_number_type;

////////////// UP BROWSER ////////////////////////////

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////// 여기서부터는 GP Group용 Up //////////////////////////////////////////

/* Type definitions for Unwired Planet                                     */
//FEATURE_DS_BROWSER  eklee 00.04.12
#define  NV_UP_LINK_INFO_TABLE_SIZE_GP    2 // lko 00.04.12 /* For 2 link info table records */  

#define  NV_IP_ADDRESS_TABLE_SIZE_GP      2  /* For 2 IP address records      */
#define  NV_IP_ADDRESSES_PER_ENTRY_GP     4  /* For 4 IP addresses per record */
#define  NV_UP_MAX_KEY_SIZE_GP           16  /* Max size of key field         */
#define  NV_UP_MAX_PERM_STORE_SIZE_GP     6  /* Max size of perm_store field  */
#define  NV_UP_ALERT_NAME_SIZE_GP        11  /* Max size of alert_name field  */
#define  NV_UP_MAX_ALERT_RECORDS_GP       9  /* Number of alert records       */
#define  NV_UP_MAX_CACHE_SIZE_GP          1  /* Max size of the UP cache      */

//FEATURE_DS_BROWSER
typedef struct {
  unsigned char   ip[NV_IP_ADDRESSES_PER_ENTRY_GP];   /* IP address table              */
  unsigned short  port;                            /* Port address                  */
} nv_gp_ip_address_type;

//eklee 00.04.12   lko 00.04.12
typedef struct {
  nv_gp_ip_address_type  addr[NV_IP_ADDRESS_TABLE_SIZE_GP];
  int   keyLen;                      /* Length of key field           */
  unsigned char  key[NV_UP_MAX_KEY_SIZE_GP];    /* Obsolete key (actual key is   */
}nv_gp_up_link_info_per_nam;

/* Type for NV_UP_LINK_INFO_I                                              */
//eklee 00.04.12  lko 00.04.12
typedef struct {
  byte      index;
  int       version;
  int       numAddr;                      /* Number of valid ip address    */
  nv_gp_up_link_info_per_nam  link_info[NV_UP_LINK_INFO_TABLE_SIZE_GP];
} nv_gp_up_link_info_type;


//eklee 00.04.12  lko 00.04.12
/* Type for NV_UP_PARMS_I                                                  */
typedef struct {
  byte      index;
  word   disconnect_timer;                /* Disconnect time-out value     */
  int    currentLink;                    /* Last active IP address        */
  byte   perm_storage[NV_UP_MAX_PERM_STORE_SIZE_GP];  /* "permanent storage"  */
} nv_gp_up_parms_type;


/* Type for NV_UP_KEY_I                                                    */
typedef struct {
  byte   index;                           /* UP link info table index      */
  byte   key[NV_UP_MAX_KEY_SIZE_GP];         /* Access key                    */
} nv_gp_up_key_type;

/* Type for NV_UP_ALERTS_I                                                 */
typedef struct {
  byte   index;             /* To specify which of the 9 records to access */
  byte   alert_name[NV_UP_ALERT_NAME_SIZE_GP];
  byte   alert_status;
  word   alert_id;
} nv_gp_up_alert_record_type;

/* Type for NV_UP_CACHE_I                                                  */
typedef struct {
  byte   cache[NV_UP_MAX_CACHE_SIZE_GP];     /* The UP cache                  */
} nv_gp_up_cache_type;

/* Same structure as nv_up_cache_type but for use in union nv_item_type    */
typedef struct {
  byte   cache[1];
} nv_gp_up_cache_union_type;

typedef struct {
 dword    tot_time;
 dword    last_time;
 dword    month_time;
 byte     month;
} nv_gp_up_use_time_type;
//////////////////////////////////////////////////////////////////////////////
/////////////////// GP End////////////////////////////////////////////////////
/* Type for NV_UP_ALERTS_I                                                 */
typedef  struct {
  byte   index;             /* To specify which of the 9 records to access */
  byte   alert_name[NV_UP_ALERT_NAME_SIZE];
  byte   alert_status;
  word   alert_id;
} nv_up_alert_record_type;         /*SP-510*/

/* Type for NV_UP_CACHE_I                                                  */
typedef struct {
  byte   cache[NV_UP_MAX_CACHE_SIZE];     /* The UP cache                  */
} nv_up_cache_type;

typedef  struct {
  byte   cache[1];
} nv_up_cache_union_type;

typedef enum {
  NV_DTACO_DISABLED,                      /* DTACO disabled                */
  NV_DTACO_ENABLED,                       /* DTACO enabled                 */
  NV_DTACO_ENABLED_ON_FLIP,                /* DTACO enabled on flip         */
  NV_DTACO_ENUM_PAD = 0x7FFF              /* Pad to 16 bits on ARM *SP-510 */
} nv_dtaco_enum_type;

typedef  struct {
  //nv_dtaco_enum_type  dtaco_control;
	WORD    dtaco_control;
} nv_dtaco_control_type;

// CJB 00.06.10 Sprint Only(?) SP-510
typedef struct {
	byte ringer_vc_withid;
	byte ringer_vc_restid;
	byte ringer_vc_noid;
	byte ringer_vc_roam;
	byte ringer_msg_vm;
	byte ringer_msg_pt;
	byte ringer_msg_mb;
	byte ringer_alarm;
} nv_ringertype_type;

typedef enum {
  NV_LANGUAGE_ENGLISH = 0,         /* Use English language    */
  NV_LANGUAGE_SPANISH,         /* Use Spanish language    */
  NV_LANGUAGE_FRENCH,          /* Use French language     */   
  NV_LANGUAGE_PORTUGUESE,      /* Use Portuguese language */
  NV_LANGUAGE_ENUM_PAD = 0x7FFF  /* Pad to 16 bits on ARM */
} nv_language_enum_type;

typedef enum {
  NV_LIMIT_USE_NO_LIMIT,         /* NO Limit   */
  NV_LIMIT_USE_SPECIAL_NUM,      
  NV_LIMIT_USE_PHONEBOOK,         
  NV_LIMIT_USE_NO_CALLS,         
  NV_LIMIT_USE_FULL_ACCESS,      
  NV_LIMIT_USE_READ_ONLY,        
  NV_LIMIT_USE_NO_ACCESS,        
  NV_LIMIT_USE_OUTGOING,         
  NV_LIMIT_USE_INCOMING,         
  NV_MAX_LIMIT_USE
} nv_limit_use_enum_type;

 typedef struct{
  boolean   status;
  boolean   auto_dial; /* 박찬용 1999. 1. 18. 자동 다이얼 항목과 합침. address항목 삭제 */
  byte      num_digits;
  byte      digits[4];
} nv_ddd_dial_500w_type;

typedef struct{
  boolean   status;
  byte      num_select; 
  byte      num_digits;
  byte      digits[5];
} nv_ips_num_type;

typedef struct {
    byte parent[3];
    byte current[3];
}nv_qc_type;

typedef struct {
	byte index;
	boolean is_title_flag;//항목이름이 있나없나
	byte title[14];//"인덱스.항목이름"형태이므로 UI_WIDE-2한 것이 항목이름의 최대 길이
	boolean is_qc_flag;//code가 있나없나
	byte qc[6];//quick code는 최대 6자리
}nv_iond_mymenu_type;


typedef enum {
  NV_EVRC_1ST,                            /* Priority: EVRC first          */
  NV_EVRC_13K_1ST,                        /* Priority: 13K first           */
  NV_EVRC_PRI_ENUM_PAD = 0x7FFF           /* Pad to 16 bits on ARM */
} nv_evrc_pri_enum_type;


//KCH--2001.06.14
typedef struct {
	byte gMmlvl;
	byte gBacklight_lvl;
}nv_game_settings_type;
//--KCH

//KCH--2001.09.08
typedef struct{
	byte	digits[4];   /* BREW IP array  */
}nv_brew_primary_ip_type;

//--KCH

/////////////////////////////////////////////////////////////////////////////
/* definitions for Port mode                                               */

#define NV_PORT_SYNC_MODE     0      /* Sync (HDLC) mode for port */
#define NV_PORT_BAUD_96_MODE  1      /* 9600 Baud mode */
#define NV_PORT_BAUD_192_MODE 2      /* 19200 Baud mode */
#define NV_PORT_BAUD_384_MODE 3      /* 38400 Baud mode */

/*-------------------------------------------------------------------------*/

/* Return to default packing.                                              */


/*-------------------------------------------------------------------------*/

/* Portable RF Turnaround Compensation Table Sizes                         */

#define NV_RIPPLE_COMP_TABLE_SIZ      32
#define NV_RX_OFFSET_TABLE_SIZ        32
#define NV_RX_POWER_TABLE_SIZ        128
#define NV_RX_ERROR_TABLE_SIZ        128
#define NV_TX_SLOPE_1_TABLE_SIZ      128
#define NV_TX_SLOPE_2_TABLE_SIZ      128
#define NV_TX_NON_LIN_ERR_TABLE_SIZ  128
#define NV_HDET_TABLE_SIZ             64

#define NV_PWR_TABLE_SIZ   16  /* size of all tables based on power level */
#define NV_FREQ_TABLE_SIZ  16  /* size of all tables based on frequency */
#define NV_TEMP_TABLE_SIZ   8  /* size of all tables based on temperature */
#define NV_VOLT_TABLE_SIZ   8  /* size of all tables based on battery voltage */
#define NV_CDMA_LNA_LIN_SIZ 8  /* CDMA VARIABLE LNA GAIN linearizer offset size */  
#define NV_CDMA_RX_LIN_SIZ          16 /* CDMA Rx linearizer offset size */
/* PCS Rx linearizer offset size  */
#define NV_PCS_RX_LIN_SIZ             16

#define NV_CDMA_TX_LIN_MASTER_SIZ   36 /* CDMA Tx linearizer master offset size */
/* PCS Tx linearizer master offset size  */
#define NV_PCS_TX_LIN_MASTER_SIZ      36
/* PCS expected HDET reading vs AGC PDM size */
#define NV_PCS_EXP_HDET_VS_AGC_SIZ    16
#define NV_CDMA_EXP_HDET_VS_AGC_SIZ 16 /* CDMA expected HDET reading vs AGC PDM size */
#define NV_CDMA_ERR_SLP_VS_HDET_SIZ  8 /* CDMA HDET error slope vs HDET reading size */
#define NV_ADJ_VS_FREQ_SIZ           16
#define NV_ADJ_VS_TEMP_SIZ            8
#define NV_FM_FREQ_LEVEL_SIZ        128 /* compensation for therm vs frequency vs level */
#define NV_FM_LEVEL_SIZ               8 /* compensation for fm level size */


//jskang 2000.10.9 : insert =====
#define NV_QDSP_CAL_DATA_SIZ  16
#define NV_AUDIO_ADJ_ITEM_SIZ 9
//===============================

/*-------------------------------------------------------------------------*/
/* Additional itme to increase the efficiency for Mass Production          */

/*-------------------------------------------------------------------------*/

/////////////////TM540 2002.03.25 by dune
#define NV_CDMA_TX_LIN_MASTER_SIZ		36
#define NV_NUM_PA_RANGES				4

typedef struct
{
  int2      offset;
  byte      slope[NV_CDMA_TX_LIN_MASTER_SIZ];
} nv_tx_linearizer_type;
 
typedef struct {
  int1      nv_cdma_tx_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  int1      nv_cdma_tx_slp_vs_temp[NV_TEMP_TABLE_SIZ];
  int1      nv_cdma_tx_comp_vs_freq[NV_FREQ_TABLE_SIZ];
} nv_tx_comp_type;

//End 03.25
// TM540 2002.07.19 by dune A.
#define NV_MAX_DIAL_DIGITS 32

typedef struct {
	byte  cb_len;  /* length of NAI */
	byte  cb_data[NV_MAX_DIAL_DIGITS]; 
} nv_sms_cb_type;
//End 07.19
//////////////////////////////////////////

#define NV_FM_TXPWR_SIZE          8     /* Analog TX power level size */

/* Type for Analog (FM) TX power levels                                    */

typedef struct {
  word  level[NV_FM_TXPWR_SIZE];        /* power levels */
} nv_fm_txpwr_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#define NV_RAS_TABLE_SIZE         17    /* TX/RX RAS table */

/* Type for TX/RX Ras Table                                                */

typedef struct {
  word  value[NV_RAS_TABLE_SIZE];       /* RAS value */
} nv_ras_table_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#define NV_COMP_FREQ_TABLE_SIZE   10    /* TX/RX Comp Freq table */

/* Type for TX/RX Comp Freq Table                                          */

typedef struct {
  word  value[NV_COMP_FREQ_TABLE_SIZE];       
} nv_comp_freq_table_type;

typedef struct {
  word  value[NV_COMP_FREQ_TABLE_SIZE];       
} nv_cdma_temp_offset_type; 
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#define NV_COMP_TEMP_TABLE_SIZE   8     /* TX/RX Comp Temperature table */

/* Type for TX/RX Comp Temperatrue Table                                   */

typedef struct {
  int1  value[NV_COMP_TEMP_TABLE_SIZE];       
} nv_comp_temp_table_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#define NV_BATT_TABLE_SIZE        5     /* battery table size */

/* Type for battery table                                                  */

typedef struct {
  byte  batt[NV_BATT_TABLE_SIZE];      /* batt value */
} nv_batt_table_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#define NV_INFORMATION_SIZE      16     /* Information size */

typedef struct {
  byte      info[NV_INFORMATION_SIZE];  /* Information */
} nv_information_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#define NV_V_SW_TABLE_SIZE   16    

/* Type for V_sw VS Transmission Power                                     */

typedef struct {
  word  value[NV_V_SW_TABLE_SIZE];       
} nv_v_sw_vs_txpwr_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#define NV_TX_COMP_VS_FREQ_TABLE_SIZE   5    

/* Type for TX comp VS high Freq Table                                     */

typedef struct {
  int1  value[NV_TX_COMP_VS_FREQ_TABLE_SIZE];       
} nv_tx_comp_vs_hfreq_table_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for TX comp VS low Freq Table                                      */

typedef struct {
  int1  value[NV_TX_COMP_VS_FREQ_TABLE_SIZE];       
} nv_tx_comp_vs_lfreq_table_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for TX comp VS middle Freq Table                                   */

typedef struct {
  int1  value[NV_TX_COMP_VS_FREQ_TABLE_SIZE];       
} nv_tx_comp_vs_mfreq_table_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for TX comp. boundary type                                         */

typedef struct {
  word  high_freq;
  word  low_freq;
} nv_tx_comp_boundary_type;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

/* Type for battery compensation type                                      */

typedef struct {
  byte  backlight_drop;            /* drop level while the backlight is on */
  byte  txon_drop;                 /* drop level while TX is on */
  byte  paon_drop;                 /* drop level while PA is on */
  byte  led_drop;                  /* drop level while CALL LED is on */
} nv_batt_filter_type;


//KCH--2002.03.20
typedef struct {
  byte      digits[4];    /* BREW DNS IP array */
} nv_brew_secondary_ip_type;

//lkg 2001.10.5 for LG_TM525_BREW
typedef struct {
  byte      letters[64];            // BREW SERVER 02.08.29
} nv_brew_server_type;

typedef struct {
  byte      digits[1];      /* BREW Carrier id */
} nv_brew_carrier_id_type;

// by kok 03.03.28
#ifdef _USC
#define		BREW_BKEY_LETTERS	16
#else
#define		BREW_BKEY_LETTERS	16
#endif

typedef struct {
	byte      letters[BREW_BKEY_LETTERS];            /* BREW SERVER */
} nv_brew_bkey_type;

#define NV_MAX_PAP_USER_ID_LENGTH  64    /* Max of 64 chars in User ID */
#define NV_MAX_PAP_PASSWORD_LENGTH 14    /* Max of 14 chars in Password */

typedef struct {
  byte      user_id_len;                           /* Length of user_id */
  byte      user_id[NV_MAX_PAP_USER_ID_LENGTH];    /* The user_id */
} nv_pap_user_id_type;

typedef struct {
  byte      password_len;                          /* Length of password */
  byte      password[NV_MAX_PAP_PASSWORD_LENGTH];  /* The password */
} nv_pap_password_type;
//--KCH

// [Added] for tm540c by kok 02.07.23
typedef struct {
  byte    ringer_withid;
  byte    ringer_noid;
  byte    ringer_roam;
} nv_sound_ringers_type;


typedef struct {
  byte    service;
  byte    minute;
  byte    call_connect;
} nv_sound_alerts_type;

typedef struct {
  byte    size;
  byte    color;
} nv_edit_font_type;

typedef struct {
  byte    menu_icon;
  byte    clock;
  byte    theme;
} nv_display_set_type;

typedef struct {
  byte    wall_paper;
  byte    screen_saver;
  byte    power_on;
  byte    power_off;
} nv_display_screen_type;

typedef struct {
  byte    main_lcd;
  byte    sub_lcd;
} nv_contrast_lvl_type;

typedef struct {
  byte    application;
  byte    browser;
} nv_messaging_set_type;

typedef struct {
  word    pim_id;
  word    form_id;
  word    shell_id;
  byte    call_answer;
  byte    language;
} nv_phone_setup_type;

typedef struct {
  byte		choice_city;
  dword		line_longitude;  //  long int -> dword
} nv_wclock_choice_type;

typedef struct {
  byte    voice_guide;
  byte    theme_effect;
} nv_sound_etc_type;

typedef struct {
  byte    password;
  byte    guard;
} nv_web_set_type;

typedef struct {
  byte    incoming_call;
  byte    missed_call;
  byte    new_sms_alert;
  byte    reminders;
  byte    standby;
} nv_sub_color_type;

typedef struct {
  byte    alert;
  byte    voicemail;
  byte    textmsg;
} nv_sms_sound_type;

#define NV_MAX_EMERGENCY_NUM_TYPE  48+1    /* Max of nv_emergency_num_type entry*/

typedef struct {
  byte  emergency_num[NV_MAX_EMERGENCY_NUM_TYPE];
} nv_emergency_num_type;

typedef struct {
    byte center_value; // Center contrast value
    byte change_value; // Contrast % change value
    byte hi_limit_value; // 100 % Contrast value
    byte low_limit_value; // 0 % Contrast value
} nv_default_contrast_adjust_type;










typedef struct{	
	/* Searching WCDMA Channel setting */
	word wcdma_ch_set;
	/* user selected frequency UARFCN */
	uint16	user_uarfcn;	/* 10,562 ~ 10,842 */
}nv_channel_set_type;



typedef struct { 
  /* NAM */
  byte                                             nam;
  /* network selection mode preference */
  word                   net_sel_mode;
} nv_net_sel_mode_pref_type;


typedef struct { 
  byte                                             nam;
  word                      acq_order;
} nv_acq_order_pref_type;



typedef struct { 
  /* NAM */
  byte                                             nam;
  /* service domain preference */
  word                     srv_domain;
} nv_srv_domain_pref_type;
// End of insertion for TM540C   by KOK

#define THEME1_OTA_TEST					0x00000001 // by GihoKwak  for KTF OTA TestCode //LSG_OTA/*20070702 LEEGangui OTA V2.1.2 porting*/
#define THEME2_FREEZONE_TEST			0x00000002 /* 20080118 LEEGangui Freezone Test code 삽입 및 삭제*/
#define THEME3_PRACH_ADAPT_RAND_ACC		0x00000004	// Theme.2: PRACH Adaptive Random Access (LL)
#define THEME4_MAX_PWR_IN_RLCRETX		0x00000008 // Theme.9: Max Power in RLC Retransmission
#define THEME5_RLC_RESET_TRY			0x00000010 // Theme.
#define THEME6_IGNORE_MR_RLC_RESET	 	0x00000040 // Theme.
#define THEME7_IGNORE_MR_IN_ASU			0x00000020 // Theme.
#define NUM_TDR_LOG_ITEM_MAX  			31

typedef struct
{
	uint16			log_item[NUM_TDR_LOG_ITEM_MAX];
	uint16				cnt;
} nv_log_item_list_type;

typedef struct
{
	uint32			ss_mask[NUM_TDR_LOG_ITEM_MAX];	//메모리 절약을 위해 ss_mask의 LSB 16bit 를 에 ss_id로 사용한다.
//	uint16			ss_id[NUM_TDR_LOG_ITEM_MAX];
	uint16			cnt;
} nv_msg_item_list_type;

typedef struct
{
	uint16			event_item[NUM_TDR_LOG_ITEM_MAX];
	uint16				cnt;
} nv_event_item_list_type;

typedef struct
{
	boolean oprt;
    boolean compress;
	boolean always_save;
	boolean fat_save;
	boolean forground_save;	
	byte 	save_file_num;
}nv_log_item_config_type;


#pragma pack()

/*=========================================================================*/

/* NVM items union type.  The union is ordered according to the            */
/* NV_xxx_I enum items ordering.  Note that when the caller defines        */
/* or allocates a buffer of this union type, the largest member of         */
/* this union defines the size, and caution should be then exercised.      */
/* The largest member is nv_sms_type                                       */

/*-------------------------------------------------------------------------*/

typedef union {

/*-------------------------------------------------------------------------*/

/* Physical NAM parameters.                                                */

/*-------------------------------------------------------------------------*/

/* Type for NV_ESN_I item.                                                 */
/* -----------------------                                                 */

  nv_esn_type        esn;

/* Type for NV_ESN_CHKSUM_I item.                                          */
/* ------------------------------                                          */

  nv_esn_chksum_type esn_chksum;

/* Type for NV_VERNO_MAJ_I item.                                           */
/* -----------------------------                                           */
/* This is the NV major version number.  Changing the major version        */
/* number forces a NV memory initialization to default values.             */

  byte         verno_maj;

/* Type for NV_VERNO_MIN_I item.                                           */
/* -----------------------------                                           */
/* This is the NV minor version number.  This value is stored for          */
/* information purpose only.                                               */

  byte         verno_min;

/* Type for NV_SCM_I item.                                                 */
/* -----------------------                                                 */
/* The SCM is 8 bits, per CAI section 6.3.3.                               */

  byte         scm;

/* Type for NV_SLOT_CYCLE_INDEX_I item.                                    */
/* ------------------------------------                                    */
/* The slot cycle index is 3 bits, per CAI section 1.1.2.2.                */

  byte         slot_cycle_index;

/* Type for NV_MOB_CAI_REV_I item.                                         */
/* -------------------------------                                         */
/* The Mobile CAI revision is 8 bits, per CAI section 1.1.2.2. and as      */
/* specified for each CAI revision in the title section.                   */

  byte         mob_cai_rev;

/* Type for NV_MOB_FIRM_REV_I item.                                        */
/* --------------------------------                                        */
/* Software version number.  16 bits per CAI section 1.1.2.2.              */

  word         mob_firm_rev;

/* Type for NV_MOB_MODEL_I item.                                           */
/* -----------------------------                                           */
/* Mobile model.  8 bits per CAI section 1.1.2.2.                          */

  byte         mob_model;

/* Type for NV_CONFIG_CHKSUM_I item.                                       */
/* ---------------------------------                                       */

  nv_config_chksum_type       config_chksum;

/*-------------------------------------------------------------------------*/

/* NAM items.                                                              */

/* Type for NV_PREF_MODE_I item.                                           */
/* -----------------------------                                           */

  nv_pref_mode_type  pref_mode;

/* -------------------------------                                         */
  nv_sys_pref_type         system_pref;

/* Type for NV_CDMA_PREF_SERV_I item.                                      */
/* -----------------------------                                           */

  nv_pref_serv_type   cdma_pref_serv;

/* Type for NV_ANALOG_PREF_SERV_I item.                                    */
/* ------------------------------------                                    */

  nv_pref_serv_type   analog_pref_serv;  

/* Type for NV_CDMA_SID_LOCK_I item.                                       */
/* ---------------------------------                                       */

  nv_sid_lock_type      cdma_sid_lock;

/* Type for NV_CDMA_SID_ACQ_I item.                                        */
/* --------------------------------                                        */

  nv_sid_acq_type       cdma_sid_acq;

/* Type for NV_ANALOG_SID_LOCK_I item.                                     */
/* -----------------------------------                                     */

  nv_sid_lock_type      analog_sid_lock;

/* Type for NV_ANALOG_SID_ACQ_I item.                                      */
/* ----------------------------------                                      */

  nv_sid_acq_type       analog_sid_acq;

/* Type for NV_ANALOG_FIRSTCHP_I item.                                     */
/* -----------------------------------                                     */

  nv_firstchp_type      analog_firstchp;

/* Type for NV_ANALOG_HOME_SID_I item.                                     */
/* -----------------------------------                                     */

  nv_sid_type           analog_home_sid;

/* Type for NV_ANALOG_REG_I item.                                          */
/* ------------------------------                                          */

  nv_analog_reg_type       analog_reg;

/* Type for NV_PCDMACH_I item.                                             */
/* ---------------------------                                             */

  nv_cdmach_type           pcdmach;

/* Type for NV_SCDMACH_I item.                                             */
/* ---------------------------                                             */

  nv_cdmach_type           scdmach;

/* Type for NV_PPCNCH_I item.                                              */
/* --------------------------                                              */

  nv_cdmach_type           ppcnch;

/* Type for NV_SPCNCH_I item.                                              */
/* --------------------------                                              */

  nv_cdmach_type           spcnch;

/* Type for NV_NAM_CHKSUM_I item.                                          */
/* ------------------------------                                          */

  nv_nam_chksum_type       nam_chksum;

/* Type for NV_A_KEY_I item.                                               */
/* -------------------------                                               */

  nv_a_key_type   a_key;

/* Type for NV_A_KEY_CHKSUM_I item.                                        */
/* --------------------------------                                        */

  nv_a_key_chksum_type   a_key_chksum;

/* Type for NV_SSD_A_I item.                                               */
/* -------------------------                                               */

  nv_ssd_type     ssd_a;

/* Type for NV_SSD_A_CHKSUM_I item.                                        */
/* --------------------------------                                        */

  nv_ssd_chksum_type     ssd_a_chksum;

/* Type for NV_SSD_B_I item.                                               */
/* -------------------------                                               */

  nv_ssd_type     ssd_b;

/* Type for NV_SSD_B_CHKSUM_I item.                                        */
/* --------------------------------                                        */

  nv_ssd_chksum_type     ssd_b_chksum;

/* Type for NV_COUNT_I item.                                               */
/* -------------------------                                               */

  nv_count_type   count;

//temp imei
/* International Mobile Equipment Identity */
nv_ue_imei_type 																 ue_imei;

/*-------------------------------------------------------------------------*/

/* MIN items.                                                              */

/*-------------------------------------------------------------------------*/

/* Type for NV_MIN1_I item.                                                */
/* ------------------------                                                */

  nv_min1_type       min1;

/* Type for NV_MIN2_I item.                                                */
/* ------------------------                                                */

  nv_min2_type       min2;

/* Type for NV_IMSI_T_S1_I item.                                           */
/* -----------------------------                                           */

  nv_min1_type       imsi_t_s1;

/* Type for NV_IMSI_T_S2_I item.                                           */
/* -----------------------------                                           */

  nv_min2_type       imsi_t_s2;
/* Type for NV_MOB_TERM_HOME_I item.                                       */
/* ---------------------------------                                       */

  nv_mob_term_type    mob_term_home;

/* Type for NV_MOB_TERM_FOR_SID_I item.                                    */
/* ------------------------------------                                    */

  nv_mob_term_type       mob_term_for_sid;

/* Type for NV_MOB_TERM_FOR_NID_I item.                                    */
/* ------------------------------------                                    */

  nv_mob_term_type       mob_term_for_nid;

/* Type for NV_ACCOLC_I item.                                              */
/* --------------------------                                              */

  nv_accolc_type     accolc;

/* Type for NV_SID_NID_I item.                                             */
/* ---------------------------                                             */

  nv_sid_nid_type    sid_nid;

/* Type for NV_MIN_CHKSUM_I item.                                          */
/* ------------------------------                                          */

  nv_min_chksum_type    min_chksum;

/*-------------------------------------------------------------------------*/

/* Operational NAM settings.                                               */

/*-------------------------------------------------------------------------*/

/* Type for NV_CURR_NAM_I item.                                            */
/* ----------------------------                                            */
/* This type holds the id of the current NAM (0-3) and is then used to     */
/* identify or index into any parameter which is NAM specific.             */

  byte          curr_nam;

/* Type for NV_ORIG_MIN_I item.                                            */
/* -----------------------------                                           */
/* This type holds the id of the MIN (0-1) within the current NAM (0-3)    */
/* which specifies the MIN used for call origination.  This id may be      */
/* changed by the user and is retained during powerdown.                   */

  nv_orig_min_type  orig_min;

/* Type for NV_AUTO_NAM_I item.                                            */
/* ----------------------------                                            */
/* If auto nam is set then the phone will automatically switch to the      */
/* the new NAM if it is defined as one of the four NAMs and if the phone   */
/* has matched the SID of this new NAM as it roamed into a new SID.        */

  boolean      auto_nam;

/* Type for NV_NAME_NAM_I item.                                            */
/* -----------------------------                                           */
/* This type holds the name of each NAM.                                   */

  nv_name_nam_type  name_nam;

/*-------------------------------------------------------------------------*/

/* Semi-permanent analog registration parameters.                          */

/*-------------------------------------------------------------------------*/

/* Type for NV_NXTREG_I item.                                              */
/* ----------------------------                                            */
/* Holds the registration count per CAI section 2.3.4.1.                   */

  dword        nxtreg;

/* Type for NV_LSTSID_I item.                                              */
/* --------------------------                                              */
/* Holds the last SID registered to, per CAI section 2.3.4.1.              */

  word         lstsid;

/* Type for NV_LOCAID_I item.                                              */
/* --------------------------                                              */
/* Holds the location area ID, per CAI section 2.3.4.2.                    */

  word         locaid;

/* Type for NV_PUREG_I item.                                               */
/* -------------------------                                               */
/* Holds the powerup registration identifier, per CAI section 2.3.4.2.     */

  boolean      pureg;

/*-------------------------------------------------------------------------*/

/* Semi-permanent CDMA registration parameters.                            */

/*-------------------------------------------------------------------------*/

/* Type for NV_ZONE_LIST_I item.                                           */
/* -----------------------------                                           */

  nv_zone_list_type        zone_list;

/* Type for NV_SID_NID_LIST_I item.                                        */
/* --------------------------------                                        */
/* Holds the SID+NID list, per CAI section 6.3.4.                          */

  nv_sid_nid_pair_type     sid_nid_list;

/* Type for NV_DIST_REG_I item.                                            */
/* ----------------------------                                            */

  nv_dist_reg_type         dist_reg;

/* Type for NV_LAST_CDMACH_I item.                                         */
/* -------------------------------                                         */

  nv_cdmach_type           last_cdmach;

/*-------------------------------------------------------------------------*/

/* Timers.                                                                 */
            
/*-------------------------------------------------------------------------*/

/* Type for NV_CALL_TIMER_I item.                                          */
/* ------------------------------                                          */

  nv_call_time_type   call_timer;

/* Type for NV_CALL_TIMER_G_I item.                                          */
/* ------------------------------                                          */

  nv_run_time_type   call_timer_g;

/* Type for NV_AIR_TIMER_I item.                                           */
/* ------------------------------                                          */

  nv_call_time_type   air_timer;

/* Type for NV_ROAM_TIMER_I item.                                          */
/* ------------------------------                                          */

  nv_call_time_type   roam_timer;

/* Type for NV_LIFE_TIMER_I item.                                          */
/* ------------------------------                                          */

  nv_call_time_type   life_timer;

/* Type for NV_LIFE_TIMER_G_I item.                                          */
/* ------------------------------                                          */

  nv_run_time_type   life_timer_g;

/* Type for NV_RUN_TIMER_I item.                                           */
/* ------------------------------                                          */

  nv_run_time_type    run_timer;

/*-------------------------------------------------------------------------*/

/* Speed dial numbers.                                                     */

/*-------------------------------------------------------------------------*/

/* Type for NV_DIAL_I item.                                                */
/* ------------------------                                                */

  nv_dial_type       dial;
  nv_dial_type_gp	dial_gp;
/* Type for NV_STACK_I item.                                               */
/* -------------------------                                               */

  nv_stdial_type       stack;


  nv_stdial_type        stack_2300w;

  nv_stdial_type        stack_dm110;    
/* Type for NV_STACK_IDX_I item.                                           */
/* -----------------------------                                           */

  nv_stack_idx_type  stack_idx;

  nv_stack_idx_2300w_type stack_idx_2300w;

  nv_stack_idx_dm110_type stack_idx_dm110;
/*-------------------------------*/
  nv_dial_type redial;
/*-------------------------------------------------------------------------*/

/* Page messages.                                                          */

/*-------------------------------------------------------------------------*/

/* Type for NV_PAGE_SET_I item.                                            */
/* ----------------------------                                            */

  nv_page_set_type   page_set;

/*-------------------------------------------------------------------------*/

/* Type for NV_PAGE_MSG_I item.                                            */
/* ----------------------------                                            */

  nv_page_msg_type   page_msg;

/*-------------------------------------------------------------------------*/

/* Volumes.                                                                */

/*-------------------------------------------------------------------------*/

/* Type for NV_EAR_LEVEL_I item.                                           */
/* -----------------------------                                           */
/* Volume is from 1 (min) to 255 (max) and 0 means OFF (or SILENCE).       */

  byte         ear_level;

/* Type for NV_SPEAKER_LEVEL_I item.                                       */
/* ---------------------------------                                       */
/* Volume is from 1 (min) to 255 (max) and 0 means OFF (or SILENCE).       */

  byte         speaker_level;

/* Type for NV_RINGER_LEVEL_I item.                                        */
/* --------------------------------                                        */
/* Volume is from 1 (min) to 255 (max) and 0 means OFF (or SILENCE).       */

  byte         ringer_level;

/* Type for NV_BEEP_LEVEL_I item.                                          */
/* -----------------------------                                           */
/* Volume is from 1 (min) to 255 (max) and 0 means OFF (or SILENCE).       */

  byte         beep_level;

/*-------------------------------------------------------------------------*/

/* Tones.                                                                  */

/*-------------------------------------------------------------------------*/

/* Type for NV_CALL_BEEP_I item.                                           */
/* -----------------------------                                           */
/* When set the user is beeped during a call once a minute on the          */
/* 50 seconds mark.                                                        */

  boolean      call_beep;

/* Type for NV_RINGER_TYPE_I item.                                         */
/* -----------------------                                                 */
  byte    ringer_type;

/* Type for NV_CONT_KEY_DTMF_I item.                                       */
/* ---------------------------------                                       */
/* When set this means that manual DTMF tones should be sent as continuous */
/* instead of as burst tones.                                              */
  
  boolean      cont_key_dtmf;

/* Type for NV_CONT_STR_DTMF_I item.                                       */
/* ---------------------------------                                       */
/* When set this means that string DTMF tones should be sent as continuous */
/* instead of as burst tones.                                              */

  boolean      cont_str_dtmf;

/* Type for NV_SVC_AREA_ALERT_I item.                                      */
/* ----------------------------------                                      */
/* When set this means that the phone beeps whenever it leaves a service   */
/* area and whenever it enters a service area.                             */

  boolean      svc_area_alert;

/* Type for NV_CALL_FADE_ALERT_I item.                                     */
/* -----------------------------------                                     */
/* When set this means that the phone beeps whenever a call fades.         */

  boolean      call_fade_alert;

/*-------------------------------------------------------------------------*/

/* Various phone settings.                                                 */

/*-------------------------------------------------------------------------*/

/* Type for NV_BANNER_I item.                                              */
/* --------------------------                                              */

  nv_banner_type  banner;

/* Type for NV_LCD_I item.                                                 */
/* --------------------------                                              */
/* Specifies handset brightness, with 1 lowest, 255 highest, and 0 means   */
/* blank (lights out).                                                     */

  byte         lcd;

/* Type for NV_AUTO_POWER_I item.                                          */
/* ------------------------------                                          */
/* This values specifies, in units of ten minutes, how long the phone      */
/* should stay in power on when ignition is turned off:                    */
/*                                                                         */
/* 0        - power off when ignition is turned off                        */
/* 1-254    - stay in power on, range is from 10 minutes to 42 hours       */
/* 255      - do not ever power down (good for testing)                    */

  byte         auto_power;

/* Type for NV_AUTO_ANSWER_I item.                                         */
/* -------------------------------                                         */

  nv_auto_answer_type   auto_answer;

/* Type for NV_AUTO_REDIAL_I item.                                         */
/* -------------------------------                                         */

  nv_auto_redial_type   auto_redial;

/* Type for NV_AUTO_HYPHEN_I item.                                         */
/* -------------------------------                                         */
/* When set the phone inserts hyphens automatically after 4, 7, 10, and 11 */
/* digits (i.e. 1-619-587-1121).  When cleared no hyphens are entered.     */

  boolean         auto_hyphen;

/* Type for NV_BACK_LIGHT_I item.                                          */
/* ------------------------------                                          */
/* This values specifies how many seconds should pass before the           */
/* backlighting is turned off, starting from the last moment when any      */
/* key was touched:                                                        */
/*                                                                         */
/* 0        - backlight never on                                           */
/* 1-10     - number of seconds before turning off                         */
/* 11-254   - illegal value                                                */
/* 255      - backlight never off                                          */

  byte      back_light;

/* Type for NV_AUTO_MUTE_I item.                                           */
/* -----------------------------                                           */
/* When set this causes the phone to mute the car stereo when a call is    */
/* started and unmute the car stereo when the call is ended.               */

  boolean      auto_mute;

/*-------------------------------------------------------------------------*/

/* Locks and restrictions.                                                 */

/*-------------------------------------------------------------------------*/

/* Type for NV_MAINTRSN_I item.                                            */
/* ---------------------------                                             */

  nv_maintrsn_type     maintrsn;

/* Type for NV_LCKRSN_P_I item.                                            */
/* -----------------------------                                           */

  nv_lckrsn_type     lckrsn_p;

/* Type for NV_LOCK_I item.                                                */
/* ------------------------                                                */
/* Set when the phone is locked (from the keypad), cleared when unlocked   */
/* (from the keypad).                                                      */

  byte      lock;

/* Type for NV_LOCK_CODE_I item.                                           */
/* -----------------------------                                           */

  nv_lock_code_type lock_code;

/* Type for NV_AUTO_LOCK_I item.                                           */
/* ---------------------------------                                       */
/* When set this means that everytime the phone is powered down it is      */
/* electronically locked and must be unlocked via the lock code.           */

  boolean      auto_lock;

/* Type for NV_CALL_RSTRC_I item.                                          */
/* ------------------------------                                          */
/* Word holding call restrictions bit map.  If the word is cleared         */
/* (all zeros) then no call restrictions are in place.                     */

  word         call_rstrc;

/* Type for NV_SEC_CODE_I item.                                            */
/* ----------------------------                                            */

  nv_sec_code_type   sec_code;

/* Type for NV_HORN_ALERT_I item.                                          */
/* ------------------------------                                          */
/* When set the horn sounds if the phone rings while ignition is off.      */

  boolean      horn_alert;

/*-------------------------------------------------------------------------*/

/* Error log.                                                              */

/*-------------------------------------------------------------------------*/

/* Type for NV_ERR_LOG_I item.                                             */
/* ---------------------------                                             */

  nv_err_log_type    err_log;

/*-------------------------------------------------------------------------*/


/* Miscellaneous items.                                                    */

/* Type for NV_UNIT_ID_I item.                                             */
/* ---------------------------                                             */

  dword             unit_id;

/* Type for NV_FREQ_ADJ_I item (table).                                    */
/* ------------------------------------                                    */

  nv_freq_adj_type  freq_adj;


/*-------------------------------------------------------------------------*/

/* Type for peek operation.                                                */
/* ------------------------                                                */

  nv_peek_type     peek;


/*-------------------------------------------------------------------------*/

/* Type for poke operation.                                                */
/* ------------------------                                                */

  nv_poke_type     poke;


/*-------------------------------------------------------------------------*/

/* Type for NV_VBATT_I item.                                               */
/* -----------------------------                                           */

   nv_minmax_type     vbatt;


/*-------------------------------------------------------------------------*/

/* Type for NV_FM_TX_PWR_I item.                                           */
/* -------------------------------                                         */

  nv_fm_tx_pwr_type   fm_tx_pwr;


/*-------------------------------------------------------------------------*/

/* Type for NV_FR_TEMP_OFFSET_I item.                                      */
/* -------------------------------                                         */

  nv_fr_temp_offset_type  fr_temp_offset;  


/*-------------------------------------------------------------------------*/

/* Type for NV_CDMA_TX_LIMIT_I item.                                       */
/* ---------------------------------                                       */

  byte    cdma_tx_limit;


/*-------------------------------------------------------------------------*/

/* Type for   NV_FM_RSSI_I  item.                                          */
/* ---------------------------------                                       */

  nv_minmax_type    fm_rssi;


/*-------------------------------------------------------------------------*/

/* Type for   NV_CDMA_RIPPLE_I item.                                       */
/* ---------------------------------                                       */

  byte    cdma_ripple[ NV_RIPPLE_COMP_TABLE_SIZ];


/*-------------------------------------------------------------------------*/

/* Type for   NV_CDMA_RX_OFFSET_I item.                                    */
/* ---------------------------------                                       */

  byte    cdma_rx_offs[ NV_RX_OFFSET_TABLE_SIZ];


/*-------------------------------------------------------------------------*/

/* Type for   NV_CDMA_RX_POWER_I item.                                     */
/* ---------------------------------                                       */

  byte    cdma_rx_pwr[ NV_RX_POWER_TABLE_SIZ];


/*-------------------------------------------------------------------------*/

/* Type for   NV_CDMA_RX_ERROR_I item.                                     */
/* ---------------------------------                                       */

  byte    cdma_rx_err[ NV_RX_ERROR_TABLE_SIZ];


/*-------------------------------------------------------------------------*/

/* Type for   NV_CDMA_TX_SLOPE_1_I item.                                   */
/* ---------------------------------                                       */

  byte    cdma_tx_slp1[ NV_TX_SLOPE_1_TABLE_SIZ];


/*-------------------------------------------------------------------------*/

/* Type for   NV_CDMA_TX_SLOPE_2_I item.                                   */
/* ---------------------------------                                       */

  byte    cdma_tx_slp2[ NV_TX_SLOPE_2_TABLE_SIZ];


/*-------------------------------------------------------------------------*/

/* Type for   NV_CDMA_TX_ERROR_I item.                                     */
/* ---------------------------------                                       */

  byte    cdma_tx_err[ NV_TX_NON_LIN_ERR_TABLE_SIZ];


/*-------------------------------------------------------------------------*/

/* Type for   NV_PA_CURENT_CTL_I item.                                     */
/* ---------------------------------                                       */

  byte    pa_cur_ctl[ NV_HDET_TABLE_SIZ];


/* Type for   NV_SONY_ATTEN_1_I                                            */
/* ---------------------------------                                       */

  byte    sony_atten_1;


/* Type for   NV_SONY_ATTEN_2_I                                            */
/* ---------------------------------                                       */

  byte    sony_atten_2;

/*-------------------------------------------------------------------------*/

/* Type for   NV_VOC_GAIN_I                                                */
/* ---------------------------------                                       */

  word    voc_gain;


/*-------------------------------------------------------------------------*/

/* Type for   NV_SPARE_1_I                                                 */
/* ---------------------------------                                       */

  word    spare_1;

/*-------------------------------------------------------------------------*/

/* Type for   NV_SPARE_2_I                                                 */
/* ---------------------------------                                       */

  word    spare_2;

/*-------------------------------------------------------------------------*/

/* Type for NV_DATA_IO_MODE_I item.                                        */
/* -------------------------------                                         */

  byte    data_io_mode;


/*-------------------------------------------------------------------------*/

/* Type for NV_DATA_MODE_ENABLED_I item.                                   */
/* it is changed to  NV_DM_IO_MODE_I                                         */

  byte    dm_io_mode;


/*-------------------------------------------------------------------------*/

/* Type for NV_DATA_MODE_ENABLED_I item.                                   */
/*it changed to NV_DATA_SRVC_STATE_I                                        */

  boolean    data_srvc_enabled;

/*-------------------------------------------------------------------------*/

/* Type for NV_IDLE_DATA_TIMEOUT_I item.                                   */
/* -------------------------------                                         */

  word      idle_data_timeout;

/*-------------------------------------------------------------------------*/

/* Type for NV_MAX_TX_ADJ_I item.                                          */
/* -------------------------------                                         */

  byte      max_tx_adj;

/*-------------------------------------------------------------------------*/

/* Type for NV_INI_MUTE_I item.                                            */
/* -------------------------------                                         */

  byte      init_mute;

/*-------------------------------------------------------------------------*/

/* Type for NV_FACTORY_INFO_I item.                                        */
/* -------------------------------                                         */

  //byte      fact_info[ NV_FACTORY_INFO_SIZ];
  nv_factory_info_type   fact_info;
/*-------------------------------------------------------------------------*/

/* Type for   NV_SONY_ATTEN_3_I                                            */
/* ---------------------------------                                       */

  byte    sony_atten_3;

/*-------------------------------------------------------------------------*/

/* Type for   NV_SONY_ATTEN_4_I                                            */
/* ---------------------------------                                       */

  byte    sony_atten_4;

/*-------------------------------------------------------------------------*/

/* Type for   NV_SONY_ATTEN_5_I                                            */
/* ---------------------------------                                       */

  byte    sony_atten_5;

/* Type for  NV_DM_ADDR_I                                                  */
/* ---------------------------------                                       */

  byte    dm_addr;
/* Type for  NV_CDMA_PN_MASK_I                                             */
/* ---------------------------------                                       */

  byte    cdma_pn_mask;

/* Type for  NV_SEND_TIMEOUT_I                                             */
/* ---------------------------------                                       */

  byte    send_timeout;
/*-------------------------------------------------------------------------*/

  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  FM mode TX_AGC_ADJ initial setting vs power, frequency, and temperature
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  byte fm_agc_set_vs_pwr[NV_PWR_TABLE_SIZ];
  int1 fm_agc_set_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_set_vs_temp[NV_TEMP_TABLE_SIZ];

  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  FM mode TX_AGC_ADJ adjustments vs frequency, temperature, and power
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  byte fm_exp_hdet_vs_pwr[NV_PWR_TABLE_SIZ];
  byte fm_err_slp_vs_pwr[NV_PWR_TABLE_SIZ];

  byte fm_freq_sense_gain;
  nv_minmax_type     fm_lna_ctl;
  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  CDMA mode Rx AGC linearization table (to be loaded into MSM2P)
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  byte cdma_rx_lin_off_0;
  byte pcs_rx_lin_off_0;  // TM-210 
  byte cdma_rx_lin_slp[NV_CDMA_RX_LIN_SIZ];
  byte pcs_rx_lin_slp[NV_PCS_RX_LIN_SIZ]; //TM-210


  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  CDMA mode RX/TX_GAIN_COMP values vs frequency and battery voltage
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  int1 cdma_rx_comp_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_comp_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_comp_vs_volt[NV_VOLT_TABLE_SIZ];
  int1 pcs_rx_comp_vs_freq[NV_FREQ_TABLE_SIZ];  //TM-210
  int1 pcs_tx_comp_vs_freq[NV_FREQ_TABLE_SIZ];  //TM-210
  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  CDMA mode Tx AGC linearization (MSM2P data is derived from these tables)
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  word cdma_tx_lin_master_off_0;
  byte cdma_tx_lin_master_slp[NV_CDMA_TX_LIN_MASTER_SIZ];
  byte cdma_tx_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_lin_vs_volt[NV_VOLT_TABLE_SIZ];
  word pcs_tx_lin_master_off_0; //TM-210
  byte pcs_tx_lin_master_slp[NV_PCS_TX_LIN_MASTER_SIZ];//TM-210
  byte pcs_tx_lin_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  CDMA mode Tx power limit data vs temperature, battery voltage, frequency,
  TX_AGC_ADJ PDM setting, and HDET reading
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  byte cdma_tx_lim_vs_temp[NV_TEMP_TABLE_SIZ];
  int1 cdma_tx_lim_vs_volt[NV_VOLT_TABLE_SIZ];
  int1 cdma_tx_lim_vs_freq[NV_FREQ_TABLE_SIZ];
  byte cdma_exp_hdet_vs_agc[NV_CDMA_EXP_HDET_VS_AGC_SIZ];
  byte cdma_err_slp_vs_hdet[NV_CDMA_ERR_SLP_VS_HDET_SIZ];
  byte pcs_tx_lim_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  int1 pcs_tx_lim_vs_freq[NV_FREQ_TABLE_SIZ];//TM-210
  byte pcs_exp_hdet_vs_agc[NV_PCS_EXP_HDET_VS_AGC_SIZ];//TM-210
  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  CDMA RF Calibration items
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
  int1 cdma_rx_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_adj_factor;
  byte cdma_tx_lim_booster_off;
  int1 cdma_rx_slp_vs_temp[NV_TEMP_TABLE_SIZ];
  int1 cdma_tx_slp_vs_temp[NV_TEMP_TABLE_SIZ];
  int1 pa_range_vs_temp[NV_TEMP_TABLE_SIZ];
  int1 pdm1_vs_temp[NV_TEMP_TABLE_SIZ];   /*SP-510*/
  int1 pdm2_vs_temp[NV_TEMP_TABLE_SIZ];   /*SP-510*/
  int1 pdm1_vs_freq[NV_FREQ_TABLE_SIZ];   /*SP-510*/
  int1 pdm2_vs_freq[NV_FREQ_TABLE_SIZ];   /*SP-510*/
  int1 lna_switch_vs_temp[NV_TEMP_TABLE_SIZ];
  byte fm_exp_hdet_vs_temp[NV_TEMP_TABLE_SIZ];
  int1 pcs_rx_lin_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  byte pcs_adj_factor;//TM-210
  int1 pcs_rx_slp_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  int1 pcs_tx_slp_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  int1 pcs_pa_range_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  int1 pcs_pdm1_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  int1 pcs_pdm2_vs_temp[NV_TEMP_TABLE_SIZ];//TM-210
  int1 pcs_pdm1_vs_freq[NV_FREQ_TABLE_SIZ];//TM-210
  int1 pcs_pdm2_vs_freq[NV_FREQ_TABLE_SIZ];//TM-210

  /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
  ADC offset and gain values for calculating indecies to the above tables
   - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
/* Type for NV_THERM_I item.                                               */
/* -----------------------------                                           */

  nv_minmax_type     therm; /* RF & LCD calibration */
  nv_minmax_type     vbatt_pa; /*  */

  byte hdet_off;    /* ADC HDET reading offset */
  byte pcs_hdet_off; /* ADC HDET reading offset *///TM-210
  byte hdet_spn;    /* ADC HDET reading span */
  byte pcs_hdet_spn; /* ADC HDET reading span *///TM-210
  boolean onetouch_dial;  /* ena/dis UI one touch dialing */
  byte fm_agc_adj_vs_freq[NV_ADJ_VS_FREQ_SIZ];
  byte fm_agc_adj_vs_temp[NV_ADJ_VS_TEMP_SIZ];
  byte rf_config;
  byte r1_rise;
  byte pcs_r1_rise;//TM-210
  byte r1_fall;
  byte pcs_r1_fall;//TM-210
  byte r2_rise;
  byte pcs_r2_rise;//TM-210
  byte r2_fall;
  byte pcs_r2_fall;//TM-210
  byte r3_rise;
  byte pcs_r3_rise;//TM-210
  byte r3_fall;
  byte pcs_r3_fall;//TM-210

/* Type for  NV_PA_RANGE_STEP_CAL_I                                      */
/* -----------------------------                                         */
  byte   pa_range_step_cal;

/* Type for  NV_PCS_PA_RANGE_STEP_CAL_I                                  */
/* -----------------------------                                         */
  byte   pcs_pa_range_step_cal; //TM-210

/* Type for  NV_LNA_RANGE_POL_I                                          */
/* -----------------------------                                         */
  byte   lna_range_pol;

/* Type for  NV_PCS_LNA_RANGE_POL_I                                      */
/* --------------------------------                                      */
  byte   pcs_lna_range_pol; //TM-210

/* Type for  NV_LNA_RANGE_RISE_I                                         */
/* -----------------------------                                         */
  int1   lna_range_rise;

/* Type for  NV_PCS_LNA_RANGE_RISE_I                                     */
/* ---------------------------------                                     */
  int1   pcs_lna_range_rise;//TM-210

/* Type for  NV_LNA_RANGE_FALL_I                                         */
/* -----------------------------                                         */
  int1   lna_range_fall;

/* Type for  NV_PCS_LNA_RANGE_FALL_I                                     */
/* ---------------------------------                                     */
  int1   pcs_lna_range_fall;//TM-210

/* Type for  NV_LNA_RANGE_OFFSET_I                                       */
/* -----------------------------                                         */
  word   lna_range_offset;
      
/* Type for  NV_PCS_LNA_RANGE_OFFSET_I                                   */
/* -----------------------------------                                   */
  word   pcs_lna_range_offset;//TM-210
      
/* Type for  NV_POWER_CYCLES__I                                          */
/* -----------------------------                                         */
  dword  power_cycles;

/* Type for  NV_ALERTS_LVL_I                                             */
/* -----------------------------                                         */
  byte   alerts_lvl;

/* Type for  NV_ALERTS_LVL_SHADOW_I                                      */
/* -----------------------------                                         */
  byte   alerts_lvl_shadow;

/* Type for  NV_RINGER_LVL_SHADOW_I                                      */
/* -----------------------------                                         */
  byte   ringer_lvl_shadow;

/* Type for  NV_BEEP_LVL_SHADOW_I                                        */
/* -----------------------------                                         */
  byte   beep_lvl_shadow;

/* Type for  NV_EAR_LVL_SHADOW_I                                         */
/* -----------------------------                                         */
  byte   ear_lvl_shadow;

/* Type for  NV_TIME_SHOW_I                                              */
/* -----------------------------                                         */
  boolean time_show;

/* Type for  NV_MESSAGE_ALERT_I                                          */
/* -----------------------------                                         */
  byte    message_alert;

/* Type for  NV_AIR_CNT_I                                                */
/* -----------------------------                                         */
  nv_call_cnt_type   air_cnt;

/* Type for  NV_ROAM_CNT_I                                               */
/* -----------------------------                                         */
  nv_call_cnt_type   roam_cnt;

/* Type for  NV_LIFE_CNT_I                                               */
/* -----------------------------                                         */
  dword   life_cnt;

/* Type for  NV_DWNR_UP_CNT_I                                             */
/* -----------------------------                                         */
  dword   pwr_dwn_cnt;

/* Type for  NV_SEND_PIN_I                                               */
/* -----------------------------                                         */
  boolean   send_pin;

/* Type for  NV_AUTO_ANSWER_SHADOW_I                                     */
/* -----------------------------                                         */
  byte      auto_answer_shadow;
 
/* Type for  NV_AUTO_REDIAL_SHADOW_I                                     */
/* -----------------------------                                         */
  byte      auto_redial_shadow;

/* Type for  NV_SMS_I                                                    */
/* -----------------------------                                         */
/*  nv_sms_type   sms; */
  nv_sms_dm_type   sms;

/* Type for  NV_IMSI_MCC_I                                               */
/* -----------------------------                                         */
  nv_imsi_11_12_type  imsi_11_12;

/* Type for  NV_IMSI_T_11_12_I        *SP-510*                           */
/* -----------------------------                                         */
  nv_imsi_11_12_type  imsi_t_11_12;                                      
/* Type for  NV_IMSI_11_12_I                                             */
/* -----------------------------                                         */
  nv_imsi_mcc_type    imsi_mcc;

/* Type for  NV_IMSI_T_MCC_I           *SP-510*                          */
/* -----------------------------                                         */
  nv_imsi_mcc_type    imsi_t_mcc;         

/* Type for  NV_DIR_NUMBER_I                                             */
/* -----------------------------                                         */
  nv_dir_number_type    dir_number;


/* Type for  NV_DIR_NUMBER_PCS_I                                             */
/* -----------------------------                                         */
  nv_dir_number_type dir_number_pcs;
  nv_mob_dir_data_type mob_dir_number;          /*SP-510*/
/* Type for  NV_VOICE_PRIV_I                                             */
/* -----------------------------                                         */
  byte    voice_priv;

/* Type for NV_FSC_I item.                                              */
/* --------------------------                                              */
  nv_fsc_type  fsc;

/* Type for  NV_N1M_I                                                    */
/* -----------------------------                                         */
  byte    n1m;


/**********The following items are country specific for ISS2 ***************/
/* Type for NV_ALARMS_I item.                                              */
/* --------------------------                                              */
  nv_alarms_type  alarms;

/* Type for NV_STANDING_ALARM_I item.                                      */
/* --------------------------                                              */
  word  standing_alarm;

/* Type for NV_DIALING_PLAN_I item.                                        */
/* --------------------------                                              */
  word  dialing_plan;

/* Type for NV_ISD_STD_PASSWD_I item.                                      */
/* --------------------------                                              */
  nv_isd_std_passwd_type  isd_std_passwd;

/* Type for NV_ISD_STD_RESTRICT_I item.                                    */
/* --------------------------                                              */
  byte  isd_std_restrict;

/* Type for NV_FM_AGC_I item.                                              */
/* -----------------------                                                 */
  nv_minmax_type     fm_agc; 

/* Type for NV_FSC2_I item.                                                */
/* -----------------------                                                 */

  nv_fsc2_type        fsc2;

/* Type for NV_FSC2_CHKSUM_I item.                                         */
/* ------------------------------                                          */

  nv_fsc2_chksum_type fsc2_chksum;

/* Type for NV_WDC_I item.                                                 */
/* -----------------------                                                 */

  nv_wdc_type        wdc;

/* Type for NV_HW_CONFIG_I item.                                                 */
/* -----------------------                                                 */

  dword              hw_config;

///////////////////////// different from 600f
/////////////////////////
/* Type for NV_SELECTRING_I item.                                          */
/* ------------------------------                                          */
/* Select the ring sound!                                                  */
/*                                                                         */
/* 1-10        - Ring sound NO.                                            */
/* 1           - Default value                                             */
/* Other value - Not used!                                                 */

  byte      selectring;

/* Type for NV_AUTO_DDD_I item.                                                 */
/* -----------------------                                                 */

  word		auto_ddd;

/* Type for NV_INTER_CALL_I item.                                                 */
/* -----------------------                                                 */

  boolean		inter_call;

/* Type for NV_SMS_MODE_I item.                                                 */
/* -----------------------                                                 */

  boolean		sms_mode;

/* Type for NV_SMS_ALERT_I item.                                                 */
/* -----------------------                                                 */

  byte			sms_alert;

///////////////
//////////////next is inserted to make same code with 600F
/* Type for NV_IMSI_I item.                                                */
/* -----------------------                                                 */
  nv_imsi_type       imsi;

/* Type for NV_IMSI_ADDR_NUM_I item.                                       */
/* -----------------------                                                 */
  nv_imsi_addr_num_type imsi_addr_num;

/* Type for NV_IMSI_T_ADDR_NUM_I item.  *SP-510*                           */
/* -----------------------                                                 */
  nv_imsi_addr_num_type imsi_t_addr_num;    
/* Type for NV_ASSIGNING_TMSI_ZONE_LEN_I item.                                 */
/* -----------------------                                                 */
  nv_tmsi_zone_length_type  assigning_tmsi_zone_length;

/* Type for NV_ASSIGNING_TMSI_ZONE_I item.                                 */
/* -----------------------                                                 */
  nv_tmsi_zone_type  assigning_tmsi_zone;

/* Type for NV_TMSI_CODE_I item.                                           */
/* -----------------------                                                 */
  nv_tmsi_code_type  tmsi_code;

/* Type for NV_TMSI_EXP_I item.                                            */
/* -----------------------                                                 */
  nv_tmsi_exp_time_type tmsi_exp_timer;

/* Type for NV_HOME_PCS_FREQ_BLOCK_I item.                                 */
/* -----------------------                                                 */
  nv_home_block_type home_block;

/* Type for NV_ROAMING_LIST_I item.                                        */
/* -----------------------                                                 */
  nv_roaming_list_union_type roaming_list;

/* Type for NV_MRU_TABLE_I item.                                           */
/* -----------------------                                                 */
  nv_mru_table_type mru_table;

/* Type for OTASP "commit" operation (writes several nv items).            */
/* -----------------------                                                 */
  nv_otasp_commit_type otasp_commit;    

/* Type for NV_OTKSL_I item.                                               */
/* -----------------------                                                 */
  nv_sec_code_type   otksl;

/* Type for NV_TIMED_PREF_MODE_I item.                                     */
/* -----------------------                                                 */
  boolean      timed_pref_mode;

  boolean     call_fail_alert;
/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/

#if (TG == T_PC)
#endif /* (TG == T_PC) */

/* PJI INSERT LDP500F 1997/04/28 BEG ------------------------------------ */
  byte                  ring_sound;

#ifdef T_SMS_UI
  byte                  sms_alert;
#endif		   
  boolean               call_connect_alert;

  nv_alarm_type         alarm;

  nv_pcs_chan_table_type   pcs_chan_table;

  byte      rsvd_call_ring;

  nv_anniversary_type   anniversary; 

  nv_reservation_type   reservation;

/* ---------------------------------------------------------------------- */
/* LDP500F PJI 1997.06.07 DDD DIAL -------------------------------------- */
  boolean               auto_dial;
  nv_ddd_sto_type       ddd_sto;
  nv_ddd_dial_type      ddd_dial;
/* ---------------------------------------------------------------------- */

/* LGC500F, KIM-JINYONG, 1997/8/14 */
/* save voice-dialing flag in EEPROM */
  byte                  voice_dialing;	/* voice dialing on/off nv value */

/*----- lgc600f 97/12/19 send call time routine -----*/
  dword   send_life_cnt;
  nv_run_time_type      send_life_timer_g;
/*----- lgc600f snk end -----*/

/*------ LGC600F ALARM SETTING MENU INSERT 98/1/23 -------*/
//  boolean               alarm_set;
/*---------------- LGC600F INSERT END --------------------*/  
//#ifdef EQ_OPTION
  dword               vocoder_select;
//#endif
  

  byte voice_access[3];
/*------Next is inserted to support Anyang model  -------*/

  nv_call_cnt_type   reset_air_cnt;
  nv_call_time_type   reset_air_timer;
  byte      select_call_connect;
  byte	call_connect_level;
  boolean   disptelno;
  boolean   bcast_mode;
  nv_bcast_config_type bcast_config;
  word baudrate;
  nv_alarm_time_type alarm_time;
  nv_rsvd_call_type   rsvd_call;
  boolean alarm_flag;
  boolean sms_tma_mode;
  word      sms_orig_msg_id;
  nv_roam_main_type    roam_main;
  nv_roam_sub_type     roam_sub;
//////////////////////////////////// 2300W ////////////////////////
  nv_mru2_table_type mru2_table;                 // 구현못함 //
  boolean vibrator;
  boolean flip_answers;
  nv_dial_restrict_lvls_type dial_restrict_lvls; // 구현못함 //
  nv_dial_state_table_len_type dial_state_table_len;
  nv_dial_state_table_elem_type dial_state_table;
  byte    voice_priv_alert;
  boolean  data_qnc_enabled;     //NV_DATA_QNC_ENABLED
  byte    data_so_set;
  nv_up_link_info_type    up_link_info;         // 구현못함//
  nv_up_parms_type        up_parms;
  nv_up_cache_union_type  up_cache;
  word    elapsed_time;
  byte    pdm2;
  nv_minmax_type    rx_agc_minmax;
  nv_minmax_type    vbatt_aux;
  nv_dtaco_control_type    dtaco_control;
  byte    dtaco_interdigit_timeout;
  byte    pdm1;
  boolean bell_modem;
  byte      mic_gain_control;
  boolean   sms_set_alert;
  //nv_language_enum_type   multilang;
//  word    multilang;
  word    language_selection;    //NV_LANGUAGE_SELECTION_I 
  nv_limit_use_enum_type  limit_outgoing;  //구현못함 
  nv_limit_use_enum_type  limit_incoming;  //구현못함
  nv_limit_use_enum_type  limit_phonebook; //구현못함
  nv_limit_use_enum_type  limit_roaming;   //구현못함
  boolean    connect_alert;
  boolean    evrc_select;
  
  byte voice_access_number[3];
  byte menu_dir_num[12];//  NV_MENU_DIR_NUM_I,
  byte menu_customer_num[12] ; //NV_MENU_CUSTOMER_NUM_I,
  byte menu_prepaid_num[12]; //NV_MENU_PREPAID_NUM_I,

  ////////////////////////////// 500w /////////////////////////////////
  nv_ddd_dial_500w_type      ddd_dial_500w;
  boolean               world_restrict;
  nv_ips_num_type       ips_num;
  boolean         auto_led;
  boolean         mic_gain;
  boolean         vocoder_use;
  byte    ringertype;
  byte    ringmelody;
  nv_run_time_type send_timer_g;
  dword   send_cnt;
  byte    connect_alert_500w;
  boolean         sms_iond_alert;
  boolean       sms_msg_disp;
  boolean      auto_ans;
  boolean      ann_select;
  boolean record_way;
  nv_qc_type   qc;
  nv_iond_mymenu_type mymenu;
/////////////////////////////////////////////////////////////////////
////////////////////////  SP-510   //////////////////////////////////
  nv_enabled_type          prl_enabled;      // SP-510
  nv_enabled_type          otapa_enabled;
  nv_home_sid_nid_type     home_sid_nid; //SP-510
  /* Type for NV_DATA_MDR_MODE_I item.                                       */ 
  /* ---------------------------------                                       */
  byte                     data_mdr_mode;

//jskang 2000.10.9 : insert =====
  /* Type for NV_QDSP_SND_CTRL_I item.                                       */ 
  /* ---------------------------------                                       */
  int2                     qdsp_snd_ctrl[NV_QDSP_CAL_DATA_SIZ];

  int2                     audio_adj_phone[NV_AUDIO_ADJ_ITEM_SIZ];
  int2                     audio_adj_earjack[NV_AUDIO_ADJ_ITEM_SIZ];
  int2                     audio_adj_hfk[NV_AUDIO_ADJ_ITEM_SIZ];
//===============================
//jskang 2000.10.27 : insert =====
  int1 fm_rvc_data[NV_FREQ_TABLE_SIZ];
//===============================
  /* Type for NV_DATA_PKT_ORIG_STR_I item.                                   */
  /* -------------------------------------                                   */
  nv_data_pkt_orig_str_type  data_pkt_orig_str;

  /* Type for NV_DATA_AUTO_PACKET_DETECTION_I item.                          */
  /* -------------------------------------                                   */
  byte                     data_auto_packet_detection;
   
  
  byte                     spc_change_enabled;
  /* Type for NV_SYSTEM_PREF_I item.                                         */

/* Type for NV_FULL_SYSTEM_PREF_I item.                                    */
/* ------------------------------------                                    */
  boolean                  full_system_pref;
/* Type for NV_EVRC_PRI_I item.                                            */
/* ----------------------------                                            */
  nv_evrc_pri_enum_type    evrc_pri;
/* Type for NV_WILDCARD_SID_I item.                                        */
/* --------------------------------                                        */
  boolean                  wildcard_sid;
  nv_enabled_type          nam_lock;
/* Type for NV_SMS_ALERT_SEL_I item.                                            */
/* ----------------------------                                            */
  byte                     sms_alert_sel;
/* Type for NV_SMS_2MIN_ALERT_I item.                                            */
/* ----------------------------                                            */
  boolean                  sms_2min_alert;
//jskang 2000.10.20 : insert ===================================
/* Type for NV_SMS_DEFERRED_SEL_I item.                       */
/* ----------------------------                               */
  byte                     sms_deferred_sel;
/* Type for NV_SMS_VALIDITY_SEL_I item.                       */
/* ----------------------------                               */
  byte                     sms_validity_sel;
/* Type for NV_SMS_PRIORITY_SEL_I item.                       */
/* ----------------------------                               */
  byte                     sms_priority_sel;
/* Type for NV_SMS_DELIVERY_SEL_I item.                          */
/* ----------------------------                               */
  boolean                     sms_delivery_sel;
/* Type for NV_SMS_DEFAULT_CB_I item.                     */
/* ----------------------------                               */
  boolean                     sms_default_cb;
//==============================================================
/* nv_sid_nid_lock item													    */
//jskang 2000.10.23 : insert ===================================
/* Type for NV_VIB_LVL_I item.                                */
/* ----------------------------                               */
  byte                     vib_level;
/* Type for NV_THEME_I item.                                  */
/* ----------------------------                               */
  byte                     theme;
//==============================================================
  nv_sid_nid_lock_type     sid_nid_lock; 

  int1   fm_agc_set_vs_volt[NV_VOLT_TABLE_SIZ];
  int1   cdma_lna_comp_vs_freq[NV_FREQ_TABLE_SIZ][NV_CDMA_LNA_LIN_SIZ];//LHK 2000.04.14

  //KCH--2001.04.18 추가
  //NV_FM_FSG_VS_TEMP_I
  int1 fm_fsg_vs_temp[NV_TEMP_TABLE_SIZ];
  //--KCH

  //KCH--2001.04.30
  /* Type for NV_MM_LVL_I item.                                              */
  /* -------------------------------                                         */
  byte                     mm_lvl;

  /* Type for NV_MM_LVL_SHADOW_I item.                                       */
  /* -------------------------------                                         */
  byte                     mm_lvl_shadow;
  
  /* Type for NV_MM_SPEAKER_LVL_I item.                                      */
  /* -------------------------------                                         */
  byte                     mm_speaker_lvl;
  //--KCH

  int1 cdma_tx_temp0_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_temp1_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_temp2_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_temp3_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_temp4_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_temp5_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_temp6_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 cdma_tx_temp7_vs_freq[NV_FREQ_TABLE_SIZ];

  int1 fm_agc_temp0_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_temp1_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_temp2_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_temp3_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_temp4_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_temp5_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_temp6_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_temp7_vs_freq[NV_FREQ_TABLE_SIZ];
  

  int1 cdma_tx_fine_comp_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_fine_adj_vs_freq[NV_ADJ_VS_FREQ_SIZ];


  int1 fm_agc_pwr0_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_pwr1_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_pwr2_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_pwr3_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_pwr4_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_pwr5_vs_freq[NV_FREQ_TABLE_SIZ];
  int1 fm_agc_pwr6_vs_freq[NV_FREQ_TABLE_SIZ];  
  int1 fm_agc_pwr7_vs_freq[NV_FREQ_TABLE_SIZ];  
  byte   ab_spare[NV_AB_SPARE_SIZE];   // lko 99.11.30 for spare
  byte   pa_therm_high;                // lko 99.12.09 for power amp
  byte   pa_therm_low;                 // lko 99.12.09 for power amp                                            
 

  int1 fm_comp_therm0_freq_level[NV_FM_FREQ_LEVEL_SIZ];  
  int1 fm_comp_therm1_freq_level[NV_FM_FREQ_LEVEL_SIZ];  
  int1 fm_comp_therm2_freq_level[NV_FM_FREQ_LEVEL_SIZ];  
  int1 fm_comp_therm3_freq_level[NV_FM_FREQ_LEVEL_SIZ];  
  int1 fm_comp_therm4_freq_level[NV_FM_FREQ_LEVEL_SIZ];  
  int1 fm_comp_therm5_freq_level[NV_FM_FREQ_LEVEL_SIZ];  
  int1 fm_comp_therm6_freq_level[NV_FM_FREQ_LEVEL_SIZ];  
  int1 fm_comp_therm7_freq_level[NV_FM_FREQ_LEVEL_SIZ];  

// 2000.02.17 추가 Item...
  byte cdma_tx_tx0_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx1_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx2_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx3_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx4_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx5_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx6_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx7_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx8_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx9_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx10_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx11_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx12_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx13_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx14_lin_vs_temp[NV_TEMP_TABLE_SIZ];
  byte cdma_tx_tx15_lin_vs_temp[NV_TEMP_TABLE_SIZ];

  byte   lna_gain_pol;
  int1   lna_gain_pwr_min;
  int1   lna_gain_pwr_max;
  int2   cdma_lna_lin_off_0;
  byte   cdma_lna_lin_slp[NV_CDMA_LNA_LIN_SIZ];
  byte   lna_gain_vs_temp[NV_TEMP_TABLE_SIZ];

  nv_pref_voice_so_type    pref_voice_so;  
  
  boolean audio_agc;
  word                     up_idle_timer;
  nv_gp_up_parms_type      up_cur_parms;
  nv_gp_up_link_info_type  up_link_info_gp;
 

 
///////////////////////////////////////////////////////////////////////////////////
// 99.11.24 for rainbow
  nv_ras_table_type cdma_rxras;
  nv_ras_table_type cdma_txras;

  nv_comp_freq_table_type cdma_rxagc_vs_freq;
  nv_comp_freq_table_type cdma_txagc_vs_freq;
  nv_comp_temp_table_type cdma_rx_comp_vs_temp;
  nv_comp_temp_table_type cdma_tx_comp_vs_temp;

  nv_information_type information;

  word                hw_version;

  nv_er_mode_type    er_mode;
  nv_comp_temp_table_type cdma_htx_comp_vs_temp;
  nv_comp_temp_table_type cdma_ltx_comp_vs_temp;

  
  nv_comp_freq_table_type   freq_table;
  nv_comp_freq_table_type   cdma_htxagc_vs_freq;

  nv_comp_freq_table_type   cdma_mintxagc_vs_freq;

  nv_cdma_temp_offset_type   cdma_freq_vs_temp_offset;
 
  boolean otksl_valid ; // NV_OTKSL_VALID_I,  //2300
  nv_activation_type  activation_default ; //2300
///////////////////TM-210 ////////////////////////////////
/* Type for NV_PCS_RX_AGC_MINMAX_I item.                                   */
/* -------------------------------------                                   */
  nv_minmax_type    pcs_rx_agc_minmax;
  byte lna_gain_pol_tm210;
  int1 lna_gain_pwr_min_tm210;
  byte lna_gain_pwr_max_tm210;
  byte cdma_lna_lin_off_0_tm210;
  byte cdma_lna_lin_slp_tm210[NV_CDMA_LNA_LIN_SIZ];
  int1 lna_gain_vs_temp_tm210[NV_TEMP_TABLE_SIZ];
  
/////////////////////////////////////////////////////////////
///////////// SD500 ////////////////////////////////////////
  nv_up_access_number_type up_accessno1;
  nv_up_access_number_type up_accessno2;
/* Type for NV_UP_LINK_INFO_I item. 									   */
/* -------------------------------- 									   */
  nv_up_link_info_type_6800  up_link1_info_6800;
  nv_up_link_info_type_6800  up_link2_info_6800;
  nv_up_link_info_type_6800  up_link3_info_6800;
//  nv_up_link_info_type	up_link_info;

/* Type for NV_UP_PARMS_I item. 										   */
/* ---------------------------- 										   */
  nv_up_parms_type_6800		  up_parms_6800;
  nv_up_use_time_type_6800     up_time_6800;
  byte carrier_logo;			// CJB 00.06.07
  //word prl_version;				// CJB 00.06.07
  byte br_prompt_sel;
  byte br_alert_beep_sel;

// CJB 00.06.10 GP Backup 추가 
//	byte carrier_logo;				//1 
//	nv_banner_type banner;			
//	byte speaker_level;
	byte ringer_spkr_lvl;			  
	byte beep_spkr_lvl;				
//	byte beep_lvl_shadow;			//6
//	byte ringer_lvl_shadow;
//	byte ear_lvl_shadow;
	byte ringer_lvl;
	byte beep_lvl;
	byte ear_lvl;					//11
	nv_ringertype_type   sounds_ringer_type;
//	boolean cont_key_dtmf;
//	boolean svc_area_alert;
//	byte lock;
//	byte auto_answer;				//16
//	byte sms_alert_sel;				
//	boolean call_beep;
	boolean any_key_answer;
//	nv_sys_pref_type system_pref;  위에 선언했음.
//	nv_lock_code_type lock_code;	//21
	//TM510 추가 요청 Backup Item by LeeKH 2001.1.13
	boolean auto_volume_enabled;

	//KCH--2001.03.15

	//NV_TTY_I
	boolean                  tty;
	//NV_DATA_TRTL_ENABLED_I
	//Qualcom에서 사용 안함

	//NV_AMPS_BACKSTOP_ENABLED_I
	//Qualcom에서 사용 안함

	//--KCH
	//KCH--2001.04.19
	boolean                  enhanced_rc ;
	//nv_rc_pref_type          pref_rev_rc ;
	word					pref_rev_rc;
	word					pref_for_rc;
	//--KCH

	//KCH--2001.06.14
	dword					pcs_enc_btf;  /*Type for NV_PCS_ENC_BTF_I Item*/
	dword					cdma_enc_btf; /*Type for NV_CDMA_ENC_BTF_I Item*/
	word					subpcg_pa_warmup_delay; /*Type for NV_SUBPCG_PA_WARMUP_DELAY_I Item*/
	nv_game_settings_type	game_settings; /* Type for NV_GAME_SETTINGS_I Item */

	boolean					sms_auto_delete_menu;
	//dune-2002.05.14 M.
	byte					sms_auto_save_sel;
	word					sms_mo_max_userdata;
	//--KCH

	//KCH--2001.06.26
	byte					sms_mo_edit_mode;   // NV_SMS_MO_EDIT_MODE_I 
	boolean					sms_mo_l3_ack;      // NV_SMS_MO_L3_ACK_I 
    boolean					sms_mo_so;			// NV_SMS_MO_SO_I 
	byte					sms_voice_record;	// NV_SMS_VOICE_RECORD_I array[32]->byte by kok 02.09.18 
	//--KCH
	byte					sms_signature_sel;	// sjchang 2002.04.18 Add NV_SMS_SIGNATURE_SEL_I
	byte					sms_directview_sel;	// sjchang 2002.05.02 Add NV_SMS_DIRECT_VIEW_I

	//KCH--2001.07.23
	/* NV_ALERT_SELECT_I -- sound volume adjust item */
	boolean                  alert_select;	
	//--KCH

	//KCH--2001.08.09
	word					prl_version;
	//--KCH	
	// 2002.04.15 by dune
	word					eri_version;
	nv_wap_ip_port_type      wap_ip_port;
	// end

	//KCH--2001.09.08   NV_BREW_PRIMARY_IP_I
	nv_brew_primary_ip_type	brew_primary_ip;
	//--KCH

	//KCH--2002.03.20
	//nv_sio_baudrate_type     ds_default_baudrate;
	//nv_sio_baudrate_type     diag_default_baudrate;
	nv_pap_user_id_type     pap_user_id;			//NV_PAP_USER_ID_I
    nv_pap_password_type    pap_password;			//NV_PAP_PASSWORD_I
	word					ds_default_baudrate;	//NV_DS_DEFAULT_BAUDRATE_I 
	word					diag_default_baudrate;	//NV_DIAG_DEFAULT_BAUDRATE_I
    nv_brew_secondary_ip_type   brew_secondary_ip;			//NV_BREW_SECONDARY_IP_I
    nv_brew_server_type     brew_primary_server;	//NV_BREW_PRIMARY_SERVER_IP_I
	nv_brew_server_type     brew_secondary_server;			//NV_BREW_SERVER2_I
    nv_brew_carrier_id_type brew_carrier_id;		//NV_BREW_CARRIER_ID_I
    nv_brew_bkey_type       brew_bkey;				//NV_BREW_BKEY_I
    word					brew_wflags;			//NV_BREW_WFLAGS_I
    byte                    brew_user_auth;			//NV_BREW_USER_AUTH_I
    byte                    brew_app_policy;		//NV_BREW_APP_POLICY_I

// [Added] for TM540C   by KOK 02.08.18 
	boolean					brew_key_exp;		// NV_BREW_KEY_EXP_I
	word					brew_platform_id;	// NV_BREW_PLATFORM_ID_I
// ---------------------------------

	dword                   primary_dns;			// NV_PRIMARY_DNS_I 
    dword                   secondary_dns;			//NV_SECONDARY_DNS_I

	boolean                 data_scrm_enabled;		//NV_DATA_SCRM_ENABLED_I
	boolean		            data_trtl_enabled;		//NV_DATA_TRTL_ENABLED_I
	int1                    sio_dev_map_menu_item;	//NV_SIO_DEV_MAP_MENU_ITEM_I

	//--KCH
	// Added Item by dune 2002.03.25
	int2                     lna_range_12_offset;		// -2
	int2                     pcs_lna_range_12_offset;	// -2

	int2                     pa_range_offsets[NV_NUM_PA_RANGES];	// -3
	int2                     pcs_pa_range_offsets[NV_NUM_PA_RANGES];// -3


	int1                     im_level1;				// -4
	int1                     im_level2;
	int1                     lna_range_2_rise;
	int1                     lna_range_2_fall;
	int1                     pcs_lna_range_2_rise;
	int1                     pcs_lna_range_2_fall;
	int1                     pcs_im_level1;
	int1                     pcs_im_level2;			// -4

	int1                     cdma_lna_offset_vs_freq[NV_FREQ_TABLE_SIZ];		// -5
	int1                     cdma_lna_12_offset_vs_freq[NV_FREQ_TABLE_SIZ];
	int1                     pcs_cdma_lna_offset_vs_freq[NV_FREQ_TABLE_SIZ];
	int1                     pcs_cdma_lna_12_offset_vs_freq[NV_FREQ_TABLE_SIZ];	// -5

	byte                     nonbypass_timer;		// -6
	byte                     bypass_timer;
	byte                     agc_phase_offset;
	byte                     pcs_nonbypass_timer;
	byte                     pcs_bypass_timer;
	byte                     pcs_agc_phase_offset;	// -6

	nv_minmax_type           rx_agc_min_11;		// -1
	nv_minmax_type           pcs_rx_agc_min_11;	// -1

	nv_tx_comp_type          pcs_tx_comp0;	// -7
	nv_tx_comp_type          pcs_tx_comp1;
	nv_tx_comp_type          pcs_tx_comp2;
	nv_tx_comp_type          pcs_tx_comp3;
	nv_tx_comp_type          tx_comp0;
	nv_tx_comp_type          tx_comp1;
	nv_tx_comp_type          tx_comp2;
	nv_tx_comp_type          tx_comp3;		// -7 Act_alls.cpp 만 안되어 있음

	nv_tx_linearizer_type    cdma_tx_lin_master0;	// -8
	nv_tx_linearizer_type    cdma_tx_lin_master1;
	nv_tx_linearizer_type    cdma_tx_lin_master2;
	nv_tx_linearizer_type    cdma_tx_lin_master3;
	nv_tx_linearizer_type    pcs_tx_lin_master0;
	nv_tx_linearizer_type    pcs_tx_lin_master1;
	nv_tx_linearizer_type    pcs_tx_lin_master2;
	nv_tx_linearizer_type    pcs_tx_lin_master3;	// -8 Act_alls.cpp 만 안되어 있음

//=============================================
	int16                   gps1_gps_rf_delay;	
	int16                   gps1_cdma_rf_delay;	
	byte                    gps1_gps_rf_loss;	
	int16                   gps1_lo_cal;	
	int16                   gps1_pcs_rf_delay; 	
//==============================================Ended


    nv_channel_set_type                 wcdma_srch_ch_set;// 2번 
    nv_srv_domain_pref_type                          service_domain_pref;
	nv_acq_order_pref_type                           acq_order_pref;
    nv_net_sel_mode_pref_type                        net_sel_mode_pref;
	boolean                                          gprs_anite_gcf;

	 boolean                                          rrc_integrity_enabled;
  /* Enables Ciphering feature in the UE */
	 boolean                                          rrc_ciphering_enabled;
  /* Fake Security turned on/off in the UE */
	 boolean                                          rrc_fake_security_enabled;


	// dune-2002.03.27
	boolean                 logo_melody;
	dword					pim_rec_id;
	// dune-2002.05.14
	boolean					manner_mode_select;
	// dune-2002.06.21
	nv_band_pref_type       band_pref;
	nv_band_pref_type       band_pref_16_31;
	nv_band_pref_32_63_type band_pref_32_63;

	nv_roam_pref_type       roam_pref;

	// TM540 2002.07.03 by dune-강주일씨 요청 추가
//del by kok 02.08.19// 	boolean					brew_info_select;

	// TM540 2002.07.09 by dune-백창현씨 요청 추가
	int32                   gps1_lock;

	// TM540 2002.07.19 by dune-김종석씨 요청 추가
	nv_sms_cb_type 	sms_cb; // whitecrow 2002.07.16 Add
	
	byte                    gps_dopp_sdev;		// [Added] for tm540c by kok 02.08.14
	nv_sound_ringers_type	sound_ringers;		// [Added] for tm540c by kok 02.07.23
	byte					silence_all_type;	// [Added] for tm540c by kok 02.07.23
	nv_sound_alerts_type	sound_alerts_type;	// [Added] for tm540c by kok 02.07.23
	byte					key_light_type;		// [Added] for tm540c by kok 02.07.23
	nv_edit_font_type		edit_font_type;		// [Added] for tm540c by kok 02.07.23
	nv_display_set_type		display_set_type;	// [Added] for tm540c by kok 02.07.23
	nv_display_screen_type	display_screen_type;// [Added] for tm540c by kok 02.07.23
	nv_contrast_lvl_type	contrast_lvl_type;	// [Added] for tm540c by kok 02.07.23
	byte					call_guard_type;	// [Added] for tm540c by kok 02.07.23
	byte					location_set_type;	// [Added] for tm540c by kok 02.07.23
	nv_messaging_set_type	messaging_set_type; // [Added] for tm540c by kok 02.07.23
	nv_phone_setup_type		phone_setup_type;   // [Added] for tm540c by kok 02.07.23
	nv_wclock_choice_type	wclock_choice_type;	// [Added] for tm540c by kok 02.07.23
	nv_sound_etc_type		sound_etc_type;		// [Added] for tm540c by kok 02.07.23
	nv_web_set_type			web_set_type;		// [Added] for tm540c by kok 02.07.23
	byte					main_brightness;	// [Added] for tm540c by kok 02.07.23
	nv_sub_color_type		sub_color_type;		// [Added] for tm540c by kok 02.07.23
	byte					keylight;			// [Added] for tm540c by kok 02.07.23
	byte					logo_lvl_type;		// [Added] for tm540c by kok 02.07.23
	nv_sms_sound_type		sms_sound_type;		// [Added] for tm540c by kok 02.07.23

	boolean					manner_mode_type;	// [Added] for tm540c by kok 02.08.18 
	nv_edit_font_type		number_size_type;	// [Added] for tm540c by kok 02.08.18

	nv_emergency_num_type	emergency_num1_type; /* NV_EMERGENCY_NUM1_I */
	nv_emergency_num_type	emergency_num2_type; /* NV_EMERGENCY_NUM2_I */
	nv_emergency_num_type	emergency_num3_type; /* NV_EMERGENCY_NUM3_I */

	boolean					back_top_beep_type;	// [Added] for tm540c by kok 02.08.18 

 // [Added] for tm540c by kok 02.11.04
   dword			sms_ems_seg_waiting;    /* Type for NV_SMS_EMS_SEG_WAITING_I item. */
   dword			sms_ems_seg_num;   /* Type for NV_SMS_EMS_SEG_NUM_I item. */
   boolean 			sms_ems_obj_enable;  /* Type for NV_SMS_EMS_OBJ_ENABLE_I item. */
   boolean			sms_ems_enable;   /* Type for NV_SMS_EMS_ENABLE_I item. */

	boolean					sms_cbs_enable;		// NV_SMS_CBS_ENABLE_I [Added] for tm540c by kok 02.08.26 

	boolean                 sms_settings_read_ack;				// 02.09.18 by kok
	byte                    sms_settings_voicemail_alert;		// 02.09.18 by kok
	byte                    sms_settings_textmsg_alert;			// 02.09.18 by kok
	byte                    sms_settings_email_alert;			// 02.09.18 by kok
	byte                    sms_settings_page_alert;			// 02.09.18 by kok
	byte                    sms_settings_info_alert;			// 02.09.18 by kok
	boolean                 sms_settings_auto_play;				// 02.09.18 by kok

	boolean					smsUrgentVoiceRecord;		//02.10.17 by kok 

	nv_default_contrast_adjust_type		default_contrast_adjust_type;  //by kok 03.04.14
 
	byte nam;

    qword            meid;

	uint8           wcdma_rx_diversity_ctrl;
	uint8			production_test_mode;
	nv_log_item_config_type internal_logging_config;

	nv_log_item_list_type		log_item_list; 
	nv_msg_item_list_type		msg_item_list;
	nv_event_item_list_type		event_item_list;
	byte		nck_buf[16];

} nv_item_type;	

#endif /* NV_H */



