#ifndef TYPEDEFS_H
#define TYPEDEFS_H

#include <QObject>
#include <QHash>

namespace FTTypes
{
Q_NAMESPACE

enum Dash_Components
{
    Dash_None,
    Dash_Digital,
    Dash_HorizontalDigital,
    Dash_DigitalShift,
    Dash_Circular,
    Dash_CircularRPM,
    Dash_Circular2,
    //        Dash_Circular3,
    //        Dash_Circular4,
    //        Dash_Circular5,
    //        Dash_Circular6,
    //        Dash_Circular7,
    //        Dash_Circular8,
    Dash_VerticalBar,
    Dash_HorizontalBar,
    Dash_HorizontalBarRPM,
    Dash_Button,
    Dash_Camera,
    Dash_LedBar,
    Dash_Level,
    //        Dash_RPMBar,
    Dash_IdealRange,
    Dash_CircularIdealRange,
    Dash_GForce,
    Dash_Log,
    Dash_Tachometer,
    Dash_Speedometer,
    Dash_Electric,
    Dash_OilPressIndicator,
    Dash_EngineTempIndicator,
    Dash_FuelIndicator,
    Dash_Economy,
    Dash_Odometer,
    Dash_Led,
    Dash_Clock,
    Dash_Clock2,
    Dash_LeftTurnSignal,
    Dash_RightTurnSignal,
    Dash_Components_End
};
Q_ENUM_NS(Dash_Components)

enum GlobalInfo_Datas
{
    GlobalInfo_None,
    GlobalInfo_RPM,
    GlobalInfo_MAP,
    GlobalInfo_PedalPos,
    GlobalInfo_TPS,
    GlobalInfo_Battery_Voltage,
    GlobalInfo_Injection_Time_A,
    GlobalInfo_Injection_Duty_A,
    GlobalInfo_Injection_Time_B,
    GlobalInfo_Injection_Duty_B,
    GlobalInfo_Injection_Time_C,
    GlobalInfo_Injection_Duty_C,
    GlobalInfo_Injection_Phase,
    GlobalInfo_Ignition_Timing,
    GlobalInfo_Air_Temperature,
    GlobalInfo_Engine_Temperature,
    GlobalInfo_O2,
    GlobalInfo_Burnout_Signal,
    GlobalInfo_Speed,
    GlobalInfo_Ignition_Dwell,
    GlobalInfo_BoostRPM_1,
    GlobalInfo_BoostRPM_2,
    GlobalInfo_EGate_MAP_Target,
    GlobalInfo_InjO2CL_Target,
    GlobalInfo_InjO2CL_Value,
    GlobalInfo_InjO2CL_Correction,
    GlobalInfo_SyncSensor_RPM,
    GlobalInfo_Gearbox_RPM,
    GlobalInfo_Clutch_Slip,
    GlobalInfo_2Step_Signal,
    GlobalInfo_3Step_Signal,
    GlobalInfo_EGT_Avr,
    GlobalInfo_EGT_Cil01,
    GlobalInfo_EGT_Cil02,
    GlobalInfo_EGT_Cil03,
    GlobalInfo_EGT_Cil04,
    GlobalInfo_EGT_Cil05,
    GlobalInfo_EGT_Cil06,
    GlobalInfo_EGT_Cil07,
    GlobalInfo_EGT_Cil08,
    GlobalInfo_FlexFuel_Ign_Comp,
    GlobalInfo_FlexFuel_O2CL_Comp,
    GlobalInfo_FlexFuel_Inj_Comp,
    GlobalInfo_FlexFuel_Ethanol,
    GlobalInfo_Fuel_Temperature,
    GlobalInfo_Fuel_Pressure,
    GlobalInfo_Fuel_DiffPRessure,
    GlobalInfo_Flow_BankA,
    GlobalInfo_Oil_Pressure,
    GlobalInfo_Idle_Position,
    GlobalInfo_Idle_Valve_PWM,
    GlobalInfo_AC_Inj_Comp,
    GlobalInfo_Fan1_Inj_Comp,
    GlobalInfo_ALS_Ign_Comp,
    GlobalInfo_ALS_Inj_Comp,
    GlobalInfo_Lauch_Ok,
    GlobalInfo_Gear_Actual,
    GlobalInfo_HardCut_CutLevel,
    GlobalInfo_Engine_Sync_Ok,
    GlobalInfo_Engine_SyncSensor_Ok,
    GlobalInfo_CutOff_CutLevel,
    GlobalInfo_Boost1_BoostP_Btn,
    GlobalInfo_Engine_Crank,
    GlobalInfo_Idle_Signal,
    GlobalInfo_Inj_FirstPulse,
    GlobalInfo_ALS_CutLevel,
    GlobalInfo_Backpressure_1,
    GlobalInfo_Backpressure_2,
    GlobalInfo_Inj_FastDecay,
    GlobalInfo_HiResPwrRed_Level,
    GlobalInfo_Ignition_Cil1,
    GlobalInfo_Ignition_Cil2,
    GlobalInfo_Ignition_Cil3,
    GlobalInfo_Ignition_Cil4,
    GlobalInfo_ActiveMapIdx,
    GlobalInfo_EGate_Pos1,
    GlobalInfo_EGate_Pos2,
    GlobalInfo_EGate_Temp1,
    GlobalInfo_EGate_Temp2,
    GlobalInfo_HBridge_Current_12,
    GlobalInfo_HBridge_Current_34,
    GlobalInfo_HBridge_Current_56,
    GlobalInfo_HBridge_Current_78,
    GlobalInfo_PowerGND,
    GlobalInfo_Fan1_Signal,
    GlobalInfo_FuelPump_Signal,
    GlobalInfo_AC_Button,
    GlobalInfo_Speed_Traction,
    GlobalInfo_Speed_Drag,
    GlobalInfo_Speed_FL,
    GlobalInfo_Speed_FR,
    GlobalInfo_Speed_RL,
    GlobalInfo_Speed_RR,
    GlobalInfo_Acc_Speed,
    GlobalInfo_ATC_Slip,
    GlobalInfo_ATC_SlipRate,
    GlobalInfo_ATC_SpeedDiff,
    GlobalInfo_SyncSensor_Pos,
    GlobalInfo_TPS_Delta,
    GlobalInfo_Acc_Front,
    GlobalInfo_Acc_Lateral,
    GlobalInfo_Pitch_Frontal,
    GlobalInfo_PitchRate_Frontal,
    GlobalInfo_Heading,
    GlobalInfo_Pitch_Lateral,
    GlobalInfo_Acc_Distance,
    GlobalInfo_PitchRate_Lateral,
    GlobalInfo_Acc_Front_RAW,
    GlobalInfo_Acc_Lateral_RAW,
    GlobalInfo_PCB_Temp1,
    GlobalInfo_PCB_Temp2,
    GlobalInfo_Sensor_5V,
    GlobalInfo_WheelSensor_Tooths,
    GlobalInfo_InjDriver_Peak_1A,
    GlobalInfo_InjDriver_Peak_2A,
    GlobalInfo_InjDriver_Peak_3A,
    GlobalInfo_InjDriver_Peak_4A,
    GlobalInfo_InjDriver_Peak_5A,
    GlobalInfo_InjDriver_Peak_6A,
    GlobalInfo_InjDriver_Peak_7A,
    GlobalInfo_InjDriver_Peak_8A,
    GlobalInfo_InjDriver_VBat,
    GlobalInfo_InjDriver_Status_1A,
    GlobalInfo_InjDriver_Status_2A,
    GlobalInfo_InjDriver_Status_3A,
    GlobalInfo_InjDriver_Status_4A,
    GlobalInfo_InjDriver_Status_5A,
    GlobalInfo_InjDriver_Status_6A,
    GlobalInfo_InjDriver_Status_7A,
    GlobalInfo_InjDriver_Status_8A,
    GlobalInfo_InjDriver_Temp1,
    GlobalInfo_InjDriver_Temp2,
    GlobalInfo_Inj_Fast,
    GlobalInfo_Inj_Decay,
    GlobalInfo_Inj_CutOff,
    GlobalInfo_Idle,
    GlobalInfo_PostStart,
    GlobalInfo_WheelSensor_Noise_Err,
    GlobalInfo_WheelSensor_Edge_Err,
    GlobalInfo_WheelSensor_Timeout_Err,
    GlobalInfo_SyncSensor_Timeout_Err,
    GlobalInfo_WheelSensor_ToothTmr_Err,
    GlobalInfo_Boost2_BoostP_Btn,
    GlobalInfo_ALS_Running,
    GlobalInfo_ALS_Button,
    GlobalInfo_Start_Button,
    GlobalInfo_EGate_P,
    GlobalInfo_EGate_I,
    GlobalInfo_EGate_D,
    GlobalInfo_EGate_PosTarget_1,
    GlobalInfo_EGate_PosTarget_2,
    GlobalInfo_GPS_Latitude,
    GlobalInfo_GPS_Longitude,
    GlobalInfo_Flow_Total,
    GlobalInfo_Datalogger_Btn,
    GlobalInfo_ProgNitro1_Btn,
    GlobalInfo_ProgNitro2_Btn,
    GlobalInfo_AuxOutPwm_Btn,
    GlobalInfo_Shifter5VSensor,
    GlobalInfo_PitLimit_Btn,
    GlobalInfo_ActiveTraction_Btn,
    GlobalInfo_GenOut_1_Btn,
    GlobalInfo_GenOut_2_Btn,
    GlobalInfo_GenOut_3_Btn,
    GlobalInfo_GenOut_4_Btn,
    GlobalInfo_GenOut_5_Btn,
    GlobalInfo_GenOut_6_Btn,
    GlobalInfo_GenOut_7_Btn,
    GlobalInfo_GenOut_8_Btn,
    GlobalInfo_Blip_Btn,
    GlobalInfo_ProNitro_Btn,

    GlobalInfo_Clutch_Btn,
    GlobalInfo_2Step_Btn,
    GlobalInfo_3Step_Btn,

    GlobalInfo_Vehicle_State,
    GlobalInfo_EV_Vehicle_State,
    GlobalInfo_EV_TorqueRegen,
    GlobalInfo_EV_Batery_Charge,
    GlobalInfo_EV_Batery_Autonomy,
    GlobalInfo_EV_Batery_TimeToCharge,

    GlobalInfo_VE,
    GlobalInfo_VE_AFR,

    GlobalInfo_FuelEconomy,
    GlobalInfo_FuelLevel,
    GlobalInfo_Odometer,
    GlobalInfo_AC_SetPoint,

	GlobalInfo_DriveShaft_RPM,

    GlobalInfo_StatusEvents,

    GlobalInfo_Datas_End
};
Q_ENUM_NS(GlobalInfo_Datas)

enum StatusEvent_Datas
{
    StatusEvent_None,                   // 0x0000
    StatusEvent_GapSyncError,           // 0x0001
    StatusEvent_WheelToothNoise,        // 0x0002
    StatusEvent_MissTooth,              // 0x0003
    StatusEvent_WheelToothFastNoise,    // 0x0004
    StatusEvent_CamSyncNoise,           // 0x0005
    StatusEvent_CylInjFault,            // 0x0006
    StatusEvent_CylIgnFault,            // 0x0007
    StatusEvent_CamSignalNotFound,      // 0x0008

    StatusEvent_Datas_End
};
Q_ENUM_NS(StatusEvent_Datas)

enum Output_Functions_Enum
{
    OutEnum_Nenhum,
    OutEnum_Inj_A_Cil_1,
    OutEnum_Inj_A_Cil_2,
    OutEnum_Inj_A_Cil_3,
    OutEnum_Inj_A_Cil_4,
    OutEnum_Inj_A_Cil_5,
    OutEnum_Inj_A_Cil_6,
    OutEnum_Inj_A_Cil_7,
    OutEnum_Inj_A_Cil_8,
    OutEnum_Inj_A_Cil_9,
    OutEnum_Inj_A_Cil_10,
    OutEnum_Inj_A_Cil_11,
    OutEnum_Inj_A_Cil_12,

    OutEnum_Inj_B_Cil_1,
    OutEnum_Inj_B_Cil_2,
    OutEnum_Inj_B_Cil_3,
    OutEnum_Inj_B_Cil_4,
    OutEnum_Inj_B_Cil_5,
    OutEnum_Inj_B_Cil_6,
    OutEnum_Inj_B_Cil_7,
    OutEnum_Inj_B_Cil_8,
    OutEnum_Inj_B_Cil_9,
    OutEnum_Inj_B_Cil_10,
    OutEnum_Inj_B_Cil_11,
    OutEnum_Inj_B_Cil_12,

    OutEnum_Ign_Cil_1,
    OutEnum_Ign_Cil_2,
    OutEnum_Ign_Cil_3,
    OutEnum_Ign_Cil_4,
    OutEnum_Ign_Cil_5,
    OutEnum_Ign_Cil_6,
    OutEnum_Ign_Cil_7,
    OutEnum_Ign_Cil_8,
    OutEnum_Ign_Cil_9,
    OutEnum_Ign_Cil_10,
    OutEnum_Ign_Cil_11,
    OutEnum_Ign_Cil_12,

    OutEnum_ETPS1_MA,
    OutEnum_ETPS1_MB,
    OutEnum_ETPS2_MA,
    OutEnum_ETPS2_MB,
    OutEnum_MPasso_1,
    OutEnum_MPasso_2,
    OutEnum_MPasso_3,
    OutEnum_MPasso_4,
    OutEnum_Lenta_PWM,

    OutEnum_TACO,
    OutEnum_Bomba,
    OutEnum_Com_Var,
    OutEnum_Eletro_1,
    OutEnum_Eletro_2,
    OutEnum_Prog_Nitro_1,
    OutEnum_Prog_Nitro_2,
    OutEnum_Wastegate_Boost_Increase,
    OutEnum_Wastegate_Boost_Decrease,
    OutEnum_Wastegate_Boost_3Way,
    OutEnum_TransbreakPulse,
    OutEnum_DiffCtrl_Eng_1,
    OutEnum_DiffCtrl_Eng_2,
    OutEnum_GenOut_1,
    OutEnum_GenOut_2,
    OutEnum_GenOut_3,
    OutEnum_GenOut_4,
    OutEnum_GenOut_5,
    OutEnum_GenOut_6,
    OutEnum_GenOut_7,
    OutEnum_GenOut_8,
    OutEnum_TransbreakPulse_Sec,
    OutEnum_VVTI_Intake_1,
    OutEnum_VVTI_Exaust_1,
    OutEnum_VVTI_Intake_2,
    OutEnum_VVTI_Exaust_2,
    OutEnum_AuxOutPwm,

    OutEnum_AUTOGBOX_SOLEN_1,
    OutEnum_AUTOGBOX_SOLEN_2,
    OutEnum_AUTOGBOX_SOLEN_3,
    OutEnum_AUTOGBOX_SOLEN_4,
    OutEnum_AUTOGBOX_SOLEN_5,
    OutEnum_AUTOGBOX_SOLEN_6,
    OutEnum_AUTOGBOX_SOLEN_7,
    OutEnum_AUTOGBOX_SOLEN_8,
    OutEnum_AUTOGBOX_PRESSURE,
    OutEnum_AUTOGBOX_ACCUMULATOR,
    OutEnum_LOCKUP,
    OutEnum_BOOST2_CONTROL_INCREASE,
    OutEnum_BOOST2_CONTROL_DECREASE,
    OutEnum_BOOST2_CONTROL_3WAY,
    OutEnum_EGATE1_MA,
    OutEnum_EGATE1_MB,
    OutEnum_EGATE2_MA,
    OutEnum_EGATE2_MB,

    OutEnum_AC_out,
    OutEnum_Shift,
    OutEnum_Saida_MAP,
    OutEnum_Sol_Lenta,
    OutEnum_Part_Frio,
    OutEnum_GearChange,
    OutEnum_ProNitro_1,
    OutEnum_ProNitro_2,
    OutEnum_ProNitro_3,
    OutEnum_ProNitro_4,
    OutEnum_ProNitro_5,
    OutEnum_ProNitro_6,
    OutEnum_TimeBased_Out,
    OutEnum_WheelieStg_1,
    OutEnum_WheelieStg_2,
    OutEnum_GEARCHANGE_RESET,
    OutEnum_GEARCHANGE_2,
    OutEnum_GEARCHANGE_3,
    OutEnum_GEARCHANGE_4,
    OutEnum_GEARCHANGE_5,
    OutEnum_GEARCHANGE_6,
    OutEnum_LINELOCK,
    OutEnum_BURNOUT,
    OutEnum_STARTER,
    OutEnum_AUXPUMP,
    OutEnum_RPMOUT,
    OutEnum_TracCtrl_Out,
    OutEnum_MECHFUEL_1,
    OutEnum_MECHFUEL_2,
    OutEnum_MECHFUEL_3,
    OutEnum_MECHFUEL_4,
    OutEnum_MECHFUEL_5,
    OutEnum_MECHFUEL_6,
    OutEnum_MECHFUEL_7,
    OutEnum_MECHFUEL_8,
    OutEnum_GEARCHANGE_1,
    OutEnum_GEARCHANGE_R,
    OutEnum_GEARCHANGE_7,
    OutEnum_GEARCHANGE_8,
    OutEnum_GEARCHANGE_9,
    OutEnum_GEARCHANGE_10,
    OutEnum_Saida_MAP_2,
    OutEnum_BRACKET,
    OutEnum_ALS_OUT,
    OutEnum_GEARCHGMNGR_UP,
    OutEnum_GEARCHGMNGR_DN,
    OutEnum_AIR_COMPRESSOR,

    OutEnum_Ign_Leading_1,
    OutEnum_Ign_Trailing_1,
    OutEnum_Ign_Leading_2,
    OutEnum_Ign_Trailing_2,
    OutEnum_Ign_Leading_3,
    OutEnum_Ign_Trailing_3,
    OutEnum_Ign_Leading_4,
    OutEnum_Ign_Trailing_4,

    OutEnum_Inj_A_Cil_1_Aux,
    OutEnum_Inj_A_Cil_2_Aux,
    OutEnum_Inj_A_Cil_3_Aux,
    OutEnum_Inj_A_Cil_4_Aux,
    OutEnum_Inj_A_Cil_5_Aux,
    OutEnum_Inj_A_Cil_6_Aux,
    OutEnum_Inj_A_Cil_7_Aux,
    OutEnum_Inj_A_Cil_8_Aux,
    OutEnum_Inj_A_Cil_9_Aux,
    OutEnum_Inj_A_Cil_10_Aux,
    OutEnum_Inj_A_Cil_11_Aux,
    OutEnum_Inj_A_Cil_12_Aux,

    OutEnum_Inj_B_Cil_1_Aux,
    OutEnum_Inj_B_Cil_2_Aux,
    OutEnum_Inj_B_Cil_3_Aux,
    OutEnum_Inj_B_Cil_4_Aux,
    OutEnum_Inj_B_Cil_5_Aux,
    OutEnum_Inj_B_Cil_6_Aux,
    OutEnum_Inj_B_Cil_7_Aux,
    OutEnum_Inj_B_Cil_8_Aux,
    OutEnum_Inj_B_Cil_9_Aux,
    OutEnum_Inj_B_Cil_10_Aux,
    OutEnum_Inj_B_Cil_11_Aux,
    OutEnum_Inj_B_Cil_12_Aux,
};
Q_ENUM_NS(Output_Functions_Enum)

enum Sensor_Type_Enum
{
    SensorEnum_None,
    SensorEnum_Custom,
    SensorEnum_P_PS10A,
    SensorEnum_P_PS10B,
    SensorEnum_P_VDO,
    SensorEnum_T_FIAT,
    SensorEnum_T_GM,
    SensorEnum_L_Narrow,
    SensorEnum_L_Wide_059_110,
    SensorEnum_L_Wide_065_130,
    SensorEnum_L_Wide_065_400,
    SensorEnum_L_Wide_065_999,
    SensorEnum_Button_ActiveLo,
    SensorEnum_Button_ActiveHi,
    SensorEnum_Button_ActiveLo_PU,
    SensorEnum_Button_ActiveHi_PU,
    SensorEnum_MapOut,
    SensorEnum_P_PS20,
    SensorEnum_P_PS100,
    SensorEnum_FrequencyRisingEdge,
    SensorEnum_FrequencyFallingEdge,
    SensorEnum_FrequencyRisingEdgePU,
    SensorEnum_FrequencyFallingEdgePU,
    SensorEnum_MSDCutOut,
    SensorEnum_GearSensor,
    SensorEnum_L_AlcoholO2,
    SensorEnum_PSI_1450,
    SensorEnum_PSI_1500,
    SensorEnum_YawRate100,
    SensorEnum_RideHeight,
    SensorEnum_PWM_ActiveHi,
    SensorEnum_PWM_ActiveLo,
    SensorEnum_PWM_ActiveHiPU,
    SensorEnum_PWM_ActiveLoPU,
    SensorEnum_P_PS150PSI,
    SensorEnum_P_PS300PSI,
    SensorEnum_T_ETM1,
    SensorEnum_L_Wide_035_120,
    SensorEnum_P_MAPBoost,
    SensorEnum_L_AlcoholO2_Bosch,
    SensorEnum_Shifter_5Vdc,
    SensorEnum_StrainGage,
    SensorEnum_ShockSensor_4pol,
    SensorEnum_ShockSensor_6pol,
    SensorEnum_ShockSensor_8pol,
    SensorEnum_PanVacuumSensor,
    SensorEnum_FlexFuel,
    SensorEnum_TractionCtrl_AnalogSw,
    SensorEnum_P_GM1bar,
    SensorEnum_P_GM1b05,
    SensorEnum_P_GM2bar,
    SensorEnum_P_GM3bar,
    SensorEnum_P_GM3b05,
    SensorEnum_P_PS500,
    SensorEnum_PSI_3000,
    SensorEnum_T_SS300,
    SensorEnum_CamPos_ActiveHi,
    SensorEnum_CamPos_ActiveLo,
    SensorEnum_CamPos_MultiHi,
    SensorEnum_CamPos_MultiLo,
    SensorEnum_ShifterAnlSensor,
    SensorEnum_P_FT10bar,
    SensorEnum_P_eGateTurbosmart,
    SensorEnum_T_eGateTurbosmart,
    SensorEnum_ExtIgn_Hi,
    SensorEnum_ExtIgn_Lo,
    SensorEnum_GM_SENT_ETC,
};
Q_ENUM_NS(Sensor_Type_Enum)

enum ValuesTypes
{
    ValuesType_Table_AutoGearbox_Solenoid,
    ValuesType_Table_AutoGearbox_Transbrake,
    ValuesType_Table_Custom_Wheel,
    ValuesType_Table_IgnComp_by_Cylinder_RPM,
    ValuesType_Table_IgnComp_by_GearChange_Time,
    ValuesType_Table_Ignition_by_Gear_RPM,
    ValuesType_Table_IgnComp_by_NONE_Temp,
    ValuesType_Table_Ignition_by_NONE_Temp,
    ValuesType_Table_Ignition_by_NONE_Time,
    ValuesType_Table_Ignition_by_RPM_MAP,
    ValuesType_Table_Ignition_by_RPM_TPS,
    ValuesType_Table_InjComp_by_NONE_Temp,
    ValuesType_Table_InjComp_by_NONE_Voltage,
    ValuesType_Table_Injection_by_RPM_MAP,
    ValuesType_Table_Injection_by_RPM_TPS,
    ValuesType_Table_O2_by_NONE_RPM,
    ValuesType_Table_O2_by_NONE_Time,
    ValuesType_Table_O2_by_RPM_MAP,
    ValuesType_Table_Percent_by_Gear_TPS,
    ValuesType_Table_Percent_by_NONE_MAP,
    ValuesType_Table_Percent_by_NONE_Temp,
    ValuesType_Table_Percent_by_NONE_Time,
    ValuesType_Table_Pressure_by_NONE_Percent,
    ValuesType_Table_Pressure_by_NONE_RPM,
    ValuesType_Table_Shifter_Digital,
    ValuesType_Table_Speed_by_Gear_TPS,
    ValuesType_Value_Alert_Mode,
    ValuesType_Value_Analog,
    ValuesType_Value_Base,
    ValuesType_Value_Cylinders,
    ValuesType_Value_Flag,
    ValuesType_Value_Frequency,
    ValuesType_Value_Gears,
    ValuesType_Value_Generic,
    ValuesType_Value_Ignition_Comp,
    ValuesType_Value_Ignition_Timming,
    ValuesType_Value_Injection_Comp,
    ValuesType_Value_Injection_Time,
    ValuesType_Value_Integer,
    ValuesType_Value_MAP,
    ValuesType_Value_MultipleChoice,
    ValuesType_Value_Multiplier,
    ValuesType_Value_Name,
    ValuesType_Value_NOC,
    ValuesType_Value_O2,
    ValuesType_Value_Percent,
    ValuesType_Value_Pressure,
    ValuesType_Value_Pressure_Rate,
    ValuesType_Value_PWM,
    ValuesType_Value_RPM,
    ValuesType_Value_Speed,
    ValuesType_Value_Temperature,
    ValuesType_Value_Temperature_Rate,
    ValuesType_Value_Time,
    ValuesType_Value_TPS,
    ValuesType_Value_Voltage,
    ValuesType_Value_WheelAngle,
    ValuesType_Value_Flow,
    ValuesType_Value_Current,
    ValuesType_Vector_Analog,
    ValuesType_Vector_Bool,
    ValuesType_Vector_DashItem,
    ValuesType_Vector_Frequency,
    ValuesType_Vector_Ignition_Order,
    ValuesType_Vector_LogItem,
    ValuesType_Vector_PWM,
    ValuesType_Vector_RPM,
    ValuesType_Vector_Speed,
    ValuesType_Vector_Time,
    ValuesType_Value_Distance,
    ValuesType_Value_FuelEconomy,
    ValuesType_Value_Odometer,

    ValuesTypes_End
};
Q_ENUM_NS(ValuesTypes)

enum Dash_AlertModes
{
    AlertMode_None,
    AlertMode_Intra,
    AlertMode_Extra,
    AlertMode_Above,
    AlertMode_Below,
    Dash_AlertModes_End
};
Q_ENUM_NS(Dash_AlertModes)

enum Devices
{
    Device_None,
    Device_FT700,
    Device_Mobile_App,
    Device_Desktop_App,
    Devices_End
};

enum Protocols
{
    Protocol_None,
    Protocol_FT1,
    Protocol_End
};

enum Network_ConectionTypes
{
    Connect_None,
    Connect_TCP,
    Connect_SSL,
};

enum Network_DeviceRole
{
    NetworkRole_None,
    NetworkRole_Client,
    NetworkRole_Server,
};

enum Data_Source
{
    DataSource_Interface,
    DataSource_Network,
};

enum AdjustType
{
    Adjust_LocalFile,
    Adjust_NetworkFile,
    AdjustType_End
};
Q_ENUM_NS(AdjustType)

//    enum Dash_Components_Types
//    {
//        DashCompType_Value      = 0x01,
//        DashCompType_Button     = 0x02,
//        DashCompType_Selector   = 0x04,
//        DashCompType_Leds       = 0x08,
//        DashCompType_LedSingle  = 0x10,
//        DashCompType_End
//    };
//    Q_ENUM_NS(Dash_Components_Types)

enum Dash_Components_Styles
{
    DashCompStyle_Default,
    DashCompStyle_Custom,
    DashCompStyle_Futuristic,
    DashCompStyle_Classic,
    DashCompStyle_Modern,
    DashCompStyle_Bling,
    DashCompStyle_Mercedes_190EEVO2,
    DashCompStyle_Cyberpunk,
    DashCompStyle_End
};
Q_ENUM_NS(Dash_Components_Styles)

enum Units_Enum
{
    Units_Enum_None,

    // temperatura
    Units_Enum_Celsius,
    Units_Enum_Fahrenheit,

    // velocidade
    Units_Enum_Kmh,
    Units_Enum_Mph,

    // Distance
    Units_Enum_Milimetros,
    Units_Enum_Centimetros,
    Units_Enum_Metros,
    Units_Enum_Kilometros,

    // pressao
    Units_Enum_Bar,
    Units_Enum_Psi,

    // lambda
    Units_Enum_Lambda,
    Units_Enum_AFR,

    // wheel
    Units_Enum_Wheel_Pol,

    Units_Enum_End
};
Q_ENUM_NS(Units_Enum)

enum Languages_Enum
{
    Portuguese,
    English,
    Spanish,
    Unknown,
    Languages_Enum_End
};
Q_ENUM_NS(Languages_Enum)

enum ColorThemes_Enum
{
    Dark_Theme,
    Light_Theme_1,
    Light_Theme_2,
    Custom_Theme,
    ColorThemes_Enum_End
};
Q_ENUM_NS(ColorThemes_Enum)

}

#endif // TYPEDEFS_H
