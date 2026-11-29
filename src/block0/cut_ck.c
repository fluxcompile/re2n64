#include "common/common.h"

typedef struct {
  short X;
  short Z;
  ushort W;
  ushort D;
} BOX;

typedef struct {
  long n;
  short pt[1][2];
} F83_OUTLINE;

void Snd_listener_set(long *pVp, long *pVr);

long Cut_view_level(void);

void Cut_sprite_set(long a);

extern ushort Room_bg_100[];
extern ushort Room_bg_101[];
extern ushort Room_bg_102[];
extern ushort Room_bg_103[];
extern ushort Room_bg_104[];
extern ushort Room_bg_105[];
extern ushort Room_bg_106[];
extern ushort Room_bg_107[];
extern ushort Room_bg_108[];
extern ushort Room_bg_109[];
extern ushort Room_bg_10A[];
extern ushort Room_bg_10B[];
extern ushort Room_bg_10C[];
extern ushort Room_bg_10D[];
extern ushort Room_bg_10E[];
extern ushort Room_bg_10F[];
extern ushort Room_bg_110[];
extern ushort Room_bg_111[];
extern ushort Room_bg_112[];
extern ushort Room_bg_113[];
extern ushort Room_bg_114[];
extern ushort Room_bg_115[];
extern ushort Room_bg_116[];
extern ushort Room_bg_117[];
extern ushort Room_bg_118[];
extern ushort Room_bg_119[];
extern ushort Room_bg_11A[];
extern ushort Room_bg_11B[];
extern ushort Room_bg_11C[];
extern ushort Room_bg_11D[];
extern ushort Room_bg_200[];
extern ushort Room_bg_201[];
extern ushort Room_bg_202[];
extern ushort Room_bg_203[];
extern ushort Room_bg_204[];
extern ushort Room_bg_205[];
extern ushort Room_bg_206[];
extern ushort Room_bg_207[];
extern ushort Room_bg_208[];
extern ushort Room_bg_209[];
extern ushort Room_bg_20A[];
extern ushort Room_bg_20B[];
extern ushort Room_bg_20C[];
extern ushort Room_bg_20D[];
extern ushort Room_bg_20E[];
extern ushort Room_bg_20F[];
extern ushort Room_bg_210[];
extern ushort Room_bg_211[];
extern ushort Room_bg_212[];
extern ushort Room_bg_213[];
extern ushort Room_bg_214[];
extern ushort Room_bg_215[];
extern ushort Room_bg_216[];
extern ushort Room_bg_219[];
extern ushort Room_bg_21A[];
extern ushort Room_bg_21B[];
extern ushort Room_bg_300[];
extern ushort Room_bg_301[];
extern ushort Room_bg_302[];
extern ushort Room_bg_303[];
extern ushort Room_bg_304[];
extern ushort Room_bg_305[];
extern ushort Room_bg_306[];
extern ushort Room_bg_307[];
extern ushort Room_bg_308[];
extern ushort Room_bg_309[];
extern ushort Room_bg_30A[];
extern ushort Room_bg_30B[];
extern ushort Room_bg_30C[];
extern ushort Room_bg_30D[];
extern ushort Room_bg_400[];
extern ushort Room_bg_401[];
extern ushort Room_bg_402[];
extern ushort Room_bg_403[];
extern ushort Room_bg_404[];
extern ushort Room_bg_405[];
extern ushort Room_bg_407[];
extern ushort Room_bg_408[];
extern ushort Room_bg_409[];
extern ushort Room_bg_40A[];
extern ushort Room_bg_40B[];
extern ushort Room_bg_40C[];
extern ushort Room_bg_40D[];
extern ushort Room_bg_40E[];
extern ushort Room_bg_40F[];
extern ushort Room_bg_410[];
extern ushort Room_bg_500[];
extern ushort Room_bg_501[];
extern ushort Room_bg_502[];
extern ushort Room_bg_503[];
extern ushort Room_bg_504[];
extern ushort Room_bg_505[];
extern ushort Room_bg_506[];
extern ushort Room_bg_507[];
extern ushort Room_bg_508[];
extern ushort Room_bg_509[];
extern ushort Room_bg_600[];
extern ushort Room_bg_601[];
extern ushort Room_bg_602[];
extern ushort Room_bg_603[];
extern ushort Room_bg_604[];
extern ushort Room_bg_605[];
extern ushort Room_bg_606[];
extern ushort Room_bg_607[];
extern ushort Room_bg_608[];
extern ushort Room_bg_609[];
extern ushort Room_bg_60A[];
extern ushort Room_bg_60B[];
extern ushort Room_bg_60C[];
extern ushort Room_bg_60D[];
extern ushort Room_bg_60E[];
extern ushort Room_bg_60F[];
extern ushort Room_bg_610[];
extern ushort Room_bg_611[];
extern ushort Room_bg_612[];
extern ushort Room_bg_613[];
extern ushort Room_bg_614[];
extern ushort Room_bg_615[];
extern ushort Room_bg_616[];
extern ushort Room_bg_617[];
extern ushort Room_bg_700[];
extern ushort Room_bg_701[];
extern ushort Room_bg_702[];
extern ushort Room_bg_703[];
extern ushort Room_bg_704[];
extern ushort *Room_bg_st1[];
extern ushort *Room_bg_st2[];
extern ushort *Room_bg_st3[];
extern ushort *Room_bg_st4[];
extern ushort *Room_bg_st5[];
extern ushort *Room_bg_st6[];
extern ushort *Room_bg_st7[];
extern char Room_view_cost_100[];
extern char Room_view_cost_111[];
extern char Room_view_cost_112[];
extern char Room_view_cost_115[];
extern char Room_view_cost_119[];
extern char Room_view_cost_11B[];
extern char Room_view_cost_202[];
extern char Room_view_cost_203[];
extern char Room_view_cost_20C[];
extern char Room_view_cost_20D[];
extern char Room_view_cost_407[];
extern char Room_view_cost_40A[];
extern char Room_view_cost_410[];
extern char Room_view_cost_500[];
extern char Room_view_cost_60D[];
extern char *Room_view_cost_st1[];
extern char *Room_view_cost_st2[];
extern char *Room_view_cost_st3[];
extern char *Room_view_cost_st4[];
extern char *Room_view_cost_st5[];
extern char *Room_view_cost_st6[];
extern char *Room_view_cost_st7[];
ushort Room_bg_100[9] = {
  0x0FDC, 0x0FDD, 0x0FDE, 0x0FDF, 0x0FE0, 0x0FE1, 0x0FE2, 0x0FE3, 0x0FE4
};
ushort Room_bg_101[13] = {
  0x0FE5, 0x0FE6, 0x0FE7, 0x0FE8, 0x0FE9, 0x0FEA, 0x0FEB, 0x0FEC, 0x0FED, 0x0FEE,
  0x0FEF, 0x0FF0, 0x0FF1
};
ushort Room_bg_102[8] = {
  0x0FF2, 0x0FF3, 0x0FF4, 0x0FF5, 0x0FF6, 0x0FF7, 0x0FF8, 0x0FF9
};
ushort Room_bg_103[16] = {
  0x0FFF, 0x1000, 0x1001, 0x1002, 0x1003, 0x1004, 0x1005, 0x1006, 0x1007, 0x1008,
  0x1009, 0x100A, 0x100B, 0x100C, 0x100D, 0x100E
};
ushort Room_bg_104[7] = {
  0x100F, 0x1010, 0x1011, 0x1012, 0x1013, 0x1014, 0x1015
};
ushort Room_bg_105[7] = {
  0x1016, 0x1017, 0x1018, 0x1019, 0x101A, 0x101B, 0x101C
};
ushort Room_bg_106[6] = {
  0x101D, 0x101E, 0x101F, 0x14A7, 0x1020, 0x14A8
};
ushort Room_bg_107[8] = {
  0x1021, 0x1022, 0x1023, 0x1024, 0x1025, 0x1026, 0x1027, 0x1028
};
ushort Room_bg_108[16] = {
  0x1029, 0x102A, 0x102B, 0x102C, 0x102D, 0x102E, 0x102F, 0x1030, 0x1031, 0x1032,
  0x1033, 0x1034, 0x1035, 0x1036, 0x1037, 0x1038
};
ushort Room_bg_109[16] = {
  0x1039, 0x103A, 0x103B, 0x103C, 0x103D, 0x103E, 0x103F, 0x1040, 0x1041, 0x1042,
  0x1043, 0x1044, 0x1045, 0x1046, 0x1047, 0x1048
};
ushort Room_bg_10A[16] = {
  0x1049, 0x104A, 0x104B, 0x104C, 0x104D, 0x104E, 0x104F, 0x1050, 0x1051, 0x1052,
  0x1053, 0x1054, 0x1055, 0x1056, 0x1057, 0x1058
};
ushort Room_bg_10B[16] = {
  0x1059, 0x105A, 0x105B, 0x105C, 0x105D, 0x105E, 0x105F, 0x1060, 0x1061, 0x1062,
  0x1063, 0x1064, 0x105B, 0x1065, 0x1066, 0x105E
};
ushort Room_bg_10C[10] = {
  0x1067, 0x1068, 0x1069, 0x106A, 0x0FD7, 0x106B, 0x106C, 0x106D, 0x106E, 0x106F
};
ushort Room_bg_10D[5] = {
  0x1070, 0x1071, 0x1072, 0x1073, 0x1074
};
ushort Room_bg_10E[14] = {
  0x1075, 0x1076, 0x1077, 0x1078, 0x1079, 0x107A, 0x107B, 0x107C, 0x107D, 0x107E,
  0x107F, 0x1080, 0x1081, 0x1082
};
ushort Room_bg_10F[4] = {
  0x1083, 0x1084, 0x1085, 0x1086
};
ushort Room_bg_110[15] = {
  0x1087, 0x1088, 0x1089, 0x108A, 0x108B, 0x108C, 0x108D, 0x108E, 0x108F, 0x1090,
  0x1091, 0x1092, 0x1093, 0x1094, 0x1095
};
ushort Room_bg_111[11] = {
  0x1096, 0x1097, 0x1098, 0x1099, 0x109A, 0x109B, 0x109C, 0x109D, 0x109E, 0x109F,
  0x10A0
};
ushort Room_bg_112[16] = {
  0x10A1, 0x10A2, 0x10A3, 0x10A4, 0x10A5, 0x10A6, 0x10A7, 0x10A8, 0x10A9, 0x10AA,
  0x10AB, 0x10AC, 0x10AD, 0x10AE, 0x10AF, 0x10B0
};
ushort Room_bg_113[8] = {
  0x10B1, 0x10B2, 0x10B3, 0x10B4, 0x10B5, 0x10B6, 0x10B7, 0x10B8
};
ushort Room_bg_114[7] = {
  0x10B9, 0x10BA, 0x10BB, 0x10BC, 0x10BD, 0x10BE, 0x10BF
};
ushort Room_bg_115[14] = {
  0x10C0, 0x10C1, 0x10C2, 0x10C3, 0x10C4, 0x10C5, 0x10C6, 0x10C7, 0x10C8, 0x10C9,
  0x10CA, 0x10CB, 0x10CC, 0x10CD
};
ushort Room_bg_116[3] = {
  0x10CE, 0x10CF, 0x10D0
};
ushort Room_bg_117[8] = {
  0x10D1, 0x10D2, 0x10D3, 0x10D4, 0x10D5, 0x10D6, 0x0FD7, 0x0FD7
};
ushort Room_bg_118[12] = {
  0x10D7, 0x10D8, 0x10D9, 0x10DA, 0x10DB, 0x10DC, 0x10DD, 0x10DE, 0x10DF, 0x10E0,
  0x10E1, 0x10E2
};
ushort Room_bg_119[6] = {
  0x10E3, 0x10E4, 0x10E5, 0x10E6, 0x10E7, 0x10E8
};
ushort Room_bg_11A[4] = {
  0x10E9, 0x10EA, 0x10EB, 0x10EC
};
ushort Room_bg_11B[5] = {
  0x10ED, 0x10EE, 0x10EF, 0x10F0, 0x10F1
};
ushort Room_bg_11C[13] = {
  0x10F8, 0x10F9, 0x10FA, 0x10FB, 0x10FC, 0x10FD, 0x10FE, 0x10FF, 0x1100, 0x1101,
  0x1102, 0x1103, 0x1104
};
ushort Room_bg_11D[11] = {
  0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7,
  0x0FD7
};
ushort Room_bg_200[16] = {
  0x1107, 0x1108, 0x1109, 0x110A, 0x110B, 0x110C, 0x110D, 0x110E, 0x110F, 0x1110,
  0x1111, 0x1112, 0x1114, 0x1115, 0x1116, 0x1117
};
ushort Room_bg_201[7] = {
  0x1118, 0x1119, 0x111A, 0x111B, 0x111C, 0x111D, 0x111E
};
ushort Room_bg_202[12] = {
  0x111F, 0x1120, 0x1121, 0x1122, 0x1123, 0x1124, 0x1125, 0x1126, 0x1127, 0x1128,
  0x1129, 0x112A
};
ushort Room_bg_203[5] = {
  0x112B, 0x112C, 0x112D, 0x112E, 0x112F
};
ushort Room_bg_204[10] = {
  0x1130, 0x1131, 0x1132, 0x1133, 0x1134, 0x1135, 0x1136, 0x1137, 0x1138, 0x1139
};
ushort Room_bg_205[11] = {
  0x113A, 0x113B, 0x113C, 0x113D, 0x113E, 0x113F, 0x1140, 0x1141, 0x1142, 0x1143,
  0x1144
};
ushort Room_bg_206[13] = {
  0x1145, 0x1146, 0x1147, 0x1148, 0x1149, 0x114A, 0x114B, 0x114C, 0x114D, 0x114E,
  0x114F, 0x1150, 0x1151
};
ushort Room_bg_207[6] = {
  0x1152, 0x1153, 0x1154, 0x1155, 0x1156, 0x0FD7
};
ushort Room_bg_208[11] = {
  0x1157, 0x1158, 0x1159, 0x115A, 0x115B, 0x115C, 0x115D, 0x115E, 0x115F, 0x1160,
  0x1161
};
ushort Room_bg_209[8] = {
  0x1162, 0x1163, 0x1164, 0x1165, 0x1166, 0x1167, 0x1168, 0x1169
};
ushort Room_bg_20A[7] = {
  0x116A, 0x116B, 0x116C, 0x116D, 0x116E, 0x116F, 0x1170
};
ushort Room_bg_20B[16] = {
  0x1171, 0x1172, 0x1173, 0x1174, 0x1175, 0x1176, 0x1177, 0x1178, 0x1179, 0x117A,
  0x117B, 0x117C, 0x117D, 0x117E, 0x117F, 0x0FD7
};
ushort Room_bg_20C[12] = {
  0x1180, 0x1181, 0x1182, 0x1183, 0x1184, 0x1185, 0x1186, 0x1187, 0x1188, 0x1189,
  0x118A, 0x118B
};
ushort Room_bg_20D[8] = {
  0x118C, 0x118D, 0x118E, 0x118F, 0x1190, 0x1191, 0x1192, 0x1193
};
ushort Room_bg_20E[7] = {
  0x1195, 0x1196, 0x1197, 0x1198, 0x1199, 0x119A, 0x119B
};
ushort Room_bg_20F[9] = {
  0x119C, 0x119D, 0x119E, 0x119F, 0x11A0, 0x11A1, 0x11A2, 0x11A3, 0x14A2
};
ushort Room_bg_210[5] = {
  0x11A4, 0x11A5, 0x11A6, 0x11A7, 0x0FD7
};
ushort Room_bg_211[13] = {
  0x11A8, 0x11A9, 0x11AA, 0x11AB, 0x11AC, 0x11AD, 0x11AE, 0x11AF, 0x11B0, 0x11B1,
  0x11B2, 0x11B3, 0x11B4
};
ushort Room_bg_212[5] = {
  0x11B5, 0x11B6, 0x11B7, 0x11B8, 0x11B9
};
ushort Room_bg_213[9] = {
  0x11BA, 0x11BB, 0x11BC, 0x11BD, 0x11BE, 0x11BF, 0x11C0, 0x11C1, 0x14A9
};
ushort Room_bg_214[5] = {
  0x11C2, 0x11C3, 0x11C4, 0x11C5, 0x11C6
};
ushort Room_bg_215[7] = {
  0x11C7, 0x11C8, 0x11C9, 0x11CA, 0x11CB, 0x11CC, 0x11CD
};
ushort Room_bg_216[12] = {
  0x11CE, 0x11CF, 0x11D0, 0x11D1, 0x11D2, 0x11D3, 0x11D4, 0x11D5, 0x14AA, 0x11D6,
  0x11D7, 0x11D8
};
ushort Room_bg_219[9] = {
  0x11D9, 0x11DA, 0x11DB, 0x11DC, 0x11DD, 0x11DE, 0x11DF, 0x11E0, 0x11E1
};
ushort Room_bg_21A[8] = {
  0x11E2, 0x11E3, 0x11E4, 0x11E5, 0x11E6, 0x11E7, 0x11E8, 0x11E9
};
ushort Room_bg_21B[16] = {
  0x11EA, 0x11EB, 0x11EC, 0x11ED, 0x11EE, 0x11EF, 0x11F0, 0x11F1, 0x11F2, 0x11F3,
  0x11F4, 0x11F5, 0x11F6, 0x11F7, 0x11F8, 0x11F9
};
ushort Room_bg_300[12] = {
  0x11FA, 0x11FB, 0x11FC, 0x11FD, 0x11FE, 0x11FF, 0x1200, 0x1201, 0x1202, 0x1203,
  0x1204, 0x1205
};
ushort Room_bg_301[15] = {
  0x1209, 0x120A, 0x120B, 0x120C, 0x120D, 0x120E, 0x120F, 0x1210, 0x1211, 0x1212,
  0x1213, 0x1214, 0x1215, 0x1216, 0x1217
};
ushort Room_bg_302[6] = {
  0x1218, 0x1219, 0x121A, 0x121B, 0x121C, 0x121D
};
ushort Room_bg_303[10] = {
  0x121E, 0x121F, 0x1220, 0x1221, 0x1222, 0x14AC, 0x1223, 0x14AD, 0x1224, 0x1225
};
ushort Room_bg_304[8] = {
  0x1226, 0x1227, 0x1228, 0x1229, 0x122A, 0x122B, 0x122C, 0x122D
};
ushort Room_bg_305[6] = {
  0x122E, 0x122F, 0x1230, 0x1231, 0x1232, 0x1233
};
ushort Room_bg_306[10] = {
  0x1234, 0x1235, 0x1236, 0x1237, 0x1238, 0x1239, 0x123A, 0x123B, 0x123C, 0x123D
};
ushort Room_bg_307[10] = {
  0x123F, 0x1240, 0x1241, 0x1242, 0x1243, 0x1244, 0x1245, 0x1246, 0x1247, 0x1248
};
ushort Room_bg_308[9] = {
  0x1249, 0x124A, 0x124B, 0x124C, 0x124D, 0x124E, 0x124F, 0x1250, 0x1251
};
ushort Room_bg_309[7] = {
  0x1252, 0x1253, 0x1254, 0x1255, 0x1256, 0x1257, 0x1258
};
ushort Room_bg_30A[8] = {
  0x1259, 0x125A, 0x125B, 0x125C, 0x125D, 0x125E, 0x125F, 0x1260
};
ushort Room_bg_30B[9] = {
  0x1261, 0x1262, 0x1263, 0x1264, 0x1265, 0x1266, 0x1267, 0x1268, 0x1269
};
ushort Room_bg_30C[17] = {
  0x126A, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7,
  0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7, 0x0FD7
};
ushort Room_bg_30D[2] = {0x126B, 0x0FD7};
ushort Room_bg_400[11] = {
  0x14AE, 0x126C, 0x126D, 0x126E, 0x126F, 0x1270, 0x1271, 0x1272, 0x1273, 0x1274,
  0x1275
};
ushort Room_bg_401[11] = {
  0x14AF, 0x1276, 0x1277, 0x1278, 0x1279, 0x127A, 0x127B, 0x127C, 0x127D, 0x127E,
  0x127F
};
ushort Room_bg_402[5] = {
  0x1280, 0x1281, 0x1282, 0x1283, 0x1284
};
ushort Room_bg_403[15] = {
  0x1285, 0x1286, 0x1287, 0x1288, 0x1289, 0x128A, 0x128B, 0x128C, 0x128D, 0x128E,
  0x128F, 0x1290, 0x1291, 0x1292, 0x1293
};
ushort Room_bg_404[11] = {
  0x1294, 0x1295, 0x1296, 0x1297, 0x1298, 0x1299, 0x129A, 0x129B, 0x129C, 0x129D,
  0x129E
};
ushort Room_bg_405[10] = {
  0x129F, 0x12A0, 0x12A1, 0x12A2, 0x12A3, 0x12A4, 0x12A5, 0x12A6, 0x12A7, 0x12A8
};
ushort Room_bg_407[7] = {
  0x12A9, 0x12AA, 0x12AB, 0x12AC, 0x12AD, 0x12AE, 0x12AF
};
ushort Room_bg_408[16] = {
  0x12B0, 0x12B1, 0x12B2, 0x12B3, 0x12B4, 0x12B5, 0x12B6, 0x12B7, 0x12B8, 0x12B9,
  0x12BA, 0x12BB, 0x12BC, 0x12BD, 0x12BE, 0x12BF
};
ushort Room_bg_409[16] = {
  0x12C0, 0x12C1, 0x12C2, 0x12C3, 0x12C4, 0x12C5, 0x12C6, 0x12C7, 0x12C8, 0x12C9,
  0x12CA, 0x12CB, 0x12CC, 0x12CD, 0x12CE, 0x12CF
};
ushort Room_bg_40A[15] = {
  0x12D0, 0x12D1, 0x12D2, 0x12D3, 0x12D4, 0x12D5, 0x12D6, 0x12D7, 0x12D8, 0x12D9,
  0x12DA, 0x12DB, 0x12DC, 0x12DD, 0x12DE
};
ushort Room_bg_40B[4] = {
  0x12DF, 0x12E0, 0x12E1, 0x12E2
};
ushort Room_bg_40C[4] = {
  0x12E3, 0x12E4, 0x12E5, 0x12E6
};
ushort Room_bg_40D[5] = {
  0x12E7, 0x12E8, 0x12E9, 0x12EA, 0x12EB
};
ushort Room_bg_40E[16] = {
  0x12F0, 0x12F1, 0x12F2, 0x12F3, 0x12F4, 0x12F5, 0x12F6, 0x12F7, 0x12F8, 0x12F9,
  0x12FA, 0x12FB, 0x12FC, 0x12FD, 0x12FE, 0x12FF
};
ushort Room_bg_40F[4] = {
  0x1300, 0x1301, 0x1302, 0x1303
};
ushort Room_bg_410[8] = {
  0x1304, 0x1305, 0x1306, 0x1307, 0x1308, 0x1309, 0x130A, 0x130B
};
ushort Room_bg_500[10] = {
  0x14B0, 0x130C, 0x130D, 0x130E, 0x130F, 0x1310, 0x1311, 0x1312, 0x14B1, 0x14B2
};
ushort Room_bg_501[13] = {
  0x1313, 0x1314, 0x1315, 0x1316, 0x1317, 0x1318, 0x1319, 0x131A, 0x131B, 0x131C,
  0x131D, 0x131E, 0x131F
};
ushort Room_bg_502[13] = {
  0x1321, 0x1322, 0x1323, 0x1324, 0x1325, 0x1326, 0x1327, 0x1328, 0x1329, 0x132A,
  0x132B, 0x132C, 0x132D
};
ushort Room_bg_503[3] = {
  0x132E, 0x132F, 0x1330
};
ushort Room_bg_504[10] = {
  0x1331, 0x1332, 0x1333, 0x1334, 0x1335, 0x1336, 0x1337, 0x1338, 0x1339, 0x133A
};
ushort Room_bg_505[14] = {
  0x133B, 0x133C, 0x133D, 0x133E, 0x133F, 0x14B3, 0x14B4, 0x14B5, 0x14B6, 0x14B7,
  0x1340, 0x1341, 0x1342, 0x14A3
};
ushort Room_bg_506[7] = {
  0x1343, 0x1344, 0x1345, 0x1346, 0x1347, 0x1348, 0x1349
};
ushort Room_bg_507[9] = {
  0x134A, 0x134B, 0x134C, 0x134D, 0x134E, 0x134F, 0x1350, 0x1351, 0x1352
};
ushort Room_bg_508[13] = {
  0x1354, 0x1355, 0x1356, 0x1357, 0x1358, 0x1359, 0x135A, 0x135B, 0x135C, 0x135D,
  0x135E, 0x135F, 0x1360
};
ushort Room_bg_509[9] = {
  0x1361, 0x1362, 0x1363, 0x1364, 0x1365, 0x1366, 0x1367, 0x1368, 0x1369
};
ushort Room_bg_600[9] = {
  0x14B8, 0x136A, 0x136B, 0x136C, 0x136D, 0x136E, 0x136F, 0x1370, 0x1371
};
ushort Room_bg_601[6] = {
  0x1372, 0x1373, 0x1374, 0x1375, 0x1376, 0x0FD7
};
ushort Room_bg_602[9] = {
  0x1377, 0x1378, 0x1379, 0x137A, 0x137B, 0x137C, 0x137D, 0x137E, 0x137F
};
ushort Room_bg_603[16] = {
  0x1380, 0x1381, 0x1382, 0x1383, 0x1384, 0x1385, 0x1386, 0x1387, 0x1388, 0x1389,
  0x138A, 0x138B, 0x138C, 0x138D, 0x138E, 0x138F
};
ushort Room_bg_604[16] = {
  0x1390, 0x1391, 0x1392, 0x1393, 0x1394, 0x1395, 0x1396, 0x1397, 0x1398, 0x1399,
  0x139A, 0x139B, 0x139C, 0x139D, 0x139E, 0x139F
};
ushort Room_bg_605[10] = {
  0x13A0, 0x13A1, 0x13A2, 0x13A3, 0x13A4, 0x13A5, 0x13A6, 0x13A7, 0x13A8, 0x13A9
};
ushort Room_bg_606[10] = {
  0x13AC, 0x13AD, 0x13AE, 0x13AF, 0x13B0, 0x13B1, 0x13B2, 0x13B3, 0x13B4, 0x13B5
};
ushort Room_bg_607[14] = {
  0x13B6, 0x13B7, 0x13B8, 0x13B9, 0x13BA, 0x13BB, 0x13BC, 0x13BD, 0x13BE, 0x13BF,
  0x13C0, 0x13C1, 0x13C2, 0x13C3
};
ushort Room_bg_608[16] = {
  0x13C4, 0x13C5, 0x13C6, 0x13C7, 0x13C8, 0x13C9, 0x13CA, 0x13CB, 0x13CC, 0x13CD,
  0x13CE, 0x14A4, 0x13CF, 0x13D0, 0x13D1, 0x13D2
};
ushort Room_bg_609[4] = {
  0x13D3, 0x13D4, 0x13D5, 0x13D6
};
ushort Room_bg_60A[3] = {
  0x13D7, 0x13D8, 0x13D9
};
ushort Room_bg_60B[9] = {
  0x13DA, 0x13DB, 0x13DC, 0x13DD, 0x13DE, 0x13DF, 0x13E0, 0x13E1, 0x13E2
};
ushort Room_bg_60C[10] = {
  0x13E3, 0x13E4, 0x13E5, 0x13E6, 0x13E7, 0x13E8, 0x13E9, 0x13EA, 0x13EB, 0x13EC
};
ushort Room_bg_60D[6] = {
  0x13ED, 0x13EE, 0x13EF, 0x13F0, 0x13F1, 0x13F2
};
ushort Room_bg_60E[2] = {0x13F4, 0x13F5};
ushort Room_bg_60F[5] = {
  0x13F6, 0x13F7, 0x13F8, 0x13F9, 0x13FA
};
ushort Room_bg_610[11] = {
  0x13FB, 0x13FC, 0x13FD, 0x13FE, 0x13FF, 0x1400, 0x1401, 0x1402, 0x1403, 0x1404,
  0x1405
};
ushort Room_bg_611[16] = {
  0x1406, 0x1407, 0x1408, 0x1409, 0x140A, 0x140B, 0x140C, 0x140D, 0x140E, 0x140F,
  0x1410, 0x1411, 0x1412, 0x1413, 0x1414, 0x1415
};
ushort Room_bg_612[12] = {
  0x1416, 0x1417, 0x1418, 0x1419, 0x141A, 0x141B, 0x141C, 0x141D, 0x141E, 0x141F,
  0x1420, 0x1421
};
ushort Room_bg_613[7] = {
  0x1422, 0x1423, 0x1424, 0x1425, 0x1426, 0x1427, 0x1428
};
ushort Room_bg_614[14] = {
  0x1429, 0x142A, 0x142B, 0x142C, 0x142D, 0x142E, 0x142F, 0x1430, 0x1431, 0x1432,
  0x1433, 0x1434, 0x1435, 0x1436
};
ushort Room_bg_615[14] = {
  0x1437, 0x1438, 0x1439, 0x143A, 0x143B, 0x143C, 0x143D, 0x143E, 0x143F, 0x1440,
  0x14A5, 0x1441, 0x1442, 0x1443
};
ushort Room_bg_616[12] = {
  0x1444, 0x1445, 0x1446, 0x1447, 0x1448, 0x1449, 0x144A, 0x144B, 0x144C, 0x144D,
  0x144E, 0x144F
};
ushort Room_bg_617[16] = {
  0x1450, 0x1451, 0x1452, 0x1453, 0x1454, 0x1455, 0x1456, 0x1457, 0x1458, 0x1459,
  0x145A, 0x145B, 0x145C, 0x145D, 0x14A6, 0x145E
};
ushort Room_bg_700[10] = {
  0x145F, 0x1460, 0x1461, 0x1462, 0x1463, 0x1464, 0x1465, 0x1466, 0x1467, 0x1468
};
ushort Room_bg_701[12] = {
  0x1469, 0x146A, 0x146B, 0x146C, 0x146D, 0x146E, 0x146F, 0x1470, 0x1471, 0x1472,
  0x1473, 0x1474
};
ushort Room_bg_702[16] = {
  0x1475, 0x1476, 0x1477, 0x1478, 0x1479, 0x147A, 0x147B, 0x147C, 0x147D, 0x147E,
  0x147F, 0x1480, 0x1481, 0x1482, 0x1483, 0x1484
};
ushort Room_bg_703[14] = {
  0x1485, 0x1486, 0x1487, 0x1488, 0x1489, 0x148A, 0x148B, 0x148C, 0x148D, 0x148E,
  0x148F, 0x1490, 0x1491, 0x1492
};
ushort Room_bg_704[15] = {
  0x1493, 0x1494, 0x1495, 0x1496, 0x1497, 0x1498, 0x1499, 0x149A, 0x149B, 0x149C,
  0x149D, 0x149E, 0x149F, 0x14A0, 0x14A1
};
ushort *Room_bg_st1[30] = {
  Room_bg_100, Room_bg_101, Room_bg_102, Room_bg_103,
  Room_bg_104, Room_bg_105, Room_bg_106, Room_bg_107,
  Room_bg_108, Room_bg_109, Room_bg_10A, Room_bg_10B,
  Room_bg_10C, Room_bg_10D, Room_bg_10E, Room_bg_10F,
  Room_bg_110, Room_bg_111, Room_bg_112, Room_bg_113,
  Room_bg_114, Room_bg_115, Room_bg_116, Room_bg_117,
  Room_bg_118, Room_bg_119, Room_bg_11A, Room_bg_11B,
  Room_bg_11C, Room_bg_11D
};
ushort *Room_bg_st2[28] = {
  Room_bg_200, Room_bg_201, Room_bg_202, Room_bg_203,
  Room_bg_204, Room_bg_205, Room_bg_206, Room_bg_207,
  Room_bg_208, Room_bg_209, Room_bg_20A, Room_bg_20B,
  Room_bg_20C, Room_bg_20D, Room_bg_20E, Room_bg_20F,
  Room_bg_210, Room_bg_211, Room_bg_212, Room_bg_213,
  Room_bg_214, Room_bg_215, Room_bg_216, 0xFFFFFFFF,
  0xFFFFFFFF, Room_bg_219, Room_bg_21A, Room_bg_21B
};
ushort *Room_bg_st3[16] = {
  Room_bg_300, Room_bg_301, Room_bg_302, Room_bg_303,
  Room_bg_304, Room_bg_305, Room_bg_306, Room_bg_307,
  Room_bg_308, Room_bg_309, Room_bg_30A, Room_bg_30B,
  Room_bg_30C, Room_bg_30D, 0xFFFFFFFF, 0xFFFFFFFF
};
ushort *Room_bg_st4[20] = {
  Room_bg_400, Room_bg_401, Room_bg_402, Room_bg_403,
  Room_bg_404, Room_bg_405, 0xFFFFFFFF, Room_bg_407,
  Room_bg_408, Room_bg_409, Room_bg_40A, Room_bg_40B,
  Room_bg_40C, Room_bg_40D, Room_bg_40E, Room_bg_40F,
  Room_bg_410, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};
ushort *Room_bg_st5[12] = {
  Room_bg_500, Room_bg_501, Room_bg_502, Room_bg_503,
  Room_bg_504, Room_bg_505, Room_bg_506, Room_bg_507,
  Room_bg_508, Room_bg_509, 0xFFFFFFFF, 0xFFFFFFFF
};
ushort *Room_bg_st6[24] = {
  Room_bg_600, Room_bg_601, Room_bg_602, Room_bg_603,
  Room_bg_604, Room_bg_605, Room_bg_606, Room_bg_607,
  Room_bg_608, Room_bg_609, Room_bg_60A, Room_bg_60B,
  Room_bg_60C, Room_bg_60D, Room_bg_60E, Room_bg_60F,
  Room_bg_610, Room_bg_611, Room_bg_612, Room_bg_613,
  Room_bg_614, Room_bg_615, Room_bg_616, Room_bg_617
};
ushort *Room_bg_st7[8] = {
  Room_bg_700, Room_bg_701, Room_bg_702, Room_bg_703,
  Room_bg_704, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};
ushort **Room_bg_tbl[7] = {
  Room_bg_st1, Room_bg_st2, Room_bg_st3, Room_bg_st4, Room_bg_st5,
  Room_bg_st6, Room_bg_st7
};
char Room_view_cost_100[12] = {3, 3, 0, 3, 0, 1, 0, 0, 0, 0, 0, 0};
char Room_view_cost_111[12] = {0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 5, 0};
char Room_view_cost_112[16] = {0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
char Room_view_cost_115[16] = {0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0};
char Room_view_cost_119[8] = {0, 0, 0, 0, 4, 0, 0, 0};
char Room_view_cost_11B[12] = {0, 2, 4, 2, 0, 0, 0, 0, 0, 0, 0, 0};
char Room_view_cost_202[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 1};
char Room_view_cost_203[8] = {0, 0, 0, 0, 2, 0, 0, 0};
char Room_view_cost_20C[12] = {0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0};
char Room_view_cost_20D[12] = {0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0};
char Room_view_cost_407[4] = {2, 1, 0, 0};
char Room_view_cost_40A[16] = {3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
char Room_view_cost_410[8] = {2, 2, 2, 0, 0, 0, 0, 0};
char Room_view_cost_500[12] = {7, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
char Room_view_cost_60D[8] = {6, 6, 6, 6, 2, 0, 0, 0};
char *Room_view_cost_st1[30] = {
  Room_view_cost_100, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, Room_view_cost_111, Room_view_cost_112, 0,
  0, Room_view_cost_115, 0, 0,
  0, Room_view_cost_119, 0, Room_view_cost_11B,
  0, 0
};
char *Room_view_cost_st2[28] = {
  0, 0, Room_view_cost_202, Room_view_cost_203,
  0, 0, 0, 0,
  0, 0, 0, 0,
  Room_view_cost_20C, Room_view_cost_20D, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0
};
char *Room_view_cost_st3[16] = {
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0
};
char *Room_view_cost_st4[20] = {
  0, 0, 0, 0,
  0, 0, 0, Room_view_cost_407,
  0, 0, Room_view_cost_40A, 0,
  0, 0, 0, 0,
  Room_view_cost_410, 0, 0, 0
};
char *Room_view_cost_st5[12] = {
  Room_view_cost_500, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0
};
char *Room_view_cost_st6[24] = {
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0,
  0, Room_view_cost_60D, 0, 0,
  0, 0, 0, 0,
  0, 0, 0, 0
};
char *Room_view_cost_st7[8] = {
  0, 0, 0, 0,
  0, 0, 0, 0
};
char **Room_view_cost_tbl[7] = {
  Room_view_cost_st1, Room_view_cost_st2, Room_view_cost_st3, Room_view_cost_st4,
  Room_view_cost_st5, Room_view_cost_st6, Room_view_cost_st7
};
float Em_view_cost[48][2] = {
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {2.0f, 3.0f},
  {0.3f, 1.0f},
  {1.5f, 3.0f},
  {17.0f, 16.0f},
  {1.5f, 3.0f},
  {2.0f, 5.0f},
  {0.3f, 0.3f},
  {0.3f, 0.3f},
  {4.5f, 7.5f},
  {0.3f, 0.3f},
  {4.5f, 6.5f},
  {5.0f, 6.5f},
  {1.0f, 1.5f},
  {0.6f, 0.6f},
  {1.5f, 4.0f},
  {0.3f, 0.3f},
  {2.0f, 4.0f},
  {2.0f, 6.5f},
  {0.0f, 0.0f},
  {2.0f, 7.5f},
  {5.0f, 12.0f},
  {0.0f, 0.0f},
  {10.0f, 10.0f},
  {1.0f, 2.0f},
  {1.0f, 2.0f},
  {1.5f, 4.0f},
  {3.0f, 4.0f},
  {0.4f, 0.4f},
  {0.0f, 0.0f},
  {0.0f, 0.0f},
  {0.5f, 0.5f},
  {0.5f, 0.5f}
};
uchar Mode_view_cost[28] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 3, 4, 0, 0, 0, 7, 4, 0, 7, 7, 0, 0, 0, 0, 0, 16, 0, 240};

ulong Cut_check(ulong Flg) {
  GLOBAL *pG;
  VCUT *cp;

  pG = &G;
  for (cp = pG->Cccut_next + 1; cp->Fcut == pG->Cut_no; cp++) {
    if (cp->Be_flg && (cp->nFloor == 0xff || cp->nFloor == pG->Player.nFloor) &&
        Hit_ck_point4((VECTOR *)&pG->Player.Pos_x, cp)) {
      Cut_change(cp->Tcut);
      return 1;
    }
  }
  if (Flg) {
    Cut_change(pG->Cut_no);
    return 1;
  }
  return 0;
}

void Cut_change(ulong Fc) {
  GLOBAL *pG = &G;

  Cut_set(Fc);
  pG->Cccut_next = Ccut_serach(Fc);
  if (pG->pRoom) {
    Set_view((long *)&pG->pRoom->pRcut[pG->Cut_no].View_p, (long *)&pG->pRoom->pRcut[pG->Cut_no].View_r);
    Snd_listener_set((long *)&pG->pRoom->pRcut[pG->Cut_no].View_p, (long *)&pG->pRoom->pRcut[pG->Cut_no].View_r);
    SetGeomScreen(pG->pRoom->pRcut[pG->Cut_no].ViewR >> 7);
  }
  View_fit(Cut_view_level());
  Cut_sprite_set(0);
}

VCUT *Ccut_serach(ulong Fc) {
  VCUT *pCcut;

  pCcut = G.pRoom->pVcut;
  while (pCcut->Fcut != Fc) {
    pCcut++;
  }
  return pCcut;
}

ulong Hit_ck_point4(VECTOR *p, VCUT *cp) {
  long x0;
  long dx;
  long dz;
  long x1;
  long z1;
  long x3;
  long z3;
  long x2;
  long z2;

  x0 = cp->Xz[0][0];
  dz = p->vz - cp->Xz[0][1];
  x1 = cp->Xz[1][0] - x0;
  dx = p->vx - x0;
  z1 = cp->Xz[1][1] - cp->Xz[0][1];
  x3 = cp->Xz[3][0] - x0;
  z3 = cp->Xz[3][1] - cp->Xz[0][1];
  if (x1 * dz > z1 * dx || x3 * dz < z3 * dx) {
    return 0;
  }
  x2 = cp->Xz[2][0] - x0;
  z2 = cp->Xz[2][1] - cp->Xz[0][1];
  dz -= z2;
  x1 -= x2;
  dx -= x2;
  z1 -= z2;
  x3 -= x2;
  z3 -= z2;
  if (x1 * dz < z1 * dx || x3 * dz > z3 * dx) {
    return 0;
  }
  return 1;
}

ulong Hit_ck_box(VECTOR *p, BOX *q) {
  if ((ulong)(p->vx - q->X) > q->W || (ulong)(p->vz - q->Z) > q->D) {
    return 0;
  }
  return 1;
}

float DistF_sq_xz(float x0, float z0, float x1, float z1) {
  float dx = x1 - x0;
  float dz = z1 - z0;

  return dx * dx + dz * dz;
}

float DistF_seg_sq_xz(float x0, float z0, float x1, float z1, float px, float pz) {
  float dx;
  float dz;
  float t;

  dx = x1 - x0;
  dz = z1 - z0;
  t = (px - x0) * dx + (pz - z0) * dz;
  if (t == 0.0f) {
    if (px == x0) {
      return DistF_sq_xz(px, pz, x0, z0);
    }
    return DistF_sq_xz(px, pz, x1, z1);
  }
  t /= dx * dx + dz * dz;
  if (t < 0.0f) {
    return DistF_sq_xz(px, pz, x0, z0);
  }
  if (t > 1.0f) {
    return DistF_sq_xz(px, pz, x1, z1);
  }
  return DistF_sq_xz(x0, z0, x0 + t * dx, z0 + t * dz);
}

long Cut_view_level(void) {
  long i;
  long j;
  long n;
  float best;
  float sum;
  float d;
  float r;
  float w;
  F83_OUTLINE *o;
  ENEMY_WORK **pp;
  ENEMY_WORK *pEm;
  long k;
  char *t;
  GLOBAL *pG;
  long dx;
  long dy;
  long dz;

  pG = &G;
  i = 0;
  sum = 0.0f;
  best = -1.0f;
  while (1) {
    if (!(i < 4)) {
      break;
    }
    j = i == 3 ? 0 : i + 1;
    o = (F83_OUTLINE *)G.Cccut;
    d = DistF_seg_sq_xz(o->pt[i][0], o->pt[i][1], o->pt[j][0], o->pt[j][1], Geom.View_p[0], Geom.View_p[2]);
    if (best == -1.0f || d < best) {
      best = d;
    }
    i++;
  }
  best /= 1000000.0f;
  pp = &pG->pEnemy[2];
  while (1) {
    if (pp == pG->ppEnemy_end) {
      break;
    }
    pEm = *pp;
    if (pEm->Id) {
      if (pEm->Id < 0x11) {
        k = 0;
      } else if (pEm->Id >= 0x40) {
        k = 0;
      } else {
        k = pEm->Id - 0x10;
      }
      if (pEm->Be_flg & BE_NO_OBA) {
        sum += Em_view_cost[k][0];
      } else {
        sum += Em_view_cost[k][1];
      }
    }
    pp++;
  }
  dy = Geom.View_r[1] - Geom.View_p[1];
  dy *= dy;
  dx = Geom.View_r[0] - Geom.View_p[0];
  dx *= dx;
  dz = Geom.View_r[2] - Geom.View_p[2];
  dz *= dz;
  r = (float)(ulong)dy / ((float)(ulong)dx + (float)(ulong)dz) * 1000.0f;
  if (r < 2.25f) {
    w = 0.9f;
  } else if (r < 16.0f) {
    w = 0.75f;
  } else if (r < 100.0f) {
    w = 0.55f;
  } else {
    w = 0.45f;
  }
  if (Geom.View_r[1] < Geom.View_p[1]) {
    w *= 1.25f;
  }
  if (best < 1.25f) {
    w += 0.35f;
  } else if (best < 2.5f) {
    w += 0.3f;
  } else if (best < 4.0f) {
    w += 0.25f;
  } else if (best < 9.0f) {
    w += 0.2f;
  } else if (best < 64.0f) {
    w += 0.15f;
  } else if (best < 144.0f) {
    w += 0.1f;
  }
  n = 20;
  n -= (long)(w * sum);
  t = Room_view_cost_tbl[pG->Stage_no][pG->Room_no];
  if (t) {
    n -= t[pG->Cut_no];
  }
  if (G.Status_flg & STAT_BOW_GAS) {
    n -= 5;
  }
  if (G.System_flg & (SYS_SURVIVOR | SYS_TOFU)) {
    n -= 5;
  }
  if (G.Status_flg & STAT_EVENT) {
    n -= 6;
  } else {
    n -= Mode_view_cost[St.Equip_item_id];
  }
  if (n <= 0) {
    n = 1;
  } else if (n > 20) {
    n = 20;
  }
  return n;
}

void Room_bg_request(void) {
  GLOBAL *pG = &G;

  if (Main.Bg_chg_flg == 2) {
    return;
  }
  if (pG->System_flg & SYS_BG_SKIP) {
    pG->System_flg &= ~SYS_BG_SKIP;
    return;
  }
  Bg_request(Room_bg_tbl[pG->Stage_no][pG->Room_no][pG->Cut_no]);
  Zbuf_clear_set();
}
