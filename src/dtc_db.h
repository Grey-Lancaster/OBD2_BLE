// Generated from fabiovila/OBDIICodes codes.json (MIT License, Copyright (c) 2023 Fabio).
// SAE-defined powertrain codes only (P0, P2, P3). Spacing glitches fixed, reserved entries dropped.
// Regenerate with tools/make_dtc_db.py rather than editing by hand.
#pragma once
#include <stdint.h>
static const uint16_t DTC_DB_COUNT = 2068;
// key = the code's last four characters as hex: P0420 -> 0x0420 (P codes only)
static const uint16_t DTC_DB_KEYS[] = {
  0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C,
  0x000D, 0x000E, 0x000F, 0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018,
  0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E, 0x001F, 0x0020, 0x0021, 0x0022, 0x0023, 0x0024,
  0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002A, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F, 0x0030,
  0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x003A, 0x003B, 0x003C,
  0x003D, 0x003E, 0x003F, 0x0040, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047, 0x0048,
  0x0049, 0x004A, 0x004B, 0x004C, 0x004D, 0x004E, 0x004F, 0x0050, 0x0051, 0x0052, 0x0053, 0x0054,
  0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005A, 0x005B, 0x005C, 0x005D, 0x005E, 0x005F, 0x0060,
  0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x0069, 0x006A, 0x006B, 0x006C,
  0x006D, 0x006E, 0x006F, 0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078,
  0x0079, 0x007A, 0x007B, 0x007C, 0x007D, 0x007E, 0x007F, 0x0080, 0x0081, 0x0082, 0x0083, 0x0084,
  0x0085, 0x0086, 0x0087, 0x0088, 0x0089, 0x008A, 0x008B, 0x008C, 0x008D, 0x008E, 0x008F, 0x0090,
  0x0091, 0x0092, 0x0093, 0x0094, 0x0095, 0x0096, 0x0097, 0x0098, 0x0099, 0x009A, 0x009B, 0x009C,
  0x009D, 0x009E, 0x009F, 0x00A0, 0x00A1, 0x00A2, 0x00A3, 0x00A4, 0x00A5, 0x00A6, 0x00A7, 0x00A8,
  0x00A9, 0x00AA, 0x00AB, 0x00AC, 0x00AD, 0x00AE, 0x00AF, 0x00B0, 0x00B1, 0x00B2, 0x00B3, 0x00B4,
  0x00B5, 0x00B6, 0x00B7, 0x00B8, 0x00B9, 0x00BA, 0x00BB, 0x00BC, 0x00BD, 0x00BE, 0x00BF, 0x0100,
  0x0101, 0x0102, 0x0103, 0x0104, 0x0105, 0x0106, 0x0107, 0x0108, 0x0109, 0x010A, 0x010B, 0x010C,
  0x010D, 0x010E, 0x010F, 0x0110, 0x0111, 0x0112, 0x0113, 0x0114, 0x0115, 0x0116, 0x0117, 0x0118,
  0x0119, 0x011A, 0x011B, 0x011C, 0x011D, 0x0120, 0x0121, 0x0122, 0x0123, 0x0124, 0x0125, 0x0126,
  0x0127, 0x0128, 0x0129, 0x012A, 0x012B, 0x012C, 0x012D, 0x012E, 0x0130, 0x0131, 0x0132, 0x0133,
  0x0134, 0x0135, 0x0136, 0x0137, 0x0138, 0x0139, 0x013A, 0x013B, 0x013C, 0x013D, 0x013E, 0x013F,
  0x0140, 0x0141, 0x0142, 0x0143, 0x0144, 0x0145, 0x0146, 0x0147, 0x0148, 0x0149, 0x014A, 0x014B,
  0x014C, 0x014D, 0x014E, 0x0150, 0x0151, 0x0152, 0x0153, 0x0154, 0x0155, 0x0156, 0x0157, 0x0158,
  0x0159, 0x015A, 0x015B, 0x015C, 0x015D, 0x0160, 0x0161, 0x0162, 0x0163, 0x0164, 0x0165, 0x0166,
  0x0167, 0x0168, 0x0169, 0x0170, 0x0171, 0x0172, 0x0173, 0x0174, 0x0175, 0x0176, 0x0177, 0x0178,
  0x0179, 0x0180, 0x0181, 0x0182, 0x0183, 0x0184, 0x0185, 0x0186, 0x0187, 0x0188, 0x0189, 0x018A,
  0x018B, 0x018C, 0x018D, 0x018E, 0x018F, 0x0190, 0x0191, 0x0192, 0x0193, 0x0194, 0x0195, 0x0196,
  0x0197, 0x0198, 0x0199, 0x0200, 0x0201, 0x0202, 0x0203, 0x0204, 0x0205, 0x0206, 0x0207, 0x0208,
  0x0209, 0x020A, 0x020B, 0x020C, 0x020D, 0x020E, 0x020F, 0x0210, 0x0211, 0x0212, 0x0213, 0x0214,
  0x0215, 0x0216, 0x0217, 0x0218, 0x0219, 0x021A, 0x021B, 0x021C, 0x021D, 0x021E, 0x021F, 0x0220,
  0x0221, 0x0222, 0x0223, 0x0224, 0x0225, 0x0226, 0x0227, 0x0228, 0x0229, 0x022A, 0x022B, 0x022C,
  0x022D, 0x022E, 0x022F, 0x0230, 0x0231, 0x0232, 0x0233, 0x0234, 0x0235, 0x0236, 0x0237, 0x0238,
  0x0239, 0x023A, 0x023B, 0x023C, 0x023D, 0x023E, 0x023F, 0x0240, 0x0241, 0x0242, 0x0243, 0x0244,
  0x0245, 0x0246, 0x0247, 0x0248, 0x0249, 0x024A, 0x024B, 0x024C, 0x024D, 0x024E, 0x024F, 0x0250,
  0x0251, 0x0252, 0x0253, 0x0254, 0x0255, 0x0256, 0x0257, 0x0258, 0x0259, 0x025A, 0x025B, 0x025C,
  0x025D, 0x0260, 0x0261, 0x0262, 0x0263, 0x0264, 0x0265, 0x0266, 0x0267, 0x0268, 0x0269, 0x0270,
  0x0271, 0x0272, 0x0273, 0x0274, 0x0275, 0x0276, 0x0277, 0x0278, 0x0279, 0x0280, 0x0281, 0x0282,
  0x0283, 0x0284, 0x0285, 0x0286, 0x0287, 0x0288, 0x0289, 0x0290, 0x0291, 0x0292, 0x0293, 0x0294,
  0x0295, 0x0296, 0x0297, 0x0298, 0x0299, 0x029A, 0x029B, 0x029C, 0x029D, 0x029E, 0x029F, 0x02A0,
  0x02A1, 0x02A2, 0x02A3, 0x02A4, 0x02A5, 0x02A6, 0x02A7, 0x02A8, 0x02A9, 0x02AA, 0x02AB, 0x02AC,
  0x02AD, 0x02AE, 0x02AF, 0x02B0, 0x02B1, 0x02B2, 0x02B3, 0x02B4, 0x02B5, 0x02B6, 0x02B7, 0x02B8,
  0x02B9, 0x02BA, 0x02BB, 0x02BC, 0x02BD, 0x02BE, 0x02BF, 0x02C0, 0x02C1, 0x02C2, 0x02C3, 0x02C4,
  0x02C5, 0x02C6, 0x02C7, 0x02C8, 0x02C9, 0x02CA, 0x02CB, 0x02CC, 0x02CD, 0x02CE, 0x02CF, 0x02D0,
  0x02D1, 0x02D2, 0x02D3, 0x02D4, 0x02D5, 0x02D6, 0x02D7, 0x02D8, 0x02D9, 0x02DA, 0x02DB, 0x02DC,
  0x02DD, 0x02DE, 0x02DF, 0x02E0, 0x02E1, 0x02E2, 0x02E3, 0x02E4, 0x02E5, 0x02E6, 0x02E7, 0x02E8,
  0x02E9, 0x02EA, 0x02EB, 0x02EC, 0x02ED, 0x02EE, 0x02EF, 0x02F0, 0x02F1, 0x02F2, 0x02F3, 0x02F4,
  0x02F5, 0x02F6, 0x02F7, 0x02F8, 0x02F9, 0x02FA, 0x0300, 0x0301, 0x0302, 0x0303, 0x0304, 0x0305,
  0x0306, 0x0307, 0x0308, 0x0309, 0x0310, 0x0311, 0x0312, 0x0313, 0x0314, 0x0315, 0x0316, 0x0317,
  0x0318, 0x0319, 0x0320, 0x0321, 0x0322, 0x0323, 0x0324, 0x0325, 0x0326, 0x0327, 0x0328, 0x0329,
  0x032A, 0x032B, 0x032C, 0x032E, 0x0330, 0x0331, 0x0332, 0x0333, 0x0334, 0x0335, 0x0336, 0x0337,
  0x0338, 0x0339, 0x033A, 0x033B, 0x033C, 0x033D, 0x033E, 0x0340, 0x0341, 0x0342, 0x0343, 0x0344,
  0x0345, 0x0346, 0x0347, 0x0348, 0x0349, 0x0350, 0x0351, 0x0352, 0x0353, 0x0354, 0x0355, 0x0356,
  0x0357, 0x0358, 0x0359, 0x0360, 0x0361, 0x0362, 0x0363, 0x0365, 0x0366, 0x0367, 0x0368, 0x0369,
  0x0370, 0x0371, 0x0372, 0x0373, 0x0374, 0x0375, 0x0376, 0x0377, 0x0378, 0x0379, 0x037E, 0x037F,
  0x0380, 0x0381, 0x0382, 0x0383, 0x0384, 0x0385, 0x0386, 0x0387, 0x0388, 0x0389, 0x0390, 0x0391,
  0x0392, 0x0393, 0x0394, 0x0400, 0x0401, 0x0402, 0x0403, 0x0404, 0x0405, 0x0406, 0x0407, 0x0408,
  0x0409, 0x040A, 0x040B, 0x040D, 0x040F, 0x0410, 0x0411, 0x0412, 0x0413, 0x0414, 0x0415, 0x0416,
  0x0417, 0x0418, 0x0419, 0x041A, 0x041B, 0x041C, 0x041D, 0x041E, 0x0420, 0x0421, 0x0422, 0x0423,
  0x0424, 0x0425, 0x0426, 0x0427, 0x0428, 0x0429, 0x042A, 0x042B, 0x042C, 0x042D, 0x042E, 0x0430,
  0x0431, 0x0432, 0x0433, 0x0434, 0x0435, 0x0436, 0x0437, 0x0438, 0x0439, 0x043A, 0x043B, 0x043C,
  0x043E, 0x0440, 0x0441, 0x0442, 0x0443, 0x0444, 0x0445, 0x0446, 0x0447, 0x0448, 0x0449, 0x044A,
  0x044C, 0x044E, 0x044F, 0x0450, 0x0451, 0x0452, 0x0453, 0x0454, 0x0455, 0x0456, 0x0457, 0x0458,
  0x0459, 0x045A, 0x045B, 0x045C, 0x045D, 0x045F, 0x0460, 0x0461, 0x0462, 0x0463, 0x0464, 0x0465,
  0x0466, 0x0467, 0x0468, 0x0469, 0x046A, 0x046B, 0x046D, 0x046E, 0x046F, 0x0470, 0x0471, 0x0472,
  0x0473, 0x0474, 0x0475, 0x0476, 0x0477, 0x0478, 0x0479, 0x047A, 0x047B, 0x047C, 0x047D, 0x047E,
  0x0480, 0x0481, 0x0482, 0x0483, 0x0484, 0x0485, 0x0486, 0x0487, 0x0488, 0x0489, 0x048A, 0x048B,
  0x048C, 0x048D, 0x048E, 0x048F, 0x0490, 0x0491, 0x0492, 0x0493, 0x0494, 0x0495, 0x0496, 0x0497,
  0x0498, 0x0499, 0x049A, 0x049B, 0x049C, 0x049D, 0x049E, 0x049F, 0x04A0, 0x04A1, 0x04A2, 0x04A3,
  0x04A4, 0x04A5, 0x04A6, 0x04A7, 0x04A8, 0x04A9, 0x04AA, 0x0500, 0x0501, 0x0502, 0x0503, 0x0504,
  0x0505, 0x0506, 0x0507, 0x0508, 0x0509, 0x050A, 0x050B, 0x050C, 0x050D, 0x050E, 0x050F, 0x0510,
  0x0511, 0x0512, 0x0513, 0x0514, 0x0515, 0x0516, 0x0517, 0x0518, 0x0519, 0x051A, 0x051B, 0x051C,
  0x051D, 0x051E, 0x051F, 0x0520, 0x0521, 0x0522, 0x0523, 0x0524, 0x0525, 0x0526, 0x0527, 0x0528,
  0x0529, 0x052A, 0x052B, 0x052C, 0x052D, 0x052E, 0x0530, 0x0531, 0x0532, 0x0533, 0x0534, 0x0535,
  0x0536, 0x0537, 0x0538, 0x0539, 0x053A, 0x053B, 0x053C, 0x0540, 0x0541, 0x0542, 0x0543, 0x0544,
  0x0545, 0x0546, 0x0547, 0x0548, 0x0549, 0x054A, 0x054B, 0x054C, 0x054D, 0x0550, 0x0551, 0x0552,
  0x0553, 0x0554, 0x0555, 0x0556, 0x0557, 0x0558, 0x0559, 0x0560, 0x0561, 0x0562, 0x0563, 0x0564,
  0x0565, 0x0566, 0x0567, 0x0568, 0x0569, 0x056A, 0x056B, 0x0570, 0x0571, 0x0572, 0x0573, 0x0574,
  0x0575, 0x0576, 0x0577, 0x0578, 0x0579, 0x0580, 0x0581, 0x0582, 0x0583, 0x0584, 0x0585, 0x0586,
  0x0587, 0x0588, 0x0589, 0x0590, 0x0591, 0x0592, 0x0593, 0x0594, 0x0595, 0x0596, 0x0597, 0x0598,
  0x0599, 0x0600, 0x0602, 0x0603, 0x0604, 0x0605, 0x0606, 0x0607, 0x0608, 0x0609, 0x060A, 0x060B,
  0x060C, 0x060D, 0x060E, 0x060F, 0x0610, 0x0611, 0x0612, 0x0613, 0x0614, 0x0615, 0x0616, 0x0617,
  0x0618, 0x0619, 0x061A, 0x061D, 0x061E, 0x0620, 0x0621, 0x0622, 0x0623, 0x0624, 0x0625, 0x0626,
  0x0627, 0x0628, 0x0629, 0x062A, 0x062B, 0x062D, 0x062E, 0x062F, 0x0630, 0x0631, 0x0632, 0x0633,
  0x0634, 0x0635, 0x0636, 0x0637, 0x0638, 0x0639, 0x063A, 0x063B, 0x063C, 0x063D, 0x063E, 0x063F,
  0x0640, 0x0641, 0x0642, 0x0643, 0x0644, 0x0645, 0x0646, 0x0647, 0x0648, 0x0649, 0x064A, 0x064B,
  0x064D, 0x064E, 0x0650, 0x0651, 0x0652, 0x0653, 0x0654, 0x0655, 0x0656, 0x0657, 0x0658, 0x0659,
  0x065A, 0x065C, 0x0660, 0x0661, 0x0662, 0x0663, 0x0664, 0x0665, 0x0666, 0x0667, 0x0668, 0x0669,
  0x066A, 0x066C, 0x066F, 0x0670, 0x0671, 0x0672, 0x0673, 0x0674, 0x0675, 0x0676, 0x0677, 0x0678,
  0x0679, 0x067A, 0x067B, 0x067C, 0x067D, 0x067E, 0x0680, 0x0681, 0x0682, 0x0683, 0x0684, 0x0685,
  0x0686, 0x0687, 0x0688, 0x0689, 0x068E, 0x0690, 0x0691, 0x0692, 0x0693, 0x0694, 0x0695, 0x0696,
  0x0697, 0x0698, 0x0699, 0x069A, 0x069B, 0x069C, 0x069D, 0x06A1, 0x06A2, 0x06A3, 0x06A5, 0x06A7,
  0x06A8, 0x06A9, 0x06AF, 0x06B0, 0x06B2, 0x06B6, 0x06B8, 0x06B9, 0x06BA, 0x06BB, 0x06BC, 0x06BD,
  0x06BF, 0x06C0, 0x06C1, 0x06C2, 0x06C4, 0x06C5, 0x06C6, 0x06C7, 0x06C8, 0x06C9, 0x06CA, 0x06CB,
  0x06CC, 0x06CD, 0x06CE, 0x06D0, 0x06D1, 0x0700, 0x0701, 0x0702, 0x0703, 0x0704, 0x0705, 0x0706,
  0x0707, 0x0708, 0x0709, 0x070A, 0x070B, 0x070C, 0x070D, 0x070E, 0x070F, 0x0710, 0x0711, 0x0712,
  0x0713, 0x0714, 0x0715, 0x0716, 0x0717, 0x0718, 0x0719, 0x071A, 0x071B, 0x071C, 0x071D, 0x071E,
  0x071F, 0x0720, 0x0721, 0x0722, 0x0723, 0x0724, 0x0725, 0x0726, 0x0727, 0x0728, 0x0729, 0x072A,
  0x072B, 0x072C, 0x072D, 0x072E, 0x072F, 0x0730, 0x0731, 0x0732, 0x0733, 0x0734, 0x0735, 0x0736,
  0x0737, 0x0738, 0x0739, 0x073A, 0x073B, 0x073C, 0x073D, 0x073E, 0x073F, 0x0740, 0x0741, 0x0742,
  0x0743, 0x0744, 0x0745, 0x0746, 0x0747, 0x0748, 0x0749, 0x074A, 0x074B, 0x074C, 0x074D, 0x074E,
  0x074F, 0x0750, 0x0751, 0x0752, 0x0753, 0x0754, 0x0755, 0x0756, 0x0757, 0x0758, 0x0759, 0x075A,
  0x075B, 0x075C, 0x075D, 0x075E, 0x075F, 0x0760, 0x0761, 0x0762, 0x0763, 0x0764, 0x0765, 0x0766,
  0x0767, 0x0768, 0x0769, 0x076A, 0x076B, 0x076C, 0x076D, 0x076E, 0x076F, 0x0770, 0x0771, 0x0772,
  0x0773, 0x0774, 0x0775, 0x0776, 0x0777, 0x0778, 0x0779, 0x077A, 0x077B, 0x0780, 0x0781, 0x0782,
  0x0783, 0x0784, 0x0785, 0x0786, 0x0787, 0x0788, 0x0789, 0x078A, 0x078B, 0x078C, 0x078D, 0x078E,
  0x0790, 0x0791, 0x0792, 0x0793, 0x0794, 0x0795, 0x0796, 0x0797, 0x0798, 0x0799, 0x079A, 0x079B,
  0x079C, 0x079D, 0x079E, 0x079F, 0x07A0, 0x07A1, 0x07A2, 0x07A3, 0x07A4, 0x07A5, 0x07A6, 0x07A7,
  0x07A8, 0x07A9, 0x07AA, 0x07AB, 0x07AC, 0x07AD, 0x07AE, 0x07AF, 0x07B0, 0x07B1, 0x07B2, 0x07B3,
  0x07B4, 0x07B5, 0x07B6, 0x07B7, 0x07B8, 0x07B9, 0x07BA, 0x07BB, 0x07BC, 0x07BD, 0x07BE, 0x0800,
  0x0801, 0x0802, 0x0803, 0x0804, 0x0805, 0x0806, 0x0807, 0x0808, 0x0809, 0x080A, 0x0810, 0x0811,
  0x0812, 0x0813, 0x0814, 0x0815, 0x0816, 0x0817, 0x0818, 0x0819, 0x081A, 0x081B, 0x081C, 0x081D,
  0x081E, 0x0829, 0x0830, 0x0831, 0x0832, 0x0833, 0x0834, 0x0835, 0x0836, 0x0837, 0x0838, 0x0839,
  0x083A, 0x083B, 0x083C, 0x083D, 0x083E, 0x083F, 0x0840, 0x0841, 0x0842, 0x0843, 0x0844, 0x0845,
  0x0846, 0x0847, 0x0848, 0x0849, 0x084A, 0x084B, 0x084C, 0x084D, 0x084E, 0x0863, 0x0864, 0x0865,
  0x0866, 0x0870, 0x0871, 0x0872, 0x0873, 0x0874, 0x0875, 0x0876, 0x0877, 0x0878, 0x0879, 0x0880,
  0x0881, 0x0882, 0x0883, 0x0884, 0x0885, 0x0886, 0x0887, 0x0888, 0x0889, 0x0890, 0x0891, 0x0892,
  0x0893, 0x0894, 0x0895, 0x0896, 0x0900, 0x0901, 0x0902, 0x0962, 0x0963, 0x0964, 0x0965, 0x0966,
  0x0967, 0x0969, 0x0993, 0x0995, 0x0A7E, 0x0A7F, 0x0C2F, 0x2000, 0x2001, 0x2002, 0x2003, 0x2004,
  0x2005, 0x2006, 0x2007, 0x2008, 0x2009, 0x200A, 0x200B, 0x200C, 0x200D, 0x200E, 0x200F, 0x2010,
  0x2011, 0x2012, 0x2013, 0x2014, 0x2015, 0x2016, 0x2017, 0x2018, 0x2019, 0x201A, 0x2020, 0x2021,
  0x2022, 0x2023, 0x2024, 0x2025, 0x2026, 0x2027, 0x2028, 0x2029, 0x202A, 0x202B, 0x202C, 0x202D,
  0x202E, 0x2030, 0x2031, 0x2032, 0x2033, 0x2034, 0x2035, 0x2036, 0x2037, 0x2038, 0x2039, 0x203A,
  0x203B, 0x203C, 0x203D, 0x203E, 0x203F, 0x2040, 0x2041, 0x2042, 0x2043, 0x2044, 0x2045, 0x2046,
  0x2047, 0x2048, 0x2049, 0x204A, 0x204B, 0x204C, 0x204D, 0x204E, 0x204F, 0x2050, 0x2051, 0x2052,
  0x2053, 0x2054, 0x2055, 0x2056, 0x2057, 0x2058, 0x2059, 0x205A, 0x205B, 0x205C, 0x205D, 0x205E,
  0x205F, 0x2060, 0x2061, 0x2065, 0x2066, 0x2067, 0x2068, 0x2069, 0x206E, 0x206F, 0x2070, 0x2071,
  0x2080, 0x2081, 0x2082, 0x2083, 0x2084, 0x2085, 0x2086, 0x2087, 0x2088, 0x2089, 0x2090, 0x2091,
  0x2092, 0x2093, 0x2094, 0x2095, 0x2096, 0x2097, 0x2098, 0x2099, 0x209A, 0x209B, 0x209C, 0x209D,
  0x209E, 0x20A0, 0x20A1, 0x20A2, 0x20A3, 0x20A4, 0x20A5, 0x20B9, 0x20BA, 0x20BB, 0x20BC, 0x20BD,
  0x20BE, 0x20BF, 0x20C0, 0x20C1, 0x20C2, 0x20C3, 0x20C4, 0x20C5, 0x20C6, 0x20C7, 0x20C8, 0x20CB,
  0x20CC, 0x20CD, 0x20CE, 0x20CF, 0x20D0, 0x20D1, 0x20D2, 0x20D3, 0x20D4, 0x20D5, 0x20D6, 0x20D7,
  0x20D8, 0x20D9, 0x20DA, 0x20DB, 0x20DC, 0x20DD, 0x20DE, 0x20DF, 0x20E0, 0x20E1, 0x20E6, 0x20E7,
  0x20EC, 0x20ED, 0x20EE, 0x20EF, 0x20F0, 0x20F1, 0x20F2, 0x20F3, 0x20F6, 0x20F7, 0x2100, 0x2101,
  0x2102, 0x2103, 0x2104, 0x2105, 0x2107, 0x2108, 0x210A, 0x210C, 0x210D, 0x2110, 0x2111, 0x2112,
  0x2118, 0x212A, 0x212D, 0x2135, 0x2136, 0x2137, 0x2138, 0x2139, 0x213A, 0x213B, 0x2140, 0x2141,
  0x2142, 0x2143, 0x2144, 0x2145, 0x2147, 0x2149, 0x2150, 0x2151, 0x2153, 0x2154, 0x2159, 0x215B,
  0x2160, 0x216C, 0x216E, 0x216F, 0x2172, 0x2173, 0x2174, 0x2175, 0x2177, 0x2178, 0x2179, 0x217B,
  0x217C, 0x217D, 0x217E, 0x217F, 0x2180, 0x2181, 0x2182, 0x2183, 0x2184, 0x2185, 0x2186, 0x2187,
  0x2188, 0x2189, 0x2190, 0x2191, 0x2192, 0x2193, 0x2194, 0x2195, 0x2196, 0x2197, 0x2198, 0x2199,
  0x219A, 0x219B, 0x219C, 0x219D, 0x219E, 0x219F, 0x2200, 0x2201, 0x2202, 0x2203, 0x2204, 0x2205,
  0x2206, 0x2209, 0x2211, 0x2212, 0x2213, 0x2214, 0x2219, 0x2222, 0x2225, 0x2226, 0x2227, 0x222A,
  0x222E, 0x222F, 0x2230, 0x2231, 0x2234, 0x2235, 0x2237, 0x2241, 0x2242, 0x2243, 0x2244, 0x2245,
  0x2246, 0x2247, 0x2248, 0x2249, 0x2250, 0x2251, 0x2252, 0x2253, 0x2254, 0x2255, 0x2256, 0x2257,
  0x2258, 0x2259, 0x2260, 0x2265, 0x2266, 0x2267, 0x2268, 0x226A, 0x2271, 0x2273, 0x2274, 0x2280,
  0x2283, 0x2284, 0x2287, 0x2288, 0x2289, 0x228C, 0x228F, 0x2290, 0x2291, 0x229A, 0x229C, 0x2300,
  0x2301, 0x2302, 0x2303, 0x2304, 0x2305, 0x2306, 0x2307, 0x2308, 0x2309, 0x2310, 0x2311, 0x2312,
  0x2313, 0x2314, 0x2315, 0x2316, 0x2317, 0x2318, 0x2319, 0x2320, 0x2321, 0x2322, 0x2323, 0x2324,
  0x2325, 0x2326, 0x2327, 0x2328, 0x2329, 0x2330, 0x2331, 0x2332, 0x2333, 0x2334, 0x2335, 0x2336,
  0x2337, 0x2338, 0x2339, 0x2340, 0x2341, 0x2342, 0x2343, 0x2344, 0x2345, 0x2346, 0x2347, 0x2425,
  0x2426, 0x2427, 0x242F, 0x2430, 0x2431, 0x2432, 0x2433, 0x2435, 0x2437, 0x2452, 0x2453, 0x2454,
  0x2455, 0x2456, 0x2457, 0x2458, 0x2459, 0x245A, 0x245B, 0x245C, 0x245E, 0x245F, 0x2461, 0x2462,
  0x2463, 0x2478, 0x2479, 0x247A, 0x247B, 0x247C, 0x247D, 0x247E, 0x247F, 0x2500, 0x2501, 0x250A,
  0x250B, 0x250C, 0x250E, 0x250F, 0x252E, 0x252F, 0x253A, 0x253C, 0x253D, 0x253E, 0x253F, 0x2540,
  0x2542, 0x2543, 0x254A, 0x254B, 0x254C, 0x2556, 0x2558, 0x255D, 0x255E, 0x2560, 0x2563, 0x2564,
  0x2566, 0x2586, 0x2588, 0x2589, 0x2590, 0x2600, 0x2601, 0x2602, 0x2603, 0x2604, 0x2605, 0x2606,
  0x2607, 0x2609, 0x260A, 0x260B, 0x260D, 0x261A, 0x261B, 0x261C, 0x261D, 0x2626, 0x2627, 0x2628,
  0x2630, 0x2631, 0x2632, 0x2633, 0x2634, 0x2669, 0x2671, 0x2684, 0x2685, 0x2686, 0x2700, 0x2701,
  0x2703, 0x2704, 0x2705, 0x2706, 0x2707, 0x2708, 0x2709, 0x2714, 0x2715, 0x2716, 0x2717, 0x2718,
  0x2719, 0x2720, 0x2721, 0x2722, 0x2723, 0x2724, 0x2725, 0x2726, 0x2727, 0x2728, 0x2729, 0x2730,
  0x2731, 0x2732, 0x2733, 0x2734, 0x2735, 0x2737, 0x2738, 0x2739, 0x2740, 0x2741, 0x2743, 0x2744,
  0x2745, 0x2748, 0x2749, 0x2750, 0x2751, 0x2752, 0x2769, 0x2770, 0x2800, 0x2801, 0x2802, 0x2803,
  0x2804, 0x2808, 0x2809, 0x2811, 0x2812, 0x2813, 0x2814, 0x2815, 0x2816, 0x2817, 0x2818, 0x281A,
  0x281B, 0x281C, 0x281D, 0x281F, 0x2820, 0x2821, 0x2822, 0x2823, 0x2824, 0x2825, 0x2826, 0x2827,
  0x2828, 0x2829, 0x282A, 0x282B, 0x282C, 0x282D, 0x282E, 0x282F, 0x2830, 0x2A02, 0x2A03, 0x2A04,
  0x2A05, 0x2BAC, 0x3400, 0x3401, 0x3402, 0x3403, 0x3404, 0x3405, 0x3406, 0x3407, 0x3408, 0x3409,
  0x3410, 0x3411, 0x3412, 0x3413, 0x3414, 0x3415, 0x3416, 0x3417, 0x3418, 0x3419, 0x3420, 0x3421,
  0x3422, 0x3423, 0x3424, 0x3425, 0x3426, 0x3427, 0x3428, 0x3429, 0x3430, 0x3431, 0x3432, 0x3433,
  0x3434, 0x3435, 0x3436, 0x3437, 0x3438, 0x3439, 0x3440, 0x3441, 0x3442, 0x3443, 0x3444, 0x3445,
  0x3446, 0x3447, 0x3448, 0x3449, 0x3450, 0x3451, 0x3452, 0x3453, 0x3454, 0x3455, 0x3456, 0x3457,
  0x3458, 0x3459, 0x3460, 0x3461, 0x3462, 0x3463, 0x3464, 0x3465, 0x3466, 0x3467, 0x3468, 0x3469,
  0x3470, 0x3471, 0x3472, 0x3473, 0x3474, 0x3475, 0x3476, 0x3477, 0x3478, 0x3479, 0x3480, 0x3481,
  0x3482, 0x3483, 0x3484, 0x3485, 0x3486, 0x3487, 0x3488, 0x3489, 0x3490, 0x3491, 0x3492, 0x3493,
  0x3494, 0x3495, 0x3496, 0x3497,
};
static const char *const DTC_DB_TEXT[] = {
  "Fuel Volume Regulator Control Circuit/Open",  // P0001
  "Fuel Volume Regulator Control Circuit Range/Performance",  // P0002
  "Fuel Volume Regulator Control Circuit Low",  // P0003
  "Fuel Volume Regulator Control Circuit High",  // P0004
  "Fuel Shutoff Valve A Control Circuit/Open",  // P0005
  "Fuel Shutoff Valve A Control Circuit Low",  // P0006
  "Fuel Shutoff Valve A Control Circuit High",  // P0007
  "Engine Positions System Performance Bank 1",  // P0008
  "Engine Position System Performance Bank 2",  // P0009
  "ACamshaft Position Slow Response Bank 1",  // P000A
  "BCamshaft Position Slow Response Bank 1",  // P000B
  "ACamshaft Position Slow Response Bank 2",  // P000C
  "BCamshaft Position Slow Response Bank 2",  // P000D
  "Fuel Volume Regulator Control Exceeded Learning Limit",  // P000E
  "Fuel System Over Pressure Relief Valve Activated",  // P000F
  "ACamshaft Position Actuator Circuit (Bank 1)",  // P0010
  "ACamshaft Position - Timing Over-Advanced or System Performance (Bank 1)",  // P0011
  "ACamshaft Position - Timing Over-Retarded (Bank 1)",  // P0012
  "BCamshaft Position - Actuator Circuit (Bank 1)",  // P0013
  "BCamshaft Position - Timing Over-Advanced or System Performance (Bank 1)",  // P0014
  "BCamshaft Position -Timing Over-Retarded (Bank 1)",  // P0015
  "Crankshaft Position - Camshaft Position Correlation (Bank 1 Sensor A)",  // P0016
  "Crankshaft Position - Camshaft Position Correlation (Bank 1 Sensor B)",  // P0017
  "Crankshaft Position - Camshaft Position Correlation (Bank 2 Sensor A)",  // P0018
  "Crankshaft Position - Camshaft Position Correlation (Bank 2 Sensor B)",  // P0019
  "ACamshaft Profile Control Circuit/Open Bank 1",  // P001A
  "ACamshaft Profile Control Circuit Low Bank 1",  // P001B
  "ACamshaft Profile Control Circuit High Bank 1",  // P001C
  "ACamshaft Profile Control Circuit/Open Bank 2",  // P001D
  "ACamshaft Profile Control Circuit Low Bank 2",  // P001E
  "ACamshaft Profile Control Circuit High Bank 2",  // P001F
  "ACamshaft Position Actuator Circuit (Bank 2)",  // P0020
  "ACamshaft Position - Timing Over-Advanced or System Performance (Bank 2)",  // P0021
  "ACamshaft Position - Timing Over-Retarded (Bank 2)",  // P0022
  "BCamshaft Position - Actuator Circuit (Bank 2)",  // P0023
  "BCamshaft Position - Timing Over-Advanced or System Performance (Bank 2)",  // P0024
  "BCamshaft Position - Timing Over-Retarded (Bank 2)",  // P0025
  "Intake Valve Control Solenoid Circuit Range/Performance Bank 1",  // P0026
  "Exhaust Valve Control solenoid Circuit Range/Performance Bank 1",  // P0027
  "Intake valve Control Solenoid Circuit Range/Performance Bank 2",  // P0028
  "Exhaust Valve Control Solenoid Circuit Range/Performance Bank 2",  // P0029
  "BCamshaft Profile Control Circuit/Open Bank 1",  // P002A
  "BCamshaft Profile Control Circuit Low Bank 1",  // P002B
  "BCamshaft Profile Control Circuit High Bank 1",  // P002C
  "BCamshaft Profile Control Circuit/Open Bank 2",  // P002D
  "BCamshaft Profile Control Circuit Low Bank 2",  // P002E
  "BCamshaft Profile Control Circuit High Bank 2",  // P002F
  "HO2S Heater Control Circuit (Bank 1 Sensor 1)",  // P0030
  "HO2S Heater Control Circuit Low (Bank 1 Sensor 1)",  // P0031
  "HO2S Heater Control Circuit High (Bank 1 Sensor 1)",  // P0032
  "Turbo Charger Bypass Valve Control Circuit",  // P0033
  "Turbo Charger Bypass Valve Control Circuit Low",  // P0034
  "Turbo Charger Bypass Valve Control Circuit High",  // P0035
  "HO2S Heater Control Circuit (Bank 1 Sensor 2)",  // P0036
  "HO2S Heater Control Circuit Low (Bank 1 Sensor 2)",  // P0037
  "HO2S Heater Control Circuit High (Bank 1 Sensor 2)",  // P0038
  "Turbo/Super Charger Bypass Valve Control Circuit Range/Performance",  // P0039
  "Turbocharger/Supercharger Boost Control A Position Exceeded Learning Limit",  // P003A
  "Turbocharger/Supercharger Boost Control B Position Exceeded Learning Limit",  // P003B
  "ACamshaft Profile Control Performance/Stuck Off Bank 1",  // P003C
  "ACamshaft Profile Control Stuck On Bank 1",  // P003D
  "ACamshaft Profile Control Performance/Stuck Off Bank 2",  // P003E
  "ACamshaft Profile Control Stuck On Bank 2",  // P003F
  "Upstream Oxygen Sensors Swapped From Bank To Bank",  // P0040
  "Downstream Oxygen Sensors Swapped From Bank To Bank",  // P0041
  "HO2S Heater Control Circuit (Bank 1 Sensor 3)",  // P0042
  "HO2S Heater Control Circuit Low (Bank 1 Sensor 3)",  // P0043
  "HO2S Heater Control Circuit High (Bank 1 Sensor 3)",  // P0044
  "Turbocharger/Supercharger Boost Control A Circuit/Open",  // P0045
  "Turbocharger/Supercharger Boost Control A Circuit Range/Performance",  // P0046
  "Turbocharger/Supercharger Boost Control A Circuit Low",  // P0047
  "Turbocharger/Supercharger Boost Control A Circuit High",  // P0048
  "Turbocharger/Supercharger Turbine Overspeed",  // P0049
  "Turbocharger/Supercharger Boost Control B Circuit/Open",  // P004A
  "Turbocharger/Supercharger Boost Control B Circuit Range/Performance",  // P004B
  "Turbocharger/Supercharger Boost Control B Circuit Low",  // P004C
  "Turbocharger/Supercharger Boost Control B Circuit High",  // P004D
  "Turbocharger/Supercharger Boost Control A Circuit Intermittent/Erratic",  // P004E
  "Turbocharger/Supercharger Boost Control B Circuit Intermittent/Erratic",  // P004F
  "HO2S Heater Control Circuit (Bank 2 Sensor 1)",  // P0050
  "HO2S Heater Control Circuit Low (Bank 2 Sensor 1)",  // P0051
  "HO2S Heater Control Circuit High (Bank 2 Sensor 1)",  // P0052
  "HO2S Heater Resistance (Bank 1, Sensor 1)",  // P0053
  "HO2S Heater Resistance (Bank 1, Sensor 2)",  // P0054
  "HO2S Heater Resistance (Bank 1, Sensor 3)",  // P0055
  "HO2S Heater Control Circuit (Bank 2 Sensor 2)",  // P0056
  "HO2S Heater Control Circuit Low (Bank 2 Sensor 2)",  // P0057
  "HO2S Heater Control Circuit High (Bank 2 Sensor 2)",  // P0058
  "HO2S Heater Resistance (Bank 2, Sensor 1)",  // P0059
  "BCamshaft Profile Control Performance/Stuck Off Bank 1",  // P005A
  "BCamshaft Profile Control Stuck On Bank 1",  // P005B
  "BCamshaft Profile Control Performance/Stuck Off Bank 2",  // P005C
  "BCamshaft Profile Control Stuck On Bank 2",  // P005D
  "Turbocharger/Supercharger Boost Control B Supply Voltage Circuit Low",  // P005E
  "Turbocharger/Supercharger Boost Control B Supply Voltage Circuit High",  // P005F
  "HO2S Heater Resistance (Bank 2, Sensor 2)",  // P0060
  "HO2S Heater Resistance (Bank 2, Sensor 3)",  // P0061
  "HO2S Heater Control Circuit (Bank 2 Sensor 3)",  // P0062
  "HO2S Heater Control Circuit Low (Bank 2 Sensor 3)",  // P0063
  "HO2S Heater Control Circuit High (Bank 2 Sensor 3)",  // P0064
  "Air Assisted Injector Control Range/Performance",  // P0065
  "Air Assisted Injector Control Circuit or Circuit Low",  // P0066
  "Air Assisted Injector Control Circuit High",  // P0067
  "MAP/MAF - Throttle Position Correlation",  // P0068
  "Manifold Absolute Pressure - Barometric Pressure Correlation",  // P0069
  "MAP - Mass or Volume Air Flow Correlation Bank 1",  // P006A
  "MAP - Exhaust Pressure Correlation",  // P006B
  "MAP - Turbocharger/Supercharger Inlet Pressure Correlation",  // P006C
  "Barometric Pressure - Turbocharger/Supercharger Inlet Pressure Correlation",  // P006D
  "Turbocharger/Supercharger Boost Control A Supply Voltage Circuit Low",  // P006E
  "Turbocharger/Supercharger Boost Control A Supply Voltage Circuit High",  // P006F
  "Ambient Air Temperature Sensor Circuit",  // P0070
  "Ambient Air Temperature Sensor Range/Performance",  // P0071
  "Ambient Air Temperature Sensor Circuit Low Input",  // P0072
  "Ambient Air Temperature Sensor Circuit High Input",  // P0073
  "Ambient Air Temperature Sensor Circuit Intermittent",  // P0074
  "Intake Valve Control Solenoid Circuit (Bank 1)",  // P0075
  "Intake Valve Control Solenoid Circuit Low (Bank 1)",  // P0076
  "Intake Valve Control Solenoid Circuit High (Bank 1)",  // P0077
  "Exhaust Valve Control Solenoid Circuit (Bank 1)",  // P0078
  "Exhaust Valve Control Solenoid Circuit Low (Bank 1)",  // P0079
  "Charge Air Cooler Temperature Sensor Circuit Bank 1",  // P007A
  "Charge Air Cooler Temperature Sensor Circuit Range/Performance Bank 1",  // P007B
  "Charge Air Cooler Temperature Sensor Circuit Low Bank 1",  // P007C
  "Charge Air Cooler Temperature Sensor Circuit High Bank 1",  // P007D
  "Charge Air Cooler Temperature Sensor Circuit Intermittent/Erratic Bank 1",  // P007E
  "Charge Air Cooler Temperature Sensor Bank1/Bank2 Correlation",  // P007F
  "Exhaust Valve Control Solenoid Circuit High (Bank 1)",  // P0080
  "Intake valve Control Solenoid Circuit (Bank 2)",  // P0081
  "Intake Valve Control Solenoid Circuit Low (Bank 2)",  // P0082
  "Intake Valve Control Solenoid Circuit High (Bank 2)",  // P0083
  "Exhaust Valve Control Solenoid Circuit (Bank 2)",  // P0084
  "Exhaust Valve Control Solenoid Circuit Low (Bank 2)",  // P0085
  "Exhaust Valve Control Solenoid Circuit High (Bank 2)",  // P0086
  "Fuel Rail/System Pressure - Too Low",  // P0087
  "Fuel Rail/System Pressure - Too High",  // P0088
  "Fuel Pressure Regulator 1 Performance",  // P0089
  "Low Pressure Fuel System Pressure - Too Low",  // P008A
  "Low Pressure Fuel System Pressure - Too High",  // P008B
  "Fuel Cooler Pump Control Circuit Open",  // P008C
  "Fuel Cooler Pump Control Circuit Low",  // P008D
  "Fuel Cooler Pump Control Circuit High",  // P008E
  "Engine Coolant Temperature/Fuel Temperature Correlation",  // P008F
  "Fuel Pressure Regulator 1 Control Circuit",  // P0090
  "Fuel Pressure Regulator 1 Control Circuit Low",  // P0091
  "Fuel Pressure Regulator 1 Control Circuit High",  // P0092
  "Fuel System Leak Detected - Large Leak",  // P0093
  "Fuel System Leak Detected - Small Leak",  // P0094
  "Intake Air Temperature Sensor 2 Circuit Bank 1",  // P0095
  "Intake Air Temperature Sensor 2 Circuit Range/Performance Bank 1",  // P0096
  "Intake Air Temperature Sensor 2 Circuit Low Bank 1",  // P0097
  "Intake Air Temperature Sensor 2 Circuit High Bank 1",  // P0098
  "Intake Air Temperature Sensor 2 Circuit Intermittent/Erratic Bank 1",  // P0099
  "Intake Air Temperature/Ambient Air Temperature Correlation",  // P009A
  "Fuel Pressure Relief Control Circuit/Open",  // P009B
  "Fuel Pressure Relief Control Circuit Low",  // P009C
  "Fuel Pressure Relief Control Circuit High",  // P009D
  "Fuel Pressure Relief Control Performance/Stuck Off",  // P009E
  "Fuel Pressure Relief Control Stuck On",  // P009F
  "Charge Air Cooler Temperature Sensor Circuit Bank 2",  // P00A0
  "Charge Air Cooler Temperature Sensor Circuit Range/Performance Bank 2",  // P00A1
  "Charge Air Cooler Temperature Sensor Circuit Low Bank 2",  // P00A2
  "Charge Air Cooler Temperature Sensor Circuit High Bank 2",  // P00A3
  "Charge Air Cooler Temperature Sensor Circuit Intermittent/Erratic Bank 2",  // P00A4
  "Intake Air Temperature Sensor 2 Circuit Bank 2",  // P00A5
  "Intake Air Temperature Sensor 2 Circuit Range/Performance Bank 2",  // P00A6
  "Intake Air Temperature Sensor 2 Circuit Low Bank 2",  // P00A7
  "Intake Air Temperature Sensor 2 Circuit High Bank 2",  // P00A8
  "Intake Air Temperature Sensor 2 Circuit Intermittent/Erratic Bank 2",  // P00A9
  "Intake Air Temperature Sensor 1 Circuit Bank 2",  // P00AA
  "Intake Air Temperature Sensor 1 Circuit Range/Performance Bank 2",  // P00AB
  "Intake Air Temperature Sensor 1 Circuit Low Bank 2",  // P00AC
  "Intake Air Temperature Sensor 1 Circuit High Bank 2",  // P00AD
  "Intake Air Temperature Sensor 1 Circuit Intermittent/Erratic Bank 2",  // P00AE
  "Turbocharger/Supercharger Boost Control A Module Performance",  // P00AF
  "Turbocharger/Supercharger Boost Control B Module Performance",  // P00B0
  "Radiator Coolant Temperature Sensor Circuit",  // P00B1
  "Radiator Coolant Temperature Sensor Circuit Range/Performance",  // P00B2
  "Radiator Coolant Temperature Sensor Circuit Low",  // P00B3
  "Radiator Coolant Temperature Sensor Circuit High",  // P00B4
  "Radiator Coolant Temperature Sensor Circuit Intermittent/Erratic",  // P00B5
  "Radiator Coolant Temperature/Engine Coolant Temperature Correlation",  // P00B6
  "Engine Coolant Flow Low/Performance",  // P00B7
  "MAP - Mass or Volume Air Flow Correlation Bank 2",  // P00B8
  "Low Pressure Fuel System Pressure - Too Low, Low Ambient Temperature",  // P00B9
  "Low Fuel Pressure - Forced Limited Power",  // P00BA
  "Fuel Injector Insufficient Flow - Forced Limited Power",  // P00BB
  "Mass or Volume Air Flow A Circuit Range/Performance - Air Flow Too Low",  // P00BC
  "Mass or Volume Air Flow A Circuit Range/Performance - Air Flow Too High",  // P00BD
  "Mass or Volume Air Flow B Circuit Range/Performance - Air Flow Too Low",  // P00BE
  "Mass or Volume Air Flow B Circuit Range/Performance - Air Flow Too High",  // P00BF
  "Mass or Volume Air Flow A Circuit Malfunction",  // P0100
  "Mass or Volume Air Flow A Circuit Range/Performance Problem",  // P0101
  "Mass or Volume Air Flow A Circuit Low Input",  // P0102
  "Mass or Volume Air Flow A Circuit High Input",  // P0103
  "Mass or Volume Air Flow A Circuit Intermittent",  // P0104
  "Manifold Absolute Pressure/Barometric Pressure Circuit Malfunction",  // P0105
  "Manifold Absolute Pressure/Barometric Pressure Circuit Range/Performance Problem",  // P0106
  "Manifold Absolute Pressure/Barometric Pressure Circuit Low Input",  // P0107
  "Manifold Absolute Pressure/Barometric Pressure Circuit High Input",  // P0108
  "Manifold Absolute Pressure/Barometric Pressure Circuit Intermittent",  // P0109
  "Mass or Volume Air Flow B Circuit",  // P010A
  "Mass or Volume Air Flow B Circuit Range/Performance",  // P010B
  "Mass or Volume Air Flow B Circuit Low",  // P010C
  "Mass or Volume Air Flow B Circuit High",  // P010D
  "Mass or Volume Air Flow B Circuit Intermittent/Erratic",  // P010E
  "Mass or Volume Air Flow Sensor A/B Correlation",  // P010F
  "Intake Air Temperature Circuit Malfunction Bank 1",  // P0110
  "Intake Air Temperature Circuit Range/Performance Problem Bank 1",  // P0111
  "Intake Air Temperature Circuit Low Input Bank 1",  // P0112
  "Intake Air Temperature Circuit High Input Bank 1",  // P0113
  "Intake Air Temperature Circuit Intermittent Bank 1",  // P0114
  "Engine Coolant Temperature Sensor Circuit 1 Malfunction",  // P0115
  "Engine Coolant Temperature Sensor Circuit 1 Range/Performance Problem",  // P0116
  "Engine Coolant Temperature Sensor Circuit 1 Low Input",  // P0117
  "Engine Coolant Temperature Sensor Circuit 1 High Input",  // P0118
  "Engine Coolant Temperature Sensor Circuit 1 Intermittent",  // P0119
  "Engine Coolant Temperature Sensor 1/2 Correlation",  // P011A
  "Coolant Temperature/Intake Air Temperature Correlation",  // P011B
  "Charge Air Temperature/Intake Air Temperature Correlation Bank 1",  // P011C
  "Charge Air Temperature/Intake Air Temperature Correlation Bank 2",  // P011D
  "Throttle Position Sensor/Switch A Circuit Malfunction",  // P0120
  "Throttle Position Sensor/Switch A Circuit Range/Performance Problem",  // P0121
  "Throttle Position Sensor/Switch A Circuit Low Input",  // P0122
  "Throttle Position Sensor/Switch A Circuit High Input",  // P0123
  "Throttle Position Sensor/Switch A Circuit Intermittent",  // P0124
  "Insufficient Coolant Temperature for Closed Loop Fuel Control",  // P0125
  "Insufficient Coolant Temperature for Stable Operation",  // P0126
  "Intake Air Temperature Too High",  // P0127
  "Coolant Thermostat (Coolant Temperature Below Thermostat Regulating Temperature)",  // P0128
  "Barometric Pressure Too Low",  // P0129
  "Turbocharger/Supercharger Inlet Pressure Sensor Circuit (Downstream of throttle valve)",  // P012A
  "Turbocharger/Supercharger Inlet Pressure Sensor Circuit Range/Performance (Downstream of throttle valve)",  // P012B
  "Turbocharger/Supercharger Inlet Pressure Sensor Circuit Low (Downstream of throttle valve)",  // P012C
  "Turbocharger/Supercharger Inlet Pressure Sensor Circuit High (Downstream of throttle valve)",  // P012D
  "Turbocharger/Supercharger Inlet Pressure Sensor Circuit Intermittent/Erratic (Downstream of throttle valve)",  // P012E
  "02 Sensor Circuit Malfunction (Bank I Sensor 1)",  // P0130
  "02 Sensor Circuit Low Voltage (Bank I Sensor I)",  // P0131
  "02 Sensor Circuit High Voltage (Bank I Sensor 1)",  // P0132
  "02 Sensor Circuit Slow Response (Bank 1 Sensor 1)",  // P0133
  "02 Sensor Circuit No Activity Detected (Bank I Sensor 1)",  // P0134
  "02 Sensor Heater Circuit Malfunction (Bank 1 Sensor 1)",  // P0135
  "02 Sensor Circuit Malfunction (Bank I Sensor 2)",  // P0136
  "02 Sensor Circuit Low Voltage (Bank I Sensor 2)",  // P0137
  "02 Sensor Circuit High Voltage (Bank I Sensor 2)",  // P0138
  "02 Sensor Circuit Slow Response (Bank 1 Sensor 2)",  // P0139
  "O2 Sensor Slow Response - Rich to Lean (Bank 1 Sensor 2)",  // P013A
  "O2 Sensor Slow Response - Lean to Rich (Bank 1 Sensor 2)",  // P013B
  "O2 Sensor Slow Response - Rich to Lean (Bank 2 Sensor 2)",  // P013C
  "O2 Sensor Slow Response - Lean to Rich (Bank 2 Sensor 2)",  // P013D
  "O2 Sensor Delayed Response - Rich to Lean (Bank 1 Sensor 2)",  // P013E
  "O2 Sensor Delayed Response - Lean to Rich (Bank 1 Sensor 2)",  // P013F
  "02 Sensor Circuit No Activity Detected (Bank 1 Sensor 2)",  // P0140
  "02 Sensor Heater Circuit Malfunction (Bank 1 Sensor 2)",  // P0141
  "02 Sensor Circuit Malfunction (Bank 1 Sensor 3)",  // P0142
  "02 Sensor Circuit Low Voltage (Bank 1 Sensor 3)",  // P0143
  "02 Sensor Circuit High Voltage (Bank 1 Sensor 3)",  // P0144
  "02 Sensor Circuit Slow Response (Bank 1 Sensor 3)",  // P0145
  "02 Sensor Circuit No Activity Detected (Bank 1 Sensor 3)",  // P0146
  "02 Sensor Heater Circuit Malfunction (Bank 1 Sensor 3)",  // P0147
  "Fuel Delivery Error",  // P0148
  "Fuel Timing Error",  // P0149
  "O2 Sensor Delayed Response - Rich to Lean (Bank 2 Sensor 2)",  // P014A
  "O2 Sensor Delayed Response - Lean to Rich (Bank 2 Sensor 2)",  // P014B
  "O2 Sensor Slow Response - Rich to Lean (Bank 1 Sensor 1)",  // P014C
  "O2 Sensor Slow Response - Lean to Rich (Bank 1 Sensor 1)",  // P014D
  "O2 Sensor Slow Response - Rich to Lean (Bank 2 Sensor 1)",  // P014E
  "02 Sensor Circuit Malfunction (Bank 2 Sensor 1)",  // P0150
  "02 Sensor Circuit Low Voltage (Bank 2 Sensor 1)",  // P0151
  "02 Sensor Circuit High Voltage (Bank 2 Sensor 1)",  // P0152
  "02 Sensor Circuit Slow Response (Bank 2 Sensor 1)",  // P0153
  "02 Sensor Circuit No Activity Detected (Bank 2 Sensor 1)",  // P0154
  "02 Sensor Heater Circuit Malfunction (Bank 2 Sensor 1)",  // P0155
  "02 Sensor Circuit Malfunction (Bank 2 Sensor 2)",  // P0156
  "02 Sensor Circuit Low Voltage (Bank 2 Sensor 2)",  // P0157
  "02 Sensor Circuit High Voltage (Bank 2 Sensor 2)",  // P0158
  "02 Sensor Circuit Slow Response (Bank 2 Sensor 2)",  // P0159
  "O2 Sensor Delayed Response - Rich to Lean (Bank 1 Sensor 1)",  // P015A
  "O2 Sensor Delayed Response - Lean to Rich (Bank 1 Sensor 1)",  // P015B
  "O2 Sensor Delayed Response - Rich to Lean (Bank 2 Sensor 1)",  // P015C
  "O2 Sensor Delayed Response - Lean to Rich (Bank 2 Sensor 1)",  // P015D
  "02 Sensor Circuit No Activity Detected (Bank 2 Sensor 2)",  // P0160
  "02 Sensor Heater Circuit Malfunction (Bank 2 Sensor 2)",  // P0161
  "02 Sensor Circuit Malfunction (Bank 2 Sensor 3)",  // P0162
  "02 Sensor Circuit Low Voltage (Bank 2 Sensor 3)",  // P0163
  "02 Sensor Circuit High Voltage (Bank 2 Sensor 3)",  // P0164
  "02 Sensor Circuit Slow Response (Bank 2 Sensor 3)",  // P0165
  "02 Sensor Circuit No Activity Detected (Bank 2 Sensor 3)",  // P0166
  "02 Sensor Heater Circuit Malfunction (Bank 2 Sensor 3)",  // P0167
  "Temperature Too High",  // P0168
  "Incorrect Fuel Composition",  // P0169
  "Fuel Trim Malfunction (Bank 1)",  // P0170
  "System too Lean (Bank 1)",  // P0171
  "System too Rich (Bank 1)",  // P0172
  "Fuel Trim Malfunction (Bank 2)",  // P0173
  "System too Lean (Bank 2)",  // P0174
  "System too Rich (Bank 2)",  // P0175
  "Fuel Composition Sensor Circuit Malfunction",  // P0176
  "Fuel Composition Sensor Circuit Range/Performance",  // P0177
  "Fuel Composition Sensor Circuit Low Input",  // P0178
  "Fuel Composition Sensor Circuit High Input",  // P0179
  "Fuel Temperature Sensor A Circuit Malfunction",  // P0180
  "Fuel Temperature Sensor A Circuit Range/Performance",  // P0181
  "Fuel Temperature Sensor A Circuit Low Input",  // P0182
  "Fuel Temperature Sensor A Circuit High Input",  // P0183
  "Fuel Temperature Sensor A Circuit Intermittent",  // P0184
  "Fuel Temperature Sensor B Circuit Malfunction",  // P0185
  "Fuel Temperature Sensor B Circuit Range/Performance",  // P0186
  "Fuel Temperature Sensor B Circuit Low Input",  // P0187
  "Fuel Temperature Sensor B Circuit High Input",  // P0188
  "Fuel Temperature Sensor B Circuit Intermittent",  // P0189
  "Fuel Pressure Sensor B Circuit",  // P018A
  "Fuel Pressure Sensor B Circuit Range/Performance",  // P018B
  "Fuel Pressure Sensor B Circuit Low",  // P018C
  "Fuel Pressure Sensor B Circuit High",  // P018D
  "Fuel Pressure Sensor B Circuit Intermittent/Erratic",  // P018E
  "Fuel System Over Pressure Relief Valve Frequent Activation",  // P018F
  "Fuel Rail Pressure Sensor A Circuit",  // P0190
  "Fuel Rail Pressure Sensor A Circuit Range/Performance",  // P0191
  "Fuel Rail Pressure Sensor A Circuit Low Input",  // P0192
  "Fuel Rail Pressure Sensor A Circuit High Input",  // P0193
  "Fuel Rail Pressure Sensor A Circuit Intermittent",  // P0194
  "Engine Oil Temperature Sensor Malfunction",  // P0195
  "Engine Oil Temperature Sensor Range/Performance",  // P0196
  "Engine Oil Temperature Sensor Low",  // P0197
  "Engine Oil Temperature Sensor High",  // P0198
  "Engine Oil Temperature Sensor Intermittent",  // P0199
  "Injector Circuit Malfunction",  // P0200
  "Injector Circuit Malfunction - Cylinder 1",  // P0201
  "Injector Circuit Malfunction - Cylinder 2",  // P0202
  "Injector Circuit Malfunction - Cylinder 3",  // P0203
  "Injector Circuit Malfunction - Cylinder 4",  // P0204
  "Injector Circuit Malfunction - Cylinder 5",  // P0205
  "Injector Circuit Malfunction - Cylinder 6",  // P0206
  "Injector Circuit Malfunction - Cylinder 7",  // P0207
  "Injector Circuit Malfunction - Cylinder 8",  // P0208
  "Injector Circuit Malfunction - Cylinder 9",  // P0209
  "Cylinder 1 Injection Timing",  // P020A
  "Cylinder 2 Injection Timing",  // P020B
  "Cylinder 3 Injection Timing",  // P020C
  "Cylinder 4 Injection Timing",  // P020D
  "Cylinder 5 Injection Timing",  // P020E
  "Cylinder 6 Injection Timing",  // P020F
  "Injector Circuit Malfunction - Cylinder 10",  // P0210
  "Injector Circuit Malfunction - Cylinder 11",  // P0211
  "Injector Circuit Malfunction - Cylinder 12",  // P0212
  "Cold Start Injector 1 Malfunction",  // P0213
  "Cold Start Injector 2 Malfunction",  // P0214
  "Engine Shutoff Solenoid Malfunction",  // P0215
  "Injection Timing Control Circuit Malfunction",  // P0216
  "Engine Overtemp Condition",  // P0217
  "Transmission Over Temperature Condition",  // P0218
  "Engine Overspeed Condition",  // P0219
  "Cylinder 7 Injection Timing",  // P021A
  "Cylinder 8 Injection Timing",  // P021B
  "Cylinder 9 Injection Timing",  // P021C
  "Cylinder 10 Injection Timing",  // P021D
  "Cylinder 11 Injection Timing",  // P021E
  "Cylinder 12 Injection Timing",  // P021F
  "Throttle/Pedal Position Sensor/Switch B Circuit Malfunction",  // P0220
  "Throttle/Pedal Position Sensor/Switch B Circuit Range/Performance",  // P0221
  "Throttle/Pedal Position Sensor/Switch B Circuit Low Input",  // P0222
  "Throttle/Pedal Position Sensor/Switch B Circuit High Input",  // P0223
  "Throttle/Pedal Position Sensor/Switch B Circuit Intermittent",  // P0224
  "Throttle/Pedal Position Sensor/Switch C Circuit Malfunction",  // P0225
  "Throttle/Pedal Position Sensor/Switch C Circuit Range/Performance",  // P0226
  "Throttle/Pedal Position Sensor/Switch C Circuit Low Input",  // P0227
  "Throttle/Pedal Position Sensor/Switch C Circuit High Input",  // P0228
  "Throttle/Pedal Position Sensor/Switch C Circuit Intermittent",  // P0229
  "Charge Air Cooler Bypass Control A Circuit Open",  // P022A
  "Charge Air Cooler Bypass Control A Circuit Low",  // P022B
  "Charge Air Cooler Bypass Control A Circuit High",  // P022C
  "Charge Air Cooler Bypass Control B Circuit Open",  // P022D
  "Charge Air Cooler Bypass Control B Circuit Low",  // P022E
  "Charge Air Cooler Bypass Control B Circuit High",  // P022F
  "Fuel Pump Primary Circuit Malfunction",  // P0230
  "Fuel Pump Secondary Circuit Low",  // P0231
  "Fuel Pump Secondary Circuit High",  // P0232
  "Fuel Pump Secondary Circuit Intermittent",  // P0233
  "Engine Turbocharger/Supercharger Overboost Condition",  // P0234
  "Turbocharger Boost Sensor A Circuit Malfunction",  // P0235
  "Turbocharger Boost Sensor A Circuit Range/Performance",  // P0236
  "Turbocharger Boost Sensor A Circuit Low",  // P0237
  "Turbocharger Boost Sensor A Circuit High",  // P0238
  "Turbocharger Boost Sensor B Circuit Malfunction",  // P0239
  "Charge Air Cooler Coolant Pump Control Circuit Open",  // P023A
  "Charge Air Cooler Coolant Pump Control Circuit Low",  // P023B
  "Charge Air Cooler Coolant Pump Control Circuit High",  // P023C
  "Manifold Absolute Pressure - Turbocharger/Supercharger Boost Sensor A Correlation",  // P023D
  "Manifold Absolute Pressure - Turbocharger/Supercharger Boost Sensor B Correlation",  // P023E
  "Fuel Pump Secondary Circuit/Open",  // P023F
  "Turbocharger Boost Sensor B Circuit Range/Performance",  // P0240
  "Turbocharger Boost Sensor B Circuit Low",  // P0241
  "Turbocharger Boost Sensor B Circuit High",  // P0242
  "Turbocharger Wastegate Solenoid A Malfunction",  // P0243
  "Turbocharger Wastegate Solenoid A Range/Performance",  // P0244
  "Turbocharger Wastegate Solenoid A Low",  // P0245
  "Turbocharger Wastegate Solenoid A High",  // P0246
  "Turbocharger Wastegate Solenoid B Malfunction",  // P0247
  "Turbocharger Wastegate Solenoid B Range/Performance",  // P0248
  "Turbocharger Wastegate Solenoid B Low",  // P0249
  "Charge Air Cooler Bypass Control A Range/Performance",  // P024A
  "Charge Air Cooler Bypass Control A Stuck",  // P024B
  "Charge Air Cooler Bypass Position Sensor A Circuit",  // P024C
  "Charge Air Cooler Bypass Position Sensor A Circuit Range/Performance",  // P024D
  "Charge Air Cooler Bypass Position Sensor A Circuit Low",  // P024E
  "Charge Air Cooler Bypass Position Sensor A Circuit High",  // P024F
  "Turbocharger Wastegate Solenoid B High",  // P0250
  "Injection Pump Fuel Metering Control A Malfunction (Cam/Rotor/Injector)",  // P0251
  "Injection Pump Fuel Metering Control A Range/Performance (Cam/Rotor/Injector)",  // P0252
  "Injection Pump Fuel Metering Control A Low (Cam/Rotor/Injector)",  // P0253
  "Injection Pump Fuel Metering Control A High (Cam/Rotor/Injector)",  // P0254
  "Injection Pump Fuel Metering Control A Intermittent (Cam/Rotor/Injector)",  // P0255
  "Injection Pump Fuel Metering Control B Malfunction (Cam/Rotor/Injector)",  // P0256
  "Injection Pump Fuel Metering Control B Range/Performance Injector)",  // P0257
  "Injection Pump Fuel Metering Control B Low (Cam/Rotor/Injector)",  // P0258
  "Injection Pump Fuel Metering Control B High (Cam/Rotor/Injector)",  // P0259
  "Fuel Pump Module Control Circuit/Open",  // P025A
  "Fuel Pump Module Control Circuit Range/Performance",  // P025B
  "Fuel Pump Module Control Circuit Low",  // P025C
  "Fuel Pump Module Control Circuit High",  // P025D
  "Injection Pump Fuel Metering Control B Intermittent (Cam/Rotor/Injector)",  // P0260
  "Cylinder 1 Injector Circuit Low",  // P0261
  "Cylinder 1 Injector Circuit High",  // P0262
  "Cylinder 1 Contribution/Balance Fault",  // P0263
  "Cylinder 2 Injector Circuit Low",  // P0264
  "Cylinder 2 Injector Circuit High",  // P0265
  "Cylinder 2 Contribution/Balance Fault",  // P0266
  "Cylinder 3 Injector Circuit Low",  // P0267
  "Cylinder 3 Injector Circuit High",  // P0268
  "Cylinder 3 Contribution/Balance Fault",  // P0269
  "Cylinder 4 Injector Circuit Low",  // P0270
  "Cylinder 4 Injector Circuit High",  // P0271
  "Cylinder 4 Contribution/Balance Fault",  // P0272
  "Cylinder 5 Injector Circuit Low",  // P0273
  "Cylinder 5 Injector Circuit High",  // P0274
  "Cylinder 5 Contribution/Balance Fault",  // P0275
  "Cylinder 6 Injector Circuit Low",  // P0276
  "Cylinder 6 Injector Circuit High",  // P0277
  "Cylinder 6 Contribution/Balance Fault",  // P0278
  "Cylinder 7 Injector Circuit Low",  // P0279
  "Cylinder 7 Injector Circuit High",  // P0280
  "Cylinder 7 Contribution/Balance Fault",  // P0281
  "Cylinder 8 Injector Circuit Low",  // P0282
  "Cylinder 8 Injector Circuit High",  // P0283
  "Cylinder 8 Contribution/Balance Fault",  // P0284
  "Cylinder 9 Injector Circuit Low",  // P0285
  "Cylinder 9 Injector Circuit High",  // P0286
  "Cylinder 9 Contribution/Balance Fault",  // P0287
  "Cylinder 10 Injector Circuit Low",  // P0288
  "Cylinder 10 Injector Circuit High",  // P0289
  "Cylinder 10 Contribution/Balance Fault",  // P0290
  "Cylinder 11 Injector Circuit Low",  // P0291
  "Cylinder 11 Injector Circuit High",  // P0292
  "Cylinder 11 Contribution/Balance Fault",  // P0293
  "Cylinder 12 Injector Circuit Low",  // P0294
  "Cylinder 12 Injector Circuit High",  // P0295
  "Cylinder 12 Contribution/Range Fault",  // P0296
  "Vehicle Overspeed Condition",  // P0297
  "Engine Oil Over Temperature Condition",  // P0298
  "Turbocharger/Supercharger A Underboost Condition",  // P0299
  "Cylinder 1 - Fuel Trim at Max Limit",  // P029A
  "Cylinder 1 - Fuel Trim at Min Limit",  // P029B
  "Cylinder 1 - Injector Restricted",  // P029C
  "Cylinder 1 - Injector Leaking",  // P029D
  "Cylinder 2 - Fuel Trim at Max Limit",  // P029E
  "Cylinder 2 - Fuel Trim at Min Limit",  // P029F
  "Cylinder 2 - Injector Restricted",  // P02A0
  "Cylinder 2 - Injector Leaking",  // P02A1
  "Cylinder 3 - Fuel Trim at Max Limit",  // P02A2
  "Cylinder 3 - Fuel Trim at Min Limit",  // P02A3
  "Cylinder 3 - Injector Restricted",  // P02A4
  "Cylinder 3 - Injector Leaking",  // P02A5
  "Cylinder 4 - Fuel Trim at Max Limit",  // P02A6
  "Cylinder 4 - Fuel Trim at Min Limit",  // P02A7
  "Cylinder 4 - Injector Restricted",  // P02A8
  "Cylinder 4 - Injector Leaking",  // P02A9
  "Cylinder 5 - Fuel Trim at Max Limit",  // P02AA
  "Cylinder 5 - Fuel Trim at Min Limit",  // P02AB
  "Cylinder 5 - Injector Restricted",  // P02AC
  "Cylinder 5 - Injector Leaking",  // P02AD
  "Cylinder 6 - Fuel Trim at Max Limit",  // P02AE
  "Cylinder 6 - Fuel Trim at Min Limit",  // P02AF
  "Cylinder 6 - Injector Restricted",  // P02B0
  "Cylinder 6 - Injector Leaking",  // P02B1
  "Cylinder 7 - Fuel Trim at Max Limit",  // P02B2
  "Cylinder 7 - Fuel Trim at Min Limit",  // P02B3
  "Cylinder 7 - Injector Restricted",  // P02B4
  "Cylinder 7 - Injector Leaking",  // P02B5
  "Cylinder 8 - Fuel Trim at Max Limit",  // P02B6
  "Cylinder 8 - Fuel Trim at Min Limit",  // P02B7
  "Cylinder 8 - Injector Restricted",  // P02B8
  "Cylinder 8 - Injector Leaking",  // P02B9
  "Cylinder 9 - Fuel Trim at Max Limit",  // P02BA
  "Cylinder 9 - Fuel Trim at Min Limit",  // P02BB
  "Cylinder 9 - Injector Restricted",  // P02BC
  "Cylinder 9 - Injector Leaking",  // P02BD
  "Cylinder 10 - Fuel Trim at Max Limit",  // P02BE
  "Cylinder 10 - Fuel Trim at Min Limit",  // P02BF
  "Cylinder 10 - Injector Restricted",  // P02C0
  "Cylinder 10 - Injector Leaking",  // P02C1
  "Cylinder 11 - Fuel Trim at Max Limit",  // P02C2
  "Cylinder 11 - Fuel Trim at Min Limit",  // P02C3
  "Cylinder 11 - Injector Restricted",  // P02C4
  "Cylinder 11 - Injector Leaking",  // P02C5
  "Cylinder 12 - Fuel Trim at Max Limit",  // P02C6
  "Cylinder 12 - Fuel Trim at Min Limit",  // P02C7
  "Cylinder 12 - Injector Restricted",  // P02C8
  "Cylinder 12 - Injector Leaking",  // P02C9
  "Turbocharger/Supercharger B Overboost Condition",  // P02CA
  "Turbocharger/Supercharger B Underboost Condition",  // P02CB
  "Cylinder 1 Fuel Injector Offset Learning At Min Limit",  // P02CC
  "Cylinder 1 Fuel Injector Offset Learning At Max Limit",  // P02CD
  "Cylinder 2 Fuel Injector Offset Learning At Min Limit",  // P02CE
  "Cylinder 2 Fuel Injector Offset Learning At Max Limit",  // P02CF
  "Cylinder 3 Fuel Injector Offset Learning At Min Limit",  // P02D0
  "Cylinder 3 Fuel Injector Offset Learning At Max Limit",  // P02D1
  "Cylinder 4 Fuel Injector Offset Learning At Min Limit",  // P02D2
  "Cylinder 4 Fuel Injector Offset Learning At Max Limit",  // P02D3
  "Cylinder 5 Fuel Injector Offset Learning At Min Limit",  // P02D4
  "Cylinder 5 Fuel Injector Offset Learning At Max Limit",  // P02D5
  "Cylinder 6 Fuel Injector Offset Learning At Min Limit",  // P02D6
  "Cylinder 6 Fuel Injector Offset Learning At Max Limit",  // P02D7
  "Cylinder 7 Fuel Injector Offset Learning At Min Limit",  // P02D8
  "Cylinder 7 Fuel Injector Offset Learning At Max Limit",  // P02D9
  "Cylinder 8 Fuel Injector Offset Learning At Min Limit",  // P02DA
  "Cylinder 8 Fuel Injector Offset Learning At Max Limit",  // P02DB
  "Cylinder 9 Fuel Injector Offset Learning At Min Limit",  // P02DC
  "Cylinder 9 Fuel Injector Offset Learning At Max Limit",  // P02DD
  "Cylinder 10 Fuel Injector Offset Learning At Min Limit",  // P02DE
  "Cylinder 10 Fuel Injector Offset Learning At Max Limit",  // P02DF
  "Diesel Intake Air Flow Control Circuit/Open",  // P02E0
  "Diesel Intake Air Flow Control Performance",  // P02E1
  "Diesel Intake Air Flow Control Circuit Low",  // P02E2
  "Diesel Intake Air Flow Control Circuit High",  // P02E3
  "Diesel Intake Air Flow Control Stuck Open",  // P02E4
  "Diesel Intake Air Flow Control Stuck Closed",  // P02E5
  "Diesel Intake Air Flow Position Sensor Circuit",  // P02E6
  "Diesel Intake Air Flow Position Sensor Circuit Range/Performance",  // P02E7
  "Diesel Intake Air Flow Position Sensor Circuit Low",  // P02E8
  "Diesel Intake Air Flow Position Sensor Circuit High",  // P02E9
  "Diesel Intake Air Flow Position Sensor Circuit Intermittent/Erratic",  // P02EA
  "Diesel Intake Air Flow Control Motor Current Range/Performance",  // P02EB
  "Diesel Intake Air Flow Control System - High Air Flow Detected",  // P02EC
  "Diesel Intake Air Flow Control System - Low Air Flow Detected",  // P02ED
  "Cylinder 1 Injector Circuit Range/Performance",  // P02EE
  "Cylinder 2 Injector Circuit Range/Performance",  // P02EF
  "Cylinder 3 Injector Circuit Range/Performance",  // P02F0
  "Cylinder 4 Injector Circuit Range/Performance",  // P02F1
  "Cylinder 5 Injector Circuit Range/Performance",  // P02F2
  "Cylinder 6 Injector Circuit Range/Performance",  // P02F3
  "Cylinder 7 Injector Circuit Range/Performance",  // P02F4
  "Cylinder 8 Injector Circuit Range/Performance",  // P02F5
  "Cylinder 9 Injector Circuit Range/Performance",  // P02F6
  "Cylinder 10 Injector Circuit Range/Performance",  // P02F7
  "Cylinder 11 Injector Circuit Range/Performance",  // P02F8
  "Cylinder 12 Injector Circuit Range/Performance",  // P02F9
  "Diesel Intake Air Flow Position Sensor Minimum/Maximum Stop Performance",  // P02FA
  "Random/Multiple Cylinder Misfire Detected",  // P0300
  "Cylinder 1 Misfire Detected",  // P0301
  "Cylinder 2 Misfire Detected",  // P0302
  "Cylinder 3 Misfire Detected",  // P0303
  "Cylinder 4 Misfire Detected",  // P0304
  "Cylinder 5 Misfire Detected",  // P0305
  "Cylinder 6 Misfire Detected",  // P0306
  "Cylinder 7 Misfire Detected",  // P0307
  "Cylinder 8 Misfire Detected",  // P0308
  "Cylinder 9 Misfire Detected",  // P0309
  "Cylinder 10 Misfire Detected",  // P0310
  "Cylinder 11 Misfire Detected",  // P0311
  "Cylinder 12 Misfire Detected",  // P0312
  "Misfire Detected with Low Fuel",  // P0313
  "Single Cylinder Misfire (Cylinder not Specified)",  // P0314
  "Crankshaft Position System Variation Not Learned",  // P0315
  "Misfire Detected On Startup (First 1000 Revolutions)",  // P0316
  "Rough Road Hardware Not Present",  // P0317
  "Rough Road Sensor A Signal Circuit",  // P0318
  "Rough Road Sensor B Signal Circuit",  // P0319
  "Ignition/Distributor Engine Speed Input Circuit Malfunction",  // P0320
  "Ignition/Distributor Engine Speed Input Circuit Range/Performance",  // P0321
  "Ignition/Distributor Engine Speed Input Circuit No Signal",  // P0322
  "Ignition/Distributor Engine Speed Input Circuit Intermittent",  // P0323
  "Knock Control System Error",  // P0324
  "Knock Sensor 1 Circuit Malfunction (Bank 1 or Single Sensor)",  // P0325
  "Knock Sensor 1 Circuit Range/Performance (Bank 1 or Single Sensor)",  // P0326
  "Knock Sensor 1 Circuit Low Input (Bank 1 or Single Sensor)",  // P0327
  "Knock Sensor 1 Circuit High Input (Bank 1 or Single Sensor)",  // P0328
  "Knock Sensor 1 Circuit Intermittent (Bank 1 or Single Sensor)",  // P0329
  "Sensor 3 Circuit Bank 1",  // P032A
  "Sensor 3 Circuit Range/Performance Bank 1",  // P032B
  "Sensor 3 Circuit Low Bank 1",  // P032C
  "Sensor 3 Circuit Intermittent Bank 1",  // P032E
  "Knock Sensor 2 Circuit Malfunction (Bank 2)",  // P0330
  "Knock Sensor 2 Circuit Range/Performance (Bank 2)",  // P0331
  "Knock Sensor 2 Circuit Low Input (Bank 2)",  // P0332
  "Knock Sensor 2 Circuit High Input (Bank 2)",  // P0333
  "Knock Sensor 2 Circuit Intermittent (Bank 2)",  // P0334
  "Crankshaft Position Sensor A Circuit Malfunction",  // P0335
  "Crankshaft Position Sensor A Circuit Range/Performance",  // P0336
  "Crankshaft Position Sensor A Circuit Low Input",  // P0337
  "Crankshaft Position Sensor A Circuit High Input",  // P0338
  "Crankshaft Position Sensor A Circuit Intermittent",  // P0339
  "Sensor 4 Circuit (Bank 2)",  // P033A
  "Sensor 4 Circuit Range/Performance (Bank 2)",  // P033B
  "Sensor 4 Circuit Low (Bank 2)",  // P033C
  "Sensor 4 Circuit High (Bank 2)",  // P033D
  "Sensor 4 Circuit Intermittent (Bank 2)",  // P033E
  "Camshaft Position Sensor Circuit Malfunction (Bank 1)",  // P0340
  "Camshaft Position Sensor Circuit Range/Performance (Bank 1)",  // P0341
  "Camshaft Position Sensor A Circuit Low Input (Bank 1)",  // P0342
  "Camshaft Position Sensor A Circuit High Input (Bank 1)",  // P0343
  "Camshaft Position Sensor A Circuit Intermittent (Bank 1)",  // P0344
  "Camshaft Position Sensor A Circuit Malfunction (Bank 2)",  // P0345
  "Camshaft Position Sensor A Circuit Range/Performance (Bank 2)",  // P0346
  "Camshaft Position Sensor A Circuit Low Input (Bank 2)",  // P0347
  "Camshaft Position Sensor A Circuit High Input (Bank 2)",  // P0348
  "Camshaft Position Sensor A Circuit Intermittent (Bank 2)",  // P0349
  "Ignition Coil Primary/Secondary Circuit Malfunction",  // P0350
  "Ignition Coil A Primary/Secondary Circuit Malfunction",  // P0351
  "Ignition Coil B Primary/Secondary Circuit Malfunction",  // P0352
  "Ignition Coil C Primary/Secondary Circuit Malfunction",  // P0353
  "Ignition Coil D Primary/Secondary Circuit Malfunction",  // P0354
  "Ignition Coil E Primary/Secondary Circuit Malfunction",  // P0355
  "Ignition Coil F Primary/Secondary Circuit Malfunction",  // P0356
  "Ignition Coil G Primary/Secondary Circuit Malfunction",  // P0357
  "Ignition Coil H Primary/Secondary Circuit Malfunction",  // P0358
  "Ignition Coil I Primary/Secondary Circuit Malfunction",  // P0359
  "Ignition Coil J Primary/Secondary Circuit Malfunction",  // P0360
  "Ignition Coil K Primary/Secondary Circuit Malfunction",  // P0361
  "Ignition Coil L Primary/Secondary Circuit Malfunction",  // P0362
  "Misfire Detected - Fueling Disabled",  // P0363
  "Camshaft Position Sensor B Circuit (Bank 1)",  // P0365
  "Camshaft Position Sensor B Circuit Range/Performance (Bank 1)",  // P0366
  "Camshaft Position Sensor B Circuit Low (Bank 1)",  // P0367
  "Camshaft Position Sensor B Circuit High (Bank 1)",  // P0368
  "Camshaft Position Sensor B Circuit Intermittent (Bank 1)",  // P0369
  "Timing Reference High Resolution Signal A Malfunction",  // P0370
  "Timing Reference High Resolution Signal A Too Many Pulses",  // P0371
  "Timing Reference High Resolution Signal A Too Few Pulses",  // P0372
  "Timing Reference High Resolution Signal A Intermittent/Erratic Pulses",  // P0373
  "Timing Reference High Resolution Signal A No Pulses",  // P0374
  "Timing Reference High Resolution Signal B Malfunction",  // P0375
  "Timing Reference High Resolution Signal B Too Many Pulses",  // P0376
  "Timing Reference High Resolution Signal B Too Few Pulses",  // P0377
  "Timing Reference High Resolution Signal B Intermittent/Erratic Pulses",  // P0378
  "Timing Reference High Resolution Signal B No Pulses",  // P0379
  "Plug Sense Circuit Low",  // P037E
  "Plug Sense Circuit High",  // P037F
  "Glow Plug/Heater CircuitA",  // P0380
  "Glow Plug/Heater Indicator Circuit Malfunction",  // P0381
  "Glow Plug/Heater CircuitB",  // P0382
  "Glow Plug Control Module Control Circuit Low",  // P0383
  "Glow Plug Control Module Control Circuit High",  // P0384
  "Crankshaft Position Sensor B Circuit Malfunction",  // P0385
  "Crankshaft Position Sensor B Circuit Range/Performance",  // P0386
  "Crankshaft Position Sensor B Circuit Low Input",  // P0387
  "Crankshaft Position Sensor B Circuit High Input",  // P0388
  "Crankshaft Position Sensor B Circuit Intermittent",  // P0389
  "Camshaft Position Sensor B Circuit (Bank 2)",  // P0390
  "Camshaft Position Sensor B Circuit Range/Performance (Bank 2)",  // P0391
  "Camshaft Position Sensor B Circuit Low (Bank 2)",  // P0392
  "Camshaft Position Sensor B Circuit High (Bank 2)",  // P0393
  "Camshaft Position Sensor B Circuit Intermittent (Bank 2)",  // P0394
  "Exhaust Gas Recirculation Flow Malfunction",  // P0400
  "Exhaust Gas Recirculation Flow Insufficient Detected",  // P0401
  "Exhaust Gas Recirculation Flow Excessive Detected",  // P0402
  "Exhaust Gas Recirculation Circuit Malfunction",  // P0403
  "Exhaust Gas Recirculation Circuit Range/Performance",  // P0404
  "Exhaust Gas Recirculation Sensor A Circuit Low",  // P0405
  "Exhaust Gas Recirculation Sensor A Circuit High",  // P0406
  "Exhaust Gas Recirculation Sensor B Circuit Low",  // P0407
  "Exhaust Gas Recirculation Sensor B Circuit High",  // P0408
  "Exhaust Gas Recirculation Sensor A Circuit",  // P0409
  "Gas Recirculation Temperature Sensor A Circuit",  // P040A
  "Gas Recirculation Temperature Sensor A Circuit Range/Performance",  // P040B
  "Gas Recirculation Temperature Sensor A Circuit High",  // P040D
  "Gas Recirculation Temperature SensorA / BCorrelation",  // P040F
  "Secondary Air Injection System Malfunction",  // P0410
  "Secondary Air Injection System Incorrect Flow Detected",  // P0411
  "Secondary Air Injection System Switching Valve A Circuit Malfunction",  // P0412
  "Secondary Air Injection System Switching Valve A Circuit Open",  // P0413
  "Secondary Air Injection System Switching Valve A Circuit Shorted",  // P0414
  "Secondary Air Injection System Switching Valve B Circuit Malfunction",  // P0415
  "Secondary Air Injection System Switching Valve B Circuit Open",  // P0416
  "Secondary Air Injection System Switching Valve B Circuit Shorted",  // P0417
  "Secondary Air Injection System Relay A Circuit Malfunction",  // P0418
  "Secondary Air Injection System Relay B Circuit Malfunction",  // P0419
  "Gas Recirculation Temperature Sensor B Circuit",  // P041A
  "Gas Recirculation Temperature Sensor B Circuit Range/Performance",  // P041B
  "Gas Recirculation Temperature Sensor B Circuit Low",  // P041C
  "Gas Recirculation Temperature Sensor B Circuit High",  // P041D
  "Gas Recirculation Temperature Sensor B Circuit Intermittent/Erratic",  // P041E
  "Catalyst System Efficiency Below Threshold (Bank 1)",  // P0420
  "Warm Up Catalyst Efficiency Below Threshold (Bank 1)",  // P0421
  "Main Catalyst Efficiency Below Threshold (Bank 1)",  // P0422
  "Heated Catalyst Efficiency Below Threshold (Bank 1)",  // P0423
  "Heated Catalyst Temperature Below Threshold (Bank 1)",  // P0424
  "Catalyst Temperature Sensor (Bank 1, Sensor 1)",  // P0425
  "Catalyst Temperature Sensor Range/Performance (Bank 1, Sensor 1)",  // P0426
  "Catalyst Temperature Sensor Low (Bank 1, Sensor 1)",  // P0427
  "Catalyst Temperature Sensor High (Bank 1, Sensor 1)",  // P0428
  "Catalyst Heater Control Circuit (Bank 1)",  // P0429
  "Temperature Sensor Circuit (Bank 1 Sensor 2)",  // P042A
  "Temperature Sensor Circuit Range/Performance (Bank 1 Sensor 2)",  // P042B
  "Temperature Sensor Circuit Low (Bank 1 Sensor 2)",  // P042C
  "Temperature Sensor Circuit High (Bank 1 Sensor 2)",  // P042D
  "Gas Recirculation A Control Stuck Open",  // P042E
  "Catalyst System Efficiency Below Threshold (Bank 2)",  // P0430
  "Warm Up Catalyst Efficiency Below Threshold (Bank 2)",  // P0431
  "Main Catalyst Efficiency Below Threshold (Bank 2)",  // P0432
  "Heated Catalyst Efficiency Below Threshold (Bank 2)",  // P0433
  "Heated Catalyst Temperature Below Threshold (Bank 2)",  // P0434
  "Catalyst Temperature Sensor Circuit Malfunction (Bank 2, Sensor 1)",  // P0435
  "Catalyst Temperature Sensor Circuit Range/Performance (Bank 2, Sensor 1)",  // P0436
  "Catalyst Temperature Sensor Circuit Low (Bank 2, Sensor 1)",  // P0437
  "Catalyst Temperature Sensor Circuit High (Bank 2, Sensor 1)",  // P0438
  "Catalyst Heater Control Circuit (Bank 2)",  // P0439
  "Temperature Sensor Circuit (Bank 2 Sensor 2)",  // P043A
  "Temperature Sensor Circuit Range/Performance Bank 2 Sensor 2)",  // P043B
  "Temperature Sensor Circuit Low (Bank 2 Sensor 2)",  // P043C
  "Emission System Leak Detection Reference Orifice Low Flow",  // P043E
  "Evaporative Emission Control System Malfunction",  // P0440
  "Evaporative Emission Control System Incorrect Purge Flow",  // P0441
  "Evaporative Emission Control System Leak Detected (small leak)",  // P0442
  "Evaporative Emission Control System Purge Control Valve Circuit",  // P0443
  "Evaporative Emission Control System Purge Control Valve Circuit Open",  // P0444
  "Evaporative Emission Control System Purge Control Valve Circuit Shorted",  // P0445
  "Evaporative Emission Control System Vent Control Circuit Malfunction",  // P0446
  "Evaporative Emission Control System Vent Control Circuit Open",  // P0447
  "Evaporative Emission Control System Vent Control Circuit Shorted",  // P0448
  "Evaporative Emission Control System Vent Valve/Solenoid Circuit Malfunction",  // P0449
  "Gas Recirculation Sensor C Circuit",  // P044A
  "Gas Recirculation Sensor C Circuit Low",  // P044C
  "Gas Recirculation Sensor C Circuit Intermittent/Erratic",  // P044E
  "Air Injection System Switching Valve A Circuit High",  // P044F
  "Evaporative Emission Control System Pressure Sensor Malfunction",  // P0450
  "Evaporative Emission Control System Pressure Sensor Range/Performance",  // P0451
  "Evaporative Emission Control System Pressure Sensor Low Input",  // P0452
  "Evaporative Emission Control System Pressure Sensor High Input",  // P0453
  "Evaporative Emission Control System Pressure Sensor Intermittent",  // P0454
  "Evaporative Emission Control System Leak Detected (gross leak)",  // P0455
  "Evaporative Emissions System Small Leak Detected",  // P0456
  "Evaporative Emission Control System Leak Detected",  // P0457
  "Evaporative Emission System Purge Control Valve Circuit Low",  // P0458
  "Evaporative Emission System Purge Control Valve Circuit High",  // P0459
  "Gas Recirculation B Control Circuit",  // P045A
  "Gas Recirculation B Control Circuit Range/Performance",  // P045B
  "Gas Recirculation B Control Circuit Low",  // P045C
  "Gas Recirculation B Control Circuit High",  // P045D
  "Gas Recirculation B Control Stuck Closed",  // P045F
  "Fuel Level Sensor Circuit Malfunction",  // P0460
  "Fuel Level Sensor Circuit Range/Performance",  // P0461
  "Fuel Level Sensor Circuit Low Input",  // P0462
  "Fuel Level Sensor Circuit High Input",  // P0463
  "Fuel Level Sensor Circuit Intermittent",  // P0464
  "Purge Flow Sensor Circuit Malfunction",  // P0465
  "Purge Flow Sensor Circuit Range/Performance",  // P0466
  "Purge Flow Sensor Circuit Low Input",  // P0467
  "Purge Flow Sensor Circuit High Input",  // P0468
  "Purge Flow Sensor Circuit Intermittent",  // P0469
  "Temperature Sensor 1/2 Correlation (Bank 1)",  // P046A
  "Temperature Sensor 1/2 Correlation (Bank 2)",  // P046B
  "Gas Recirculation Sensor A Circuit Intermittent/Erratic",  // P046D
  "Gas Recirculation Sensor B Circuit Range/Performance",  // P046E
  "Gas Recirculation Sensor B Circuit Intermittent/Erratic",  // P046F
  "Exhaust Pressure Sensor A Circuit",  // P0470
  "Exhaust Pressure Sensor A Circuit Range/Performance",  // P0471
  "Exhaust Pressure Sensor A Circuit Low",  // P0472
  "Exhaust Pressure Sensor A Circuit High",  // P0473
  "Exhaust Pressure Sensor A Circuit Intermittent",  // P0474
  "Exhaust Pressure Control ValveA",  // P0475
  "Exhaust Pressure Control Valve A Range/Performance",  // P0476
  "Exhaust Pressure Control Valve A Low",  // P0477
  "Exhaust Pressure Control Valve A High",  // P0478
  "Exhaust Pressure Control Valve A Intermittent",  // P0479
  "Pressure Sensor B Circuit",  // P047A
  "Pressure Sensor B Circuit Range/Performance",  // P047B
  "Pressure Sensor B Circuit Low",  // P047C
  "Pressure Sensor B Circuit High",  // P047D
  "Pressure Sensor B Circuit Intermittent/Erratic",  // P047E
  "Cooling Fan I Control Circuit Malfunction",  // P0480
  "Cooling Fan 2 Control Circuit Malfunction",  // P0481
  "Cooling Fan 3 Control Circuit Malfunction",  // P0482
  "Cooling Fan Rationality Check Malfunction",  // P0483
  "Cooling Fan Circuit Over Current",  // P0484
  "Cooling Fan Power/Ground Circuit Malfunction",  // P0485
  "Exhaust Gas Recirculation Sensor B Circuit",  // P0486
  "Exhaust Gas Recirculation Throttle Control Circuit A Open",  // P0487
  "Exhaust Gas Recirculation Throttle Control Circuit A Range/Performance",  // P0488
  "Exhaust Gas Recirculation A Control Circuit Low",  // P0489
  "Pressure Control Valve A Stuck Closed",  // P048A
  "Pressure Control Valve Position Sensor/Switch Circuit",  // P048B
  "Exhaust Pressure Control Valve Position Sensor/Switch Circuit Range/Performance",  // P048C
  "Exhaust Pressure Control Valve Position Sensor/Switch Circuit Low",  // P048D
  "Pressure Control Valve Position Sensor/Switch Circuit High",  // P048E
  "Exhaust Pressure Control Valve Position Sensor/Switch Circuit Intermittent/Erratic",  // P048F
  "Exhaust Gas Recirculation A Control Circuit High",  // P0490
  "Secondary Air Injection System Insufficient Flow Bank 1",  // P0491
  "Secondary Air Injection System Insufficient Flow Bank 2",  // P0492
  "Fan Overspeed",  // P0493
  "Fan Speed Low",  // P0494
  "Fan Speed High",  // P0495
  "EVAP Flow During A Non-Purge Condition",  // P0496
  "Evaporative Emission System Low Purge Flow",  // P0497
  "Evaporative Emission System Vent Valve Control Circuit Low",  // P0498
  "Evaporative Emission System Vent Valve Control Circuit High",  // P0499
  "Gas Recirculation B Flow",  // P049A
  "Gas Recirculation B Flow Insufficient Detected",  // P049B
  "Gas Recirculation B Flow Excessive Detected",  // P049C
  "Gas Recirculation A Control Position Exceeded Learning Limit",  // P049D
  "Gas Recirculation B Control Position Exceeded Learning Limit",  // P049E
  "Pressure Control ValveB",  // P049F
  "Pressure Control Valve B Range/Performance",  // P04A0
  "Pressure Control Valve B Low",  // P04A1
  "Pressure Control Valve B High",  // P04A2
  "Pressure Control Valve B Intermittent",  // P04A3
  "Pressure Control Valve B Stuck Open",  // P04A4
  "Pressure Control Valve B Stuck Closed",  // P04A5
  "Pressure Control Valve B Position Sensor/Switch Circuit",  // P04A6
  "Pressure Control Valve B Position Sensor/Switch Circuit Range/Performance",  // P04A7
  "Pressure Control Valve B Position Sensor/Switch Circuit Low",  // P04A8
  "Exhaust Pressure Control Valve B Position Sensor/Switch Circuit High",  // P04A9
  "Exhaust Pressure Control Valve B Position Sensor/Switch Circuit Intermittent/Erratic",  // P04AA
  "Vehicle Speed Sensor A Malfunction",  // P0500
  "Vehicle Speed Sensor A Range/Performance",  // P0501
  "Vehicle Speed Sensor A Low Input",  // P0502
  "Vehicle Speed Sensor A Intermittent/Erratic/High",  // P0503
  "Brake SwitchA / BCorrelation",  // P0504
  "Idle Control System Malfunction",  // P0505
  "Idle Control System RPM Lower Than Expected",  // P0506
  "Idle Control System RPM Higher Than Expected",  // P0507
  "Idle Air Control System Circuit Low",  // P0508
  "Idle Air Control System Circuit High",  // P0509
  "Cold Start Idle Air Control System Performance",  // P050A
  "Cold Start Ignition Timing Performance",  // P050B
  "Cold Start Engine Coolant Temperature Performance",  // P050C
  "Cold Start Rough Idle",  // P050D
  "Cold Start Engine Exhaust Temperature Too Low",  // P050E
  "Brake Assist Vacuum Too Low",  // P050F
  "Closed Throttle Position Switch Malfunction",  // P0510
  "Idle Air Control Circuit",  // P0511
  "Starter Request Circuit",  // P0512
  "Incorrect Immobilizer Key",  // P0513
  "Battery Temperature Sensor Circuit Range/Performance",  // P0514
  "Battery Temperature Sensor Circuit",  // P0515
  "Battery Temperature Sensor Circuit Low",  // P0516
  "Battery Temperature Sensor Circuit High",  // P0517
  "Idle Air Control Circuit Intermittent",  // P0518
  "Idle Air Control System Performance",  // P0519
  "Crankcase Pressure Sensor Circuit",  // P051A
  "Crankcase Pressure Sensor Circuit Range/Performance",  // P051B
  "Crankcase Pressure Sensor Circuit Low",  // P051C
  "Crankcase Pressure Sensor Circuit High",  // P051D
  "Crankcase Pressure Sensor Circuit Intermittent/Erratic",  // P051E
  "Positive Crankcase Ventilation Filter Restriction",  // P051F
  "Engine Oil Pressure Sensor/Switch Circuit Malfunction",  // P0520
  "Engine Oil Pressure Sensor/Switch Circuit Range/Performance",  // P0521
  "Engine Oil Pressure Sensor/Switch Circuit Low Voltage",  // P0522
  "Engine Oil Pressure Sensor/Switch Circuit High Voltage",  // P0523
  "Engine Oil Pressure Too Low",  // P0524
  "Cruise Control Servo Control Circuit Range/Performance",  // P0525
  "Fan Speed Sensor Circuit",  // P0526
  "Fan Speed Sensor Circuit Range/Performance",  // P0527
  "Fan Speed Sensor Circuit No Signal",  // P0528
  "Fan Speed Sensor Circuit Intermittent",  // P0529
  "Cold Start A Camshaft Position Timing Over-Advanced Bank 1",  // P052A
  "Cold Start A Camshaft Position Timing Over-Retarded Bank 1",  // P052B
  "Cold Start A Camshaft Position Timing Over-Advanced Bank 2",  // P052C
  "Cold Start A Camshaft Position Timing Over-Retarded Bank 2",  // P052D
  "Positive Crankcase Ventilation Regulator Valve Performance",  // P052E
  "A/C Refrigerant Pressure Sensor A Circuit",  // P0530
  "A/C Refrigerant Pressure Sensor A Circuit Range/Performance",  // P0531
  "A/C Refrigerant Pressure Sensor A Circuit Low",  // P0532
  "A/C Refrigerant Pressure Sensor A Circuit High",  // P0533
  "Air Conditioner Refrigerant Charge Loss",  // P0534
  "A/C Evaporator Temperature Sensor Circuit",  // P0535
  "A/C Evaporator Temperature Sensor Circuit Range/Performance",  // P0536
  "A/C Evaporator Temperature Sensor Circuit Low",  // P0537
  "A/C Evaporator Temperature Sensor Circuit High",  // P0538
  "A/C Evaporator Temperature Sensor Circuit Intermittent",  // P0539
  "Positive Crankcase Ventilation Heater Control Circuit /Open",  // P053A
  "Positive Crankcase Ventilation Heater Control Circuit Low",  // P053B
  "Positive Crankcase Ventilation Heater Control Circuit High",  // P053C
  "Intake Air Heater A Circuit",  // P0540
  "Intake Air Heater A Circuit Low",  // P0541
  "Intake Air Heater A Circuit High",  // P0542
  "Intake Air Heater A Circuit Open",  // P0543
  "Exhaust Gas Temperature Sensor Circuit (Bank 1 Sensor 1)",  // P0544
  "Exhaust Gas Temperature Sensor Circuit Low (Bank 1 Sensor 1)",  // P0545
  "Exhaust Gas Temperature Sensor Circuit High (Bank 1 Sensor 1)",  // P0546
  "Exhaust Gas Temperature Sensor Circuit (Bank 2 Sensor 1)",  // P0547
  "Exhaust Gas Temperature Sensor Circuit Low (Bank 2 Sensor 1)",  // P0548
  "Exhaust Gas Temperature Sensor Circuit High (Bank 2 Sensor 1)",  // P0549
  "Cold Start B Camshaft Position Timing Over-Advanced Bank 1",  // P054A
  "Cold Start B Camshaft Position Timing Over-Retarded Bank 1",  // P054B
  "Cold Start B Camshaft Position Timing Over-Advanced Bank 2",  // P054C
  "Cold Start B Camshaft Position Timing Over-Retarded Bank 2",  // P054D
  "Power Steering Pressure Sensor Circuit Malfunction",  // P0550
  "Power Steering Pressure Sensor Circuit Range/Performance",  // P0551
  "Power Steering Pressure Sensor Circuit Low Input",  // P0552
  "Power Steering Pressure Sensor Circuit High Input",  // P0553
  "Power Steering Pressure Sensor Circuit Intermittent",  // P0554
  "Brake Booster Pressure Sensor Circuit",  // P0555
  "Brake Booster Pressure Sensor Circuit Range/Performance",  // P0556
  "Brake Booster Pressure Sensor Circuit Low",  // P0557
  "Brake Booster Pressure Sensor Circuit High",  // P0558
  "Brake Booster Pressure Sensor Circuit Intermittent",  // P0559
  "System Voltage Malfunction",  // P0560
  "System Voltage Unstable",  // P0561
  "System Voltage Low",  // P0562
  "System Voltage High",  // P0563
  "Cruise Control Multi-Function Input A Circuit",  // P0564
  "Cruise Control On Signal Malfunction",  // P0565
  "Cruise Control Off Signal Malfunction",  // P0566
  "Cruise Control Resume Signal Malfunction",  // P0567
  "Cruise Control Set Signal Malfunction",  // P0568
  "Cruise Control Coast Signal Malfunction",  // P0569
  "Cruise ControlIncrease DistanceSignal",  // P056A
  "Cruise ControlDecrease DistanceSignal",  // P056B
  "Cruise Control Accel Signal Malfunction",  // P0570
  "Cruise Control/Brake Switch A Circuit Malfunction",  // P0571
  "Cruise Control/Brake Switch A Circuit Low",  // P0572
  "Cruise Control/Brake Switch A Circuit High",  // P0573
  "Cruise Control System - Vehicle Speed Too High",  // P0574
  "Cruise Control Input Circuit",  // P0575
  "Cruise Control Input Circuit Low",  // P0576
  "Cruise Control Input Circuit High",  // P0577
  "Cruise Control Multi-Function Input A Circuit Stuck",  // P0578
  "Cruise Control Multi-Function Input A Circuit Range/Performance",  // P0579
  "Cruise Control Multi-Function Input A Circuit Low",  // P0580
  "Cruise Control Multi-Function Input A Circuit High",  // P0581
  "Cruise Control Vacuum Control Circuit /Open",  // P0582
  "Cruise Control Vacuum Control Circuit Low",  // P0583
  "Cruise Control Vacuum Control Circuit High",  // P0584
  "Cruise Control Multi-Function InputA / BCorrelation",  // P0585
  "Cruise Control Vent Control Circuit/Open",  // P0586
  "Cruise Control Vent Control Circuit Low",  // P0587
  "Cruise Control Vent Control Circuit High",  // P0588
  "Cruise Control Multi-Function Input B Circuit",  // P0589
  "Cruise Control Multi-Function Input B Circuit Stuck",  // P0590
  "Cruise Control Multi-Function Input B Circuit Range/Performance",  // P0591
  "Cruise Control Multi-Function Input B Circuit Low",  // P0592
  "Cruise Control Multi-Function Input B Circuit High",  // P0593
  "Cruise Control Servo Control Circuit/Open",  // P0594
  "Cruise Control Servo Control Circuit Low",  // P0595
  "Cruise Control Servo Control Circuit High",  // P0596
  "Thermostat Heater Control Circuit/Open",  // P0597
  "Thermostat Heater Control Circuit Low",  // P0598
  "Thermostat Heater Control Circuit High",  // P0599
  "Serial Communication Link Malfunction",  // P0600
  "Control Module Programming Error",  // P0602
  "Internal Control Module Keep Alive Memory (KAM) Error",  // P0603
  "Internal Control Module Random Access Memory (RAM) Error",  // P0604
  "Internal Control Module Read Only Memory (ROM) Error",  // P0605
  "PCM Processor Fault",  // P0606
  "Control Module Performance",  // P0607
  "Control Module VSS Output A Malfunction",  // P0608
  "Control Module VSS Output B Malfunction",  // P0609
  "Internal Control Module Monitoring Processor Performance",  // P060A
  "Internal Control Module A/D Processing Performance",  // P060B
  "Internal Control Module Main Processor Performance",  // P060C
  "Internal Control Module Accelerator Pedal Position Performance",  // P060D
  "Internal Control Module Throttle Position Performance",  // P060E
  "Internal Control Module Coolant Temperature Performance",  // P060F
  "Control Module Vehicle Options Error",  // P0610
  "Fuel Injector Control Module Performance",  // P0611
  "Fuel Injector Control Module Relay Control",  // P0612
  "TCM Processor",  // P0613
  "ECM / TCM Incompatible",  // P0614
  "Starter Relay Circuit",  // P0615
  "Starter Relay Circuit Low",  // P0616
  "Starter Relay Circuit High",  // P0617
  "Alternative Fuel Control Module KAM Error",  // P0618
  "Alternative Fuel Control Module RAM/ROM Error",  // P0619
  "Control Module Torque Performance",  // P061A
  "Control Module Engine Air Mass Performance",  // P061D
  "Control Module Brake Signal Performance",  // P061E
  "Generator Control Circuit Malfunction",  // P0620
  "Generator Lamp L Control Circuit Malfunction",  // P0621
  "Generator Field F Control Circuit Malfunction",  // P0622
  "Generator Lamp Control Circuit",  // P0623
  "Fuel Cap Lamp Control Circuit",  // P0624
  "Generator Field/F Terminal Circuit Low",  // P0625
  "Generator Field/F Terminal Circuit High",  // P0626
  "Fuel Pump A Control Circuit /Open",  // P0627
  "Fuel Pump A Control Circuit Low",  // P0628
  "Fuel Pump A Control Circuit High",  // P0629
  "Pump A Control Circuit Range/Performance",  // P062A
  "Internal Control Module Fuel Injector Control Performance",  // P062B
  "Fuel Injector Driver Circuit Performance Bank 1",  // P062D
  "Fuel Injector Driver Circuit Performance Bank 2",  // P062E
  "Internal Control Module EEPROM Error",  // P062F
  "VIN Not Programmed or Incompatible – ECM/PCM",  // P0630
  "VIN Not Programmed or Incompatible – TCM",  // P0631
  "Odometer Not Programmed – ECM/PCM",  // P0632
  "Immobilizer Key Not Programmed – ECM/PCM",  // P0633
  "PCM/ECM/TCM Internal Temperature Too High",  // P0634
  "Power Steering Control Circuit",  // P0635
  "Power Steering Control Circuit Low",  // P0636
  "Power Steering Control Circuit High",  // P0637
  "Throttle Actuator Control Range/Performance (Bank 1)",  // P0638
  "Throttle Actuator Control Range/Performance (Bank 2)",  // P0639
  "Voltage Sense Circuit",  // P063A
  "Voltage Sense Circuit Range/Performance",  // P063B
  "Voltage Sense Circuit Low",  // P063C
  "Voltage Sense Circuit High",  // P063D
  "Configuration Throttle Input Not Present",  // P063E
  "Configuration Engine Coolant Temperature Input Not Present",  // P063F
  "Intake Air Heater Control Circuit",  // P0640
  "Sensor Reference Voltage A Circuit Open",  // P0641
  "Sensor Reference Voltage A Circuit Low",  // P0642
  "Sensor Reference Voltage A Circuit High",  // P0643
  "Driver Display Serial Communication Circuit",  // P0644
  "A/C Clutch Relay Control Circuit",  // P0645
  "A/C Clutch Relay Control Circuit Low",  // P0646
  "A/C Clutch Relay Control Circuit High",  // P0647
  "Immobilizer Lamp Control Circuit",  // P0648
  "Speed Control Lamp Control Circuit",  // P0649
  "Pump Control Module",  // P064A
  "Control Module",  // P064B
  "Control Module O2 Sensor Processor Performance Bank 1",  // P064D
  "Control Module O2 Sensor Processor Performance Bank 2",  // P064E
  "Malfunction Indicator Lamp (MIL) Control Circuit Malfunction",  // P0650
  "Sensor Reference Voltage B Circuit Open",  // P0651
  "Sensor Reference Voltage B Circuit Low",  // P0652
  "Sensor Reference Voltage B Circuit High",  // P0653
  "Engine RPM Output Circuit Malfunction",  // P0654
  "Engine Hot Lamp Output Control Circuit Malfunction",  // P0655
  "Fuel Level Output Circuit Malfunction",  // P0656
  "Actuator Supply Voltage A Circuit/Open",  // P0657
  "Actuator Supply Voltage A Circuit Low",  // P0658
  "Actuator Supply Voltage A Circuit High",  // P0659
  "System Performance",  // P065A
  "Mechanical Performance",  // P065C
  "Intake Manifold Tuning Valve Control Circuit/Open Bank 1",  // P0660
  "Intake Manifold Tuning Valve Control Circuit Low Bank 1",  // P0661
  "Intake Manifold Tuning Valve Control Circuit High Bank 1",  // P0662
  "Intake Manifold Tuning Valve Control Circuit/Open Bank 2",  // P0663
  "Intake Manifold Tuning Valve Control Circuit Low Bank 2",  // P0664
  "Intake Manifold Tuning Valve Control Circuit High Bank 2",  // P0665
  "PCM/ECM/TCM Internal Temperature Sensor Circuit",  // P0666
  "PCM/ECM/TCM Internal Temperature Sensor Range/Performance",  // P0667
  "PCM/ECM/TCM Internal Temperature Sensor Circuit Low",  // P0668
  "PCM/ECM/TCM Internal Temperature Sensor Circuit High",  // P0669
  "1 Glow Plug Control Circuit Low",  // P066A
  "2 Glow Plug Control Circuit Low",  // P066C
  "3 Glow Plug Control Circuit High",  // P066F
  "Glow Plug Module Control Circuit",  // P0670
  "Cylinder 1 Glow Plug Circuit",  // P0671
  "Cylinder 2 Glow Plug Circuit",  // P0672
  "Cylinder 3 Glow Plug Circuit",  // P0673
  "Cylinder 4 Glow Plug Circuit",  // P0674
  "Cylinder 5 Glow Plug Circuit",  // P0675
  "Cylinder 6 Glow Plug Circuit",  // P0676
  "Cylinder 7 Glow Plug Circuit",  // P0677
  "Cylinder 8 Glow Plug Circuit",  // P0678
  "Cylinder 9 Glow Plug Circuit",  // P0679
  "4 Glow Plug Control Circuit Low",  // P067A
  "4 Glow Plug Control Circuit High",  // P067B
  "5 Glow Plug Control Circuit Low",  // P067C
  "5 Glow Plug Control Circuit High",  // P067D
  "6 Glow Plug Control Circuit Low",  // P067E
  "Cylinder 10 Glow Plug Circuit",  // P0680
  "Cylinder 11 Glow Plug Circuit",  // P0681
  "Cylinder 12 Glow Plug Circuit",  // P0682
  "Glow Plug Control Module to PCM Communication Circuit",  // P0683
  "Glow Plug Control Module to PCM Communication Circuit Range/Performance",  // P0684
  "ECM/PCM Power Relay Control Circuit Open",  // P0685
  "ECM/PCM Power Relay Control Circuit Low",  // P0686
  "ECM/PCM Power Relay Control Circuit High",  // P0687
  "ECM/PCM Power Relay Sense Circuit Open",  // P0688
  "ECM/PCM Power Relay Sense Circuit Low",  // P0689
  "8 Glow Plug Control Circuit Low",  // P068E
  "ECM/PCM Power Relay Sense Circuit High",  // P0690
  "Fan 1 Control Circuit Low",  // P0691
  "Fan 1 Control Circuit High",  // P0692
  "Fan 2 Control Circuit Low",  // P0693
  "Fan 2 Control Circuit High",  // P0694
  "Fan 3 Control Circuit Low",  // P0695
  "Fan 3 Control Circuit High",  // P0696
  "Sensor Reference Voltage C Circuit Open",  // P0697
  "Sensor Reference Voltage C Circuit Low",  // P0698
  "Sensor Reference Voltage C Circuit High",  // P0699
  "9 Glow Plug Control Circuit Low",  // P069A
  "9 Glow Plug Control Circuit High",  // P069B
  "10 Glow Plug Control Circuit Low",  // P069C
  "10 Glow Plug Control Circuit High",  // P069D
  "A/C Compressor Control Circuit Low",  // P06A1
  "A/C Compressor Control Circuit High",  // P06A2
  "Reference Voltage D Circuit Open",  // P06A3
  "Reference Voltage D Circuit High",  // P06A5
  "Reference Voltage B Circuit Range/Performance",  // P06A7
  "Reference Voltage C Circuit Range/Performance",  // P06A8
  "Reference Voltage D Circuit Range/Performance",  // P06A9
  "Management System - Forced Engine Shutdown",  // P06AF
  "Power Supply A Circuit/Open",  // P06B0
  "Power Supply A Circuit High",  // P06B2
  "Control Module Knock Sensor Processor 1 Performance",  // P06B6
  "Control Module Non-Volatile Random Access Memory (NVRAM) Error",  // P06B8
  "1 Glow Plug Circuit Range/Performance",  // P06B9
  "2 Glow Plug Circuit Range/Performance",  // P06BA
  "3 Glow Plug Circuit Range/Performance",  // P06BB
  "4 Glow Plug Circuit Range/Performance",  // P06BC
  "5 Glow Plug Circuit Range/Performance",  // P06BD
  "7 Glow Plug Circuit Range/Performance",  // P06BF
  "8 Glow Plug Circuit Range/Performance",  // P06C0
  "9 Glow Plug Circuit Range/Performance",  // P06C1
  "10 Glow Plug Circuit Range/Performance",  // P06C2
  "12 Glow Plug Circuit Range/Performance",  // P06C4
  "1 Glow Plug Incorrect",  // P06C5
  "2 Glow Plug Incorrect",  // P06C6
  "3 Glow Plug Incorrect",  // P06C7
  "4 Glow Plug Incorrect",  // P06C8
  "5 Glow Plug Incorrect",  // P06C9
  "6 Glow Plug Incorrect",  // P06CA
  "7 Glow Plug Incorrect",  // P06CB
  "8 Glow Plug Incorrect",  // P06CC
  "9 Glow Plug Incorrect",  // P06CD
  "10 Glow Plug Incorrect",  // P06CE
  "12 Glow Plug Incorrect",  // P06D0
  "Control Module Ignition Coil Control Performance",  // P06D1
  "Transmission Control System Malfunction",  // P0700
  "Transmission Control System Range/Performance",  // P0701
  "Transmission Control System Electrical",  // P0702
  "Torque Converter/Brake Switch B Circuit Malfunction",  // P0703
  "Clutch Switch Input Circuit Malfunction",  // P0704
  "Transmission Range Sensor A Circuit malfunction (PRNDL Input)",  // P0705
  "Transmission Range Sensor A Circuit Range/Performance",  // P0706
  "Transmission Range Sensor A Circuit Low Input",  // P0707
  "Transmission Range Sensor A Circuit High Input",  // P0708
  "Transmission Range Sensor A Circuit Intermittent",  // P0709
  "Transmission Fluid Level Sensor Circuit",  // P070A
  "Transmission Fluid Level Sensor Circuit Range/Performance",  // P070B
  "Transmission Fluid Level Sensor Circuit Low",  // P070C
  "Transmission Fluid Level Sensor Circuit High",  // P070D
  "Transmission Fluid Level Sensor Circuit intermittent/Erratic",  // P070E
  "Transmission Fluid Level Too Low",  // P070F
  "Transmission Fluid Temperature Sensor A Circuit Malfunction",  // P0710
  "Transmission Fluid Temperature Sensor A Circuit Range/Performance",  // P0711
  "Transmission Fluid Temperature Sensor A Circuit Low Input",  // P0712
  "Transmission Fluid Temperature Sensor A Circuit High Input",  // P0713
  "Transmission Fluid Temperature Sensor A Circuit Intermittent",  // P0714
  "Input/Turbine Speed Sensor A Circuit Malfunction",  // P0715
  "Input/Turbine Speed Sensor A Circuit Range/Performance",  // P0716
  "Input/Turbine Speed Sensor A Circuit No Signal",  // P0717
  "Input/Turbine Speed Sensor A Circuit Intermittent",  // P0718
  "Torque Converter/Brake Switch B Circuit Low",  // P0719
  "Transmission Mode Switch A Circuit",  // P071A
  "Transmission Mode Switch A Circuit Low",  // P071B
  "Transmission Mode Switch A Circuit High",  // P071C
  "Transmission Mode Switch B Circuit",  // P071D
  "Transmission Mode Switch B Circuit Low",  // P071E
  "Transmission Mode Switch B Circuit High",  // P071F
  "Output Speed Sensor Circuit Malfunction",  // P0720
  "Output Speed Sensor Range/Performance",  // P0721
  "Output Speed Sensor No Signal",  // P0722
  "Output Speed Sensor Intermittent",  // P0723
  "Torque Converter/Brake Switch B Circuit High",  // P0724
  "Engine Speed input Circuit Malfunction",  // P0725
  "Engine Speed Input Circuit Range/Performance",  // P0726
  "Engine Speed Input Circuit No Signal",  // P0727
  "Engine Speed Input Circuit Intermittent",  // P0728
  "Gear 6 Incorrect Ratio",  // P0729
  "Stuck in Neutral",  // P072A
  "Stuck In Reverse",  // P072B
  "Stuck in Gear 1",  // P072C
  "Stuck in Gear 2",  // P072D
  "Stuck in Gear 3",  // P072E
  "Stuck in Gear 4",  // P072F
  "Incorrect Gear Ratio",  // P0730
  "Gear I Incorrect ratio",  // P0731
  "Gear 2 Incorrect ratio",  // P0732
  "Gear 3 Incorrect ratio",  // P0733
  "Gear 4 Incorrect ratio",  // P0734
  "Gear 5 Incorrect ratio",  // P0735
  "Reverse incorrect gear ratio",  // P0736
  "TCM Engine Speed Output Circuit",  // P0737
  "TCM Engine Speed Output Circuit Low",  // P0738
  "TCM Engine Speed Output Circuit High",  // P0739
  "Stuck in Gear 5",  // P073A
  "Stuck in Gear 6",  // P073B
  "Stuck in Gear 7",  // P073C
  "Unable to Engage Neutral",  // P073D
  "Unable to Engage Reverse",  // P073E
  "Unable to Engage Gear 1",  // P073F
  "Torque Converter Clutch Circuit Malfunction",  // P0740
  "Torque Converter Clutch Circuit Performance or Stuck Off",  // P0741
  "Torque Converter Clutch Circuit Stock On",  // P0742
  "Torque Converter Clutch Circuit Electrical",  // P0743
  "Torque Converter Clutch Circuit Intermittent",  // P0744
  "Pressure Control Solenoid A Malfunction",  // P0745
  "Pressure Control Solenoid A Performance or Stuck Off",  // P0746
  "Pressure Control Solenoid A Stuck On",  // P0747
  "Pressure Control Solenoid A Electrical",  // P0748
  "Pressure Control Solenoid A Intermittent",  // P0749
  "Unable To Engage Gear 2",  // P074A
  "Unable To Engage Gear 3",  // P074B
  "Unable To Engage Gear 4",  // P074C
  "Unable To Engage Gear 5",  // P074D
  "Unable To Engage Gear 6",  // P074E
  "Unable To Engage Gear 7",  // P074F
  "Shift Solenoid A Malfunction",  // P0750
  "Shift Solenoid A Performance or Stuck Off",  // P0751
  "Shift Solenoid A Stuck On",  // P0752
  "Shift Solenoid A Electrical",  // P0753
  "Shift Solenoid A Intermittent",  // P0754
  "Shift Solenoid B Malfunction",  // P0755
  "Shift Solenoid B Performance or Stock Off",  // P0756
  "Shift Solenoid B Stuck On",  // P0757
  "Shift Solenoid B Electrical",  // P0758
  "Shift Solenoid B Intermittent",  // P0759
  "Shift Solenoid G Malfunction",  // P075A
  "Shift Solenoid G Performance/Stuck Off",  // P075B
  "Shift Solenoid G Stuck On",  // P075C
  "Shift Solenoid G Electrical",  // P075D
  "Shift Solenoid G Intermittent",  // P075E
  "Transmission Fluid Level Too High",  // P075F
  "Shift Solenoid C Malfunction",  // P0760
  "Shift Solenoid C Performance or Stuck Off",  // P0761
  "Shift Solenoid C Stuck On",  // P0762
  "Shift Solenoid C Electrical",  // P0763
  "Shift Solenoid C Intermittent",  // P0764
  "Shift Solenoid D Malfunction",  // P0765
  "Shift Solenoid D Performance or Stuck Off",  // P0766
  "Shift Solenoid D Stuck On",  // P0767
  "Shift Solenoid D Electrical",  // P0768
  "Shift Solenoid D Intermittent",  // P0769
  "Shift Solenoid H Malfunction",  // P076A
  "Shift Solenoid H Performance/Stuck Off",  // P076B
  "Shift Solenoid H Stuck On",  // P076C
  "Shift Solenoid H Electrical",  // P076D
  "Shift Solenoid H Intermittent",  // P076E
  "Gear 7 Incorrect Ratio",  // P076F
  "Shift Solenoid E Malfunction",  // P0770
  "Shift Solenoid E Performance or Stuck Off",  // P0771
  "Shift Solenoid E Stuck On",  // P0772
  "Shift Solenoid E Electrical",  // P0773
  "Shift Solenoid E Intermittent",  // P0774
  "Pressure Control Solenoid B Malfunction",  // P0775
  "Pressure Control Solenoid B Performance or Stuck Off",  // P0776
  "Pressure Control Solenoid B Stuck On",  // P0777
  "Pressure Control Solenoid B Electrical",  // P0778
  "Pressure Control Solenoid B Intermittent",  // P0779
  "Speed Sensor Circuit - Loss of Direction Signal",  // P077A
  "Speed Sensor Circuit - Direction Error",  // P077B
  "Shift Malfunction",  // P0780
  "1-2 Shift Malfunction",  // P0781
  "2-3 Shift Malfunction",  // P0782
  "3-4 Shift Malfunction",  // P0783
  "4-5 Shift Malfunction",  // P0784
  "Shift Timing Solenoid A Malfunction",  // P0785
  "Shift Timing Solenoid A Range/Performance",  // P0786
  "Shift Timing Solenoid A Low",  // P0787
  "Shift Timing Solenoid A High",  // P0788
  "Shift Timing Solenoid A Intermittent",  // P0789
  "Shift Timing Solenoid B Malfunction",  // P078A
  "Shift Timing Solenoid B Range/Performance",  // P078B
  "Shift Timing Solenoid B Low",  // P078C
  "Shift Timing Solenoid B High",  // P078D
  "Shift Timing Solenoid B Intermittent",  // P078E
  "Normal/Performance Switch Circuit Malfunction",  // P0790
  "Intermediate Shaft Speed Sensor A Circuit",  // P0791
  "Intermediate Shaft Speed Sensor A Circuit Range/Performance",  // P0792
  "Intermediate Shaft Speed Sensor A Circuit No Signal",  // P0793
  "Intermediate Shaft Speed Sensor A Circuit Intermittent",  // P0794
  "Pressure Control Solenoid C Malfunction",  // P0795
  "Pressure Control Solenoid C Performance or Stuck off",  // P0796
  "Pressure Control Solenoid C Stuck On",  // P0797
  "Pressure Control Solenoid C Electrical",  // P0798
  "Pressure Control Solenoid C Intermittent",  // P0799
  "Transmission Friction Element A Slip Detected",  // P079A
  "Transmission Friction Element B Slip Detected",  // P079B
  "Transmission Friction Element C Slip Detected",  // P079C
  "Transmission Friction Element D Slip Detected",  // P079D
  "Transmission Friction Element E Slip Detected",  // P079E
  "Transmission Friction Element F Slip Detected",  // P079F
  "Transmission Friction Element G Slip Detected",  // P07A0
  "Transmission Friction Element H Slip Detected",  // P07A1
  "Transmission Friction Element A Performance/Stuck Off",  // P07A2
  "Transmission Friction Element A Stuck On",  // P07A3
  "Transmission Friction Element B Performance/Stuck Off",  // P07A4
  "Transmission Friction Element B Stuck On",  // P07A5
  "Transmission Friction Element C Performance/Stuck Off",  // P07A6
  "Transmission Friction Element C Stuck On",  // P07A7
  "Transmission Friction Element D Performance/Stuck Off",  // P07A8
  "Transmission Friction Element D Stuck On",  // P07A9
  "Transmission Friction Element E Performance/Stuck Off",  // P07AA
  "Transmission Friction Element E Stuck On",  // P07AB
  "Transmission Friction Element F Performance/Stuck Off",  // P07AC
  "Transmission Friction Element F Stuck On",  // P07AD
  "Transmission Friction Element G Performance/Stuck Off",  // P07AE
  "Transmission Friction Element G Stuck On",  // P07AF
  "Transmission Friction Element H Performance/Stuck Off",  // P07B0
  "Transmission Friction Element H Stuck On",  // P07B1
  "Transmission Park Position Sensor/Switch A Circuit Open",  // P07B2
  "Transmission Park Position Sensor/Switch A Circuit Low",  // P07B3
  "Transmission Park Position Sensor/Switch A Circuit High",  // P07B4
  "Transmission Park Position Sensor/Switch A Circuit Performance/Low",  // P07B5
  "Transmission Park Position Sensor/Switch A Circuit Performance High",  // P07B6
  "Transmission Park Position Sensor/Switch A Circuit Intermittent/Erratic",  // P07B7
  "Transmission Park Position Sensor/Switch B Circuit Open",  // P07B8
  "Transmission Park Position Sensor/Switch B Circuit Low",  // P07B9
  "Transmission Park Position Sensor/Switch B Circuit High",  // P07BA
  "Transmission Park Position Sensor/Switch B Circuit Performance/Low",  // P07BB
  "Transmission Park Position Sensor/Switch B Circuit Performance High",  // P07BC
  "Transmission Park Position Sensor/Switch B Circuit Intermittent/Erratic",  // P07BD
  "Transmission Park Position Sensor/SwitchA / BCorrelation",  // P07BE
  "Transfer Case Control System (MIL Request)",  // P0800
  "Reverse Inhibit Control Circuit Malfunction",  // P0801
  "Transmission Control System MIL Request Circuit/Open",  // P0802
  "1-4 Upshift (Skip Shift) Solenoid Control Circuit Malfunction",  // P0803
  "1-4 Upshift (Skip Shift) Lamp Control Circuit Malfunction",  // P0804
  "Clutch Position Sensor Circuit",  // P0805
  "Clutch Position Sensor Circuit Range/Performance",  // P0806
  "Clutch Position Sensor Circuit Low",  // P0807
  "Clutch Position Sensor Circuit High",  // P0808
  "Clutch Position Sensor Circuit Intermittent",  // P0809
  "Clutch Position Not Learned",  // P080A
  "Clutch Position Control Error",  // P0810
  "Excessive Clutch Slippage",  // P0811
  "Reverse Input Circuit",  // P0812
  "Reverse Output Circuit",  // P0813
  "Transmission Range Display Circuit",  // P0814
  "Upshift Switch Circuit",  // P0815
  "Downshift Switch Circuit",  // P0816
  "Starter Disable Circuit",  // P0817
  "Driveline Disconnect Switch Input Circuit",  // P0818
  "Up and Down Shift Switch to Transmission Range Correlation",  // P0819
  "Disable Circuit Low",  // P081A
  "Disable Circuit High",  // P081B
  "Input Circuit",  // P081C
  "Neutral Input Circuit",  // P081D
  "Excessive Clutch B Slippage",  // P081E
  "5-6 Shift Malfunction",  // P0829
  "Clutch Pedal Switch A Circuit",  // P0830
  "Clutch Pedal Switch A Circuit Low",  // P0831
  "Clutch Pedal Switch A Circuit High",  // P0832
  "Clutch Pedal Switch B Circuit",  // P0833
  "Clutch Pedal Switch B Circuit Low",  // P0834
  "Clutch Pedal Switch B Circuit High",  // P0835
  "Four Wheel Drive (4WD) Switch Circuit",  // P0836
  "Four Wheel Drive (4WD) Switch Circuit Range/Performance",  // P0837
  "Four Wheel Drive (4WD) Switch Circuit Low",  // P0838
  "Four Wheel Drive (4WD) Switch Circuit High",  // P0839
  "Transmission Fluid Pressure Sensor/Switch G Circuit",  // P083A
  "Transmission Fluid Pressure Sensor/Switch G Circuit Range/Performance",  // P083B
  "Transmission Fluid Pressure Sensor/Switch G Circuit Low",  // P083C
  "Transmission Fluid Pressure Sensor/Switch G Circuit High",  // P083D
  "Transmission Fluid Pressure Sensor/Switch G Circuit Intermittent",  // P083E
  "Clutch Pedal SwitchA / BCorrelation",  // P083F
  "Transmission Fluid Pressure Sensor/Switch A Circuit",  // P0840
  "Transmission Fluid Pressure Sensor/Switch A Circuit Range/Performance",  // P0841
  "Transmission Fluid Pressure Sensor/Switch A Circuit Low",  // P0842
  "Transmission Fluid Pressure Sensor/Switch A Circuit High",  // P0843
  "Transmission Fluid Pressure Sensor/Switch A Circuit Intermittent",  // P0844
  "Transmission Fluid Pressure Sensor/Switch B Circuit",  // P0845
  "Transmission Fluid Pressure Sensor/Switch B Circuit Range/Performance",  // P0846
  "Transmission Fluid Pressure Sensor/Switch B Circuit Low",  // P0847
  "Transmission Fluid Pressure Sensor/Switch B Circuit High",  // P0848
  "Transmission Fluid Pressure Sensor/Switch B Circuit Intermittent",  // P0849
  "Transmission Fluid Pressure Sensor/Switch H Circuit",  // P084A
  "Transmission Fluid Pressure Sensor/Switch H Circuit Range/Performance",  // P084B
  "Transmission Fluid Pressure Sensor/Switch H Circuit Low",  // P084C
  "Transmission Fluid Pressure Sensor/Switch H Circuit High",  // P084D
  "Transmission Fluid Pressure Sensor/Switch H Circuit Intermittent",  // P084E
  "TCM Communication Circuit",  // P0863
  "TCM Communication Circuit Range/Performance",  // P0864
  "TCM Communication Circuit Low",  // P0865
  "TCM Communication Circuit High",  // P0866
  "Transmission Fluid Pressure Sensor/Switch C Circuit",  // P0870
  "Transmission Fluid Pressure Sensor/Switch C Circuit Range/Performance",  // P0871
  "Transmission Fluid Pressure Sensor/Switch C Circuit Low",  // P0872
  "Transmission Fluid Pressure Sensor/Switch C Circuit High",  // P0873
  "Transmission Fluid Pressure Sensor/Switch C Circuit Intermittent",  // P0874
  "Transmission Fluid Pressure Sensor/Switch D Circuit",  // P0875
  "Transmission Fluid Pressure Sensor/Switch D Circuit Range/Performance",  // P0876
  "Transmission Fluid Pressure Sensor/Switch D Circuit Low",  // P0877
  "Transmission Fluid Pressure Sensor/Switch D Circuit High",  // P0878
  "Transmission Fluid Pressure Sensor/Switch D Circuit Intermittent",  // P0879
  "TCM Power Input Signal",  // P0880
  "TCM Power Input Signal Range/Performance",  // P0881
  "TCM Power Input Signal Low",  // P0882
  "TCM Power Input Signal High",  // P0883
  "TCM Power Input Signal Intermittent",  // P0884
  "TCM Power Relay Control Circuit/Open",  // P0885
  "TCM Power Relay Control Circuit Low",  // P0886
  "TCM Power Relay Control Circuit High",  // P0887
  "TCM Power Relay Sense Circuit",  // P0888
  "TCM Power Relay Sense Circuit Range/Performance",  // P0889
  "TCM Power Relay Sense Circuit Low",  // P0890
  "TCM Power Relay Sense Circuit High",  // P0891
  "TCM Power Relay Sense Circuit Intermittent",  // P0892
  "Multiple Gears Engaged",  // P0893
  "Transmission Component Slipping",  // P0894
  "Shift Time Too Short",  // P0895
  "Shift Time Too Long",  // P0896
  "Actuator Circuit/Open",  // P0900
  "Actuator Circuit Range/Performance",  // P0901
  "Actuator Circuit Low",  // P0902
  "Control Solenoid A Control Circuit Low",  // P0962
  "Control Solenoid A Control Circuit High",  // P0963
  "Control Solenoid B Control Circuit/Open",  // P0964
  "Control Solenoid B Control Circuit Range/Performance",  // P0965
  "Control Solenoid B Control Circuit Low",  // P0966
  "Control Solenoid B Control Circuit High",  // P0967
  "Control Solenoid C Control Circuit Range/Performance",  // P0969
  "Fluid Pressure Sensor/Switch F Circuit Range/Performance",  // P0993
  "Fluid Pressure Sensor/Switch F Circuit High",  // P0995
  "Battery Pack Over Temperature",  // P0A7E
  "Battery Pack Deterioration",  // P0A7F
  "Control Module Drive Motor/Generator - Engine Speed Sensor Performance",  // P0C2F
  "NOx Adsorber Efficiency Below Threshold Bank 1",  // P2000
  "NOx Adsorber Efficiency Below Threshold Bank 2",  // P2001
  "Diesel Particulate Filter Efficiency Below Threshold Bank 1",  // P2002
  "Diesel Particulate Filter Efficiency Below Threshold Bank 2",  // P2003
  "Intake Manifold Runner Control Stuck Open Bank 1",  // P2004
  "Intake Manifold Runner Control Stuck Open Bank 2",  // P2005
  "Intake Manifold Runner Control Stuck Closed Bank 1",  // P2006
  "Intake Manifold Runner Control Stuck Closed Bank 2",  // P2007
  "Intake Manifold Runner Control Circuit/Open Bank 1",  // P2008
  "Intake Manifold Runner Control Circuit Low Bank 1",  // P2009
  "Intake Manifold Runner Performance Bank 1",  // P200A
  "Intake Manifold Runner Performance Bank 2",  // P200B
  "Diesel Particulate Filter Over Temperature Bank 1",  // P200C
  "Diesel Particulate Filter Over Temperature Bank 2",  // P200D
  "Catalyst System Over Temperature Bank 1",  // P200E
  "Catalyst System Over Temperature Bank 2",  // P200F
  "Intake Manifold Runner Control Circuit High Bank 1",  // P2010
  "Intake Manifold Runner Control Circuit/Open Bank 2",  // P2011
  "Intake Manifold Runner Control Circuit Low Bank 2",  // P2012
  "Intake Manifold Runner Control Circuit High Bank 2",  // P2013
  "Intake Manifold Runner Position Sensor/Switch Circuit Bank 1",  // P2014
  "Intake Manifold Runner Position Sensor/Switch Circuit Range/Performance Bank 1",  // P2015
  "Intake Manifold Runner Position Sensor/Switch Circuit Low Bank 1",  // P2016
  "Intake Manifold Runner Position Sensor/Switch Circuit High Bank 1",  // P2017
  "Intake Manifold Runner Position Sensor/Switch Circuit Intermittent Bank 1",  // P2018
  "Intake Manifold Runner Position Sensor/Switch Circuit Bank 2",  // P2019
  "Injection Valve Circuit Range/Performance Bank 2 Unit 1",  // P201A
  "Intake Manifold Runner Position Sensor/Switch Circuit Range/Performance Bank 2",  // P2020
  "Intake Manifold Runner Position Sensor/Switch Circuit Low Bank 2",  // P2021
  "Intake Manifold Runner Position Sensor/Switch Circuit High Bank 2",  // P2022
  "Intake Manifold Runner Position Sensor/Switch Circuit Intermittent Bank 2",  // P2023
  "Evaporative Emissions (EVAP) Fuel Vapor Temperature Sensor Circuit",  // P2024
  "Evaporative Emissions (EVAP) Fuel Vapor Temperature Sensor Performance",  // P2025
  "Evaporative Emissions (EVAP) Fuel Vapor Temperature Sensor Circuit Low Voltage",  // P2026
  "Evaporative Emissions (EVAP) Fuel Vapor Temperature Sensor Circuit High Voltage",  // P2027
  "Evaporative Emissions (EVAP) Fuel Vapor Temperature Sensor Circuit Intermittent",  // P2028
  "Fired Heater Disabled",  // P2029
  "Tank Heater Control Circuit/Open",  // P202A
  "Tank Heater Control Circuit Low",  // P202B
  "Tank Heater Control Circuit High",  // P202C
  "Leakage",  // P202D
  "Injection Valve Circuit Range/Performance Bank 1 Unit 1",  // P202E
  "Fired Heater Performance",  // P2030
  "Exhaust Gas Temperature Sensor Circuit Bank 1 Sensor 2",  // P2031
  "Exhaust Gas Temperature Sensor Circuit Low Bank 1 Sensor 2",  // P2032
  "Exhaust Gas Temperature Sensor Circuit High Bank 1 Sensor 2",  // P2033
  "Exhaust Gas Temperature Sensor Circuit Bank 2 Sensor 2",  // P2034
  "Exhaust Gas Temperature Sensor Circuit Low Bank 2 Sensor 2",  // P2035
  "Exhaust Gas Temperature Sensor Circuit High Bank 2 Sensor 2",  // P2036
  "Injection Air Pressure Sensor A Circuit",  // P2037
  "Injection Air Pressure Sensor A Circuit Range/Performance",  // P2038
  "Injection Air Pressure Sensor A Circuit Low",  // P2039
  "Reductant Level Sensor Circuit",  // P203A
  "Reductant Level Sensor Circuit Range/Performance",  // P203B
  "Reductant Level Sensor Circuit Low",  // P203C
  "Reductant Level Sensor Circuit High",  // P203D
  "Reductant Level Sensor Circuit Intermittent/Erratic",  // P203E
  "Reductant Level Too Low",  // P203F
  "Injection Air Pressure Sensor A Circuit High",  // P2040
  "Injection Air Pressure Sensor A Circuit Intermittent",  // P2041
  "Temperature Sensor Circuit",  // P2042
  "Temperature Sensor Circuit Range/Performance",  // P2043
  "Temperature Sensor Circuit Low",  // P2044
  "Temperature Sensor Circuit High",  // P2045
  "Temperature Sensor Circuit Intermittent",  // P2046
  "Reductant Injection Valve Circuit/Open Bank 1 Unit 1",  // P2047
  "Reductant Injection Valve Circuit Low Bank 1 Unit 1",  // P2048
  "Reductant Injection Valve Circuit High Bank 1 Unit 1",  // P2049
  "Pressure Sensor Circuit",  // P204A
  "Pressure Sensor Circuit Range/Performance",  // P204B
  "Pressure Sensor Circuit Low",  // P204C
  "Pressure Sensor Circuit High",  // P204D
  "Pressure Sensor Circuit Intermittent/Erratic",  // P204E
  "System Performance Bank 1",  // P204F
  "Reductant Injection Valve Circuit/Open Bank 2 Unit 1",  // P2050
  "Reductant Injection Valve Circuit Low Bank 2 Unit 1",  // P2051
  "Reductant Injection Valve Circuit High Bank 2 Unit 1",  // P2052
  "Reductant Injection Valve Circuit/Open Bank 1 Unit 2",  // P2053
  "Reductant Injection Valve Circuit Low Bank 1 Unit 2",  // P2054
  "Reductant Injection Valve Circuit High Bank 1 Unit 2",  // P2055
  "Reductant Injection Valve Circuit/Open Bank 2 Unit 2",  // P2056
  "Reductant Injection Valve Circuit Low Bank 2 Unit 2",  // P2057
  "Reductant Injection Valve Circuit High Bank 2 Unit 2",  // P2058
  "Injection Air Pump Control Circuit/Open",  // P2059
  "Tank Temperature Sensor Circuit",  // P205A
  "Tank Temperature Sensor Circuit Range/Performance",  // P205B
  "Tank Temperature Sensor Circuit Low",  // P205C
  "Tank Temperature Sensor Circuit High",  // P205D
  "Tank Temperature Sensor Circuit Intermittent/Erratic",  // P205E
  "System Performance Bank 2",  // P205F
  "Injection Air Pump Control Circuit Low",  // P2060
  "Injection Air Pump Control Circuit High",  // P2061
  "Fuel Level Sensor B Circuit",  // P2065
  "Fuel Level Sensor B Circuit Performance",  // P2066
  "Fuel Level Sensor B Circuit Low",  // P2067
  "Fuel Level Sensor B Circuit High",  // P2068
  "Fuel Level Sensor B Circuit Intermittent",  // P2069
  "Manifold Tuning (IMT) Valve Stuck Open Bank 2",  // P206E
  "Manifold Tuning (IMT) Valve Stuck Closed Bank 2",  // P206F
  "Manifold Tuning (IMT) Valve Stuck Open Bank 1",  // P2070
  "Manifold Tuning (IMT) Valve Stuck Closed Bank 1",  // P2071
  "Exhaust Gas Temperature Sensor Circuit Range/Performance Bank 1 Sensor 1",  // P2080
  "Exhaust Gas Temperature Sensor Circuit Intermittent Bank 1 Sensor 1",  // P2081
  "Exhaust Gas Temperature Sensor Circuit Range/Performance Bank 2 Sensor 1",  // P2082
  "Exhaust Gas Temperature Sensor Circuit Intermittent Bank 2 Sensor 1",  // P2083
  "Exhaust Gas Temperature Sensor Circuit Range/Performance Bank 1 Sensor 2",  // P2084
  "Exhaust Gas Temperature Sensor Circuit Intermittent Bank 1 Sensor 2",  // P2085
  "Exhaust Gas Temperature Sensor Circuit Range/Performance Bank 2 Sensor 2",  // P2086
  "Exhaust Gas Temperature Sensor Circuit Intermittent Bank 2 Sensor 2",  // P2087
  "A Camshaft Position Actuator Control Circuit Low Bank 1",  // P2088
  "A Camshaft Position Actuator Control Circuit High Bank 1",  // P2089
  "B Camshaft Position Actuator Control Circuit Low Bank 1",  // P2090
  "B Camshaft Position Actuator Control Circuit High Bank 1",  // P2091
  "A Camshaft Position Actuator Control Circuit Low Bank 2",  // P2092
  "A Camshaft Position Actuator Control Circuit High Bank 2",  // P2093
  "B Camshaft Position Actuator Control Circuit Low Bank 2",  // P2094
  "B Camshaft Position Actuator Control Circuit High Bank 2",  // P2095
  "Post Catalyst Fuel Trim System Too Lean Bank 1",  // P2096
  "Post Catalyst Fuel Trim System Too Rich Bank 1",  // P2097
  "Post Catalyst Fuel Trim System Too Lean Bank 2",  // P2098
  "Post Catalyst Fuel Trim System Too Rich Bank 2",  // P2099
  "Injection Air Pressure Sensor B Circuit",  // P209A
  "Injection Air Pressure Sensor B Circuit Range/Performance",  // P209B
  "Reductant Injection Air Pressure Sensor B Circuit Low",  // P209C
  "Reductant Injection Air Pressure Sensor B Circuit High",  // P209D
  "Reductant Injection Air Pressure SensorA / BCorrelation",  // P209E
  "Reductant Purge Control Valve Circuit /Open",  // P20A0
  "Reductant Purge Control Valve Performance",  // P20A1
  "Reductant Purge Control Valve Circuit Low",  // P20A2
  "Reductant Purge Control Valve Circuit High",  // P20A3
  "Reductant Purge Control Valve Stuck Open",  // P20A4
  "Reductant Purge Control Valve Stuck Closed",  // P20A5
  "Reductant Heater A Control Circuit/Open",  // P20B9
  "Reductant Heater A Control Circuit Performance",  // P20BA
  "Reductant Heater A Control Circuit Low",  // P20BB
  "Reductant Heater A Control Circuit High",  // P20BC
  "Reductant Heater B Control Circuit/Open",  // P20BD
  "Reductant Heater B Control Circuit Performance",  // P20BE
  "Reductant Heater B Control Circuit Low",  // P20BF
  "Reductant Heater B Control Circuit High",  // P20C0
  "Reductant Heater C Control Circuit/Open",  // P20C1
  "Reductant Heater C Control Circuit Performance",  // P20C2
  "Reductant Heater C Control Circuit Low",  // P20C3
  "Reductant Heater C Control Circuit High",  // P20C4
  "Reductant Heater D Control Circuit/Open",  // P20C5
  "Reductant Heater D Control Circuit Performance",  // P20C6
  "Reductant Heater D Control Circuit Low",  // P20C7
  "Reductant Heater D Control Circuit High",  // P20C8
  "Aftertreatment Fuel Injector A Control Circuit/Open",  // P20CB
  "Aftertreatment Fuel Injector A Control Performance",  // P20CC
  "Aftertreatment Fuel Injector A Control Circuit Low",  // P20CD
  "Aftertreatment Fuel Injector A Control Circuit High",  // P20CE
  "Aftertreatment Fuel Injector A Stuck Open",  // P20CF
  "Aftertreatment Fuel Injector A Stuck Closed",  // P20D0
  "Aftertreatment Fuel Injector B Control Circuit/Open",  // P20D1
  "Aftertreatment Fuel Injector B Control Performance",  // P20D2
  "Aftertreatment Fuel Injector B Control Circuit Low",  // P20D3
  "Aftertreatment Fuel Injector B Control Circuit High",  // P20D4
  "Aftertreatment Fuel Injector B Stuck Open",  // P20D5
  "Aftertreatment Fuel Injector B Stuck Closed",  // P20D6
  "Aftertreatment Fuel Supply Control Circuit/Open",  // P20D7
  "Aftertreatment Fuel Supply Control Performance",  // P20D8
  "Aftertreatment Fuel Supply Control Circuit Low",  // P20D9
  "Aftertreatment Fuel Supply Control Circuit High",  // P20DA
  "Aftertreatment Fuel Supply Control Stuck Open",  // P20DB
  "Aftertreatment Fuel Supply Control Stuck Closed",  // P20DC
  "Aftertreatment Fuel Pressure Sensor Circuit",  // P20DD
  "Aftertreatment Fuel Pressure Sensor Circuit Range/Performance",  // P20DE
  "Aftertreatment Fuel Pressure Sensor Circuit Low",  // P20DF
  "Aftertreatment Fuel Pressure Sensor Circuit High",  // P20E0
  "Aftertreatment Fuel Pressure Sensor Circuit Intermittent/Erratic",  // P20E1
  "Injection Air Pressure Too Low",  // P20E6
  "Injection Air Pressure Too High",  // P20E7
  "SCR NOx Catalyst - Over Temperature Bank 1",  // P20EC
  "SCR NOx Pre-Catalyst - Over Temperature Bank 1",  // P20ED
  "SCR NOx Catalyst Efficiency Below Threshold Bank 1",  // P20EE
  "SCR NOx Pre- Catalyst Efficiency Below Threshold Bank 1",  // P20EF
  "SCR NOx Catalyst - Over Temperature Bank 2",  // P20F0
  "SCR NOx Pre-Catalyst - Over Temperature Bank 2",  // P20F1
  "SCR NOx Catalyst Efficiency Below Threshold Bank 2",  // P20F2
  "SCR NOx Pre- Catalyst Efficiency Below Threshold Bank 2",  // P20F3
  "Injection Valve Stuck Open Bank 1 Unit 1",  // P20F6
  "Injection Valve Stuck Open Bank 2 Unit 1",  // P20F7
  "Actuator A Control Motor Circuit/Open",  // P2100
  "Actuator A Control Motor Circuit Range/Performance",  // P2101
  "Actuator A Control Motor Circuit Low",  // P2102
  "Actuator A Control Motor Circuit High",  // P2103
  "Actuator Control System - Forced Idle",  // P2104
  "Actuator Control System - Forced Engine Shutdown",  // P2105
  "Actuator Control Module Processor",  // P2107
  "Actuator Control Module Performance",  // P2108
  "Actuator B Control Motor Circuit/Open",  // P210A
  "Actuator B Control Motor Circuit Low",  // P210C
  "Actuator B Control Motor Circuit High",  // P210D
  "Actuator Control System - Forced Limited RPM",  // P2110
  "Actuator Control System - Stuck Open",  // P2111
  "Actuator Control System - Stuck Closed",  // P2112
  "Actuator Control Motor Current Range/Performance",  // P2118
  "Position Sensor/Switch G Circuit",  // P212A
  "Position Sensor/Switch G Circuit High",  // P212D
  "Throttle/Pedal Pos Sensor/Switch A / B Voltage Correlation",  // P2135
  "Throttle/Pedal Pos Sensor/Switch A / C Voltage Correlation",  // P2136
  "Throttle/Pedal Pos Sensor/Switch B / C Voltage Correlation",  // P2137
  "Throttle/Pedal Pos Sensor/Switch D / E Voltage Correlation",  // P2138
  "Throttle/Pedal Pos Sensor/Switch D / F Voltage Correlation",  // P2139
  "Gas Recirculation Throttle Control CircuitB/Open",  // P213A
  "Gas Recirculation Throttle Control Circuit B Range/Performance",  // P213B
  "Throttle/Pedal Pos Sensor/Switch E / F Voltage Correlation",  // P2140
  "Gas Recirculation Throttle Control Circuit A Low",  // P2141
  "Gas Recirculation Throttle Control Circuit A High",  // P2142
  "Gas Recirculation Vent Control Circuit/Open",  // P2143
  "Gas Recirculation Vent Control Circuit Low",  // P2144
  "Gas Recirculation Vent Control Circuit High",  // P2145
  "Injector Group A Supply Voltage Circuit Low",  // P2147
  "Injector Group B Supply Voltage Circuit/Open",  // P2149
  "Injector Group B Supply Voltage Circuit Low",  // P2150
  "Injector Group B Supply Voltage Circuit High",  // P2151
  "Injector Group C Supply Voltage Circuit Low",  // P2153
  "Injector Group C Supply Voltage Circuit High",  // P2154
  "Speed Sensor B Range/Performance",  // P2159
  "Speed - Output Shaft Speed Correlation",  // P215B
  "Speed Sensor B Circuit Low",  // P2160
  "Injector Group E Supply Voltage Circuit High",  // P216C
  "Injector Group F Supply Voltage Circuit Low",  // P216E
  "Injector Group F Supply Voltage Circuit High",  // P216F
  "Actuator Control System - Sudden High Air Flow Detected",  // P2172
  "Actuator Control System - High Air Flow Detected",  // P2173
  "Actuator Control System - Sudden Low Air Flow Detected",  // P2174
  "Actuator Control System - Low Air Flow Detected",  // P2175
  "System Too Lean Off Idle Bank 1",  // P2177
  "System Too Rich Off Idle Bank 1",  // P2178
  "System Too Lean Off Idle Bank 2",  // P2179
  "Injector Group G Supply Voltage Circuit Low",  // P217B
  "Injector Group G Supply Voltage Circuit High",  // P217C
  "Injector Group H Supply Voltage Circuit/Open",  // P217D
  "Injector Group H Supply Voltage Circuit Low",  // P217E
  "Injector Group H Supply Voltage Circuit High",  // P217F
  "System Too Rich Off Idle Bank 2",  // P2180
  "Cooling System Performance",  // P2181
  "Engine Coolant Temperature Sensor 2 Circuit",  // P2182
  "Engine Coolant Temperature Sensor 2 Circuit Range/Performance",  // P2183
  "Engine Coolant Temperature Sensor 2 Circuit Low",  // P2184
  "Engine Coolant Temperature Sensor 2 Circuit High",  // P2185
  "Engine Coolant Temperature Sensor 2 Circuit Interm/Erratic",  // P2186
  "System Too Lean at Idle Bank 1",  // P2187
  "System Too Rich at Idle Bank 1",  // P2188
  "System Too Lean at Idle Bank 2",  // P2189
  "System Too Rich at Idle Bank 2",  // P2190
  "System Too Lean at Higher Load Bank 1",  // P2191
  "System Too Rich at Higher Load Bank 1",  // P2192
  "System Too Lean at Higher Load Bank 2",  // P2193
  "System Too Rich at Higher Load Bank 2",  // P2194
  "O2 Sensor Signal Stuck Lean Bank 1 Sensor 1",  // P2195
  "O2 Sensor Signal Stuck Rich Bank 1 Sensor 1",  // P2196
  "O2 Sensor Signal Stuck Lean Bank 2 Sensor 1",  // P2197
  "O2 Sensor Signal Stuck Rich Bank 2 Sensor 1",  // P2198
  "Air Temperature Sensor 1/2 Correlation",  // P2199
  "Bank 1 Air/Fuel Ratio Imbalance",  // P219A
  "Bank 2 Air/Fuel Ratio Imbalance",  // P219B
  "Cylinder #1 Imbalance Error",  // P219C
  "Cylinder #2 Imbalance Error",  // P219D
  "Cylinder #3 Imbalance Error",  // P219E
  "Cylinder #4 Imbalance Error",  // P219F
  "Sensor Circuit Bank 1",  // P2200
  "Sensor Circuit Range/Performance Bank 1",  // P2201
  "Sensor Circuit Low Bank 1",  // P2202
  "Sensor Circuit High Bank 1",  // P2203
  "Sensor Circuit Intermittent Bank 1",  // P2204
  "Sensor Heater Control Circuit/Open Bank 1",  // P2205
  "Sensor Heater Control Circuit Low Bank 1",  // P2206
  "Sensor Heater Sense Circuit Range/Performance Bank 1",  // P2209
  "Sensor Heater Sense Circuit High Bank 1",  // P2211
  "Sensor Heater Sense Circuit Intermittent Bank 1",  // P2212
  "Sensor Circuit Bank 2",  // P2213
  "Sensor Circuit Range/Performance Bank 2",  // P2214
  "Sensor Heater Control Circuit Low Bank 2",  // P2219
  "Sensor Heater Sense Circuit Range/Performance Bank 2",  // P2222
  "Sensor Heater Sense Circuit Intermittent Bank 2",  // P2225
  "Pressure Sensor A Circuit",  // P2226
  "Pressure Sensor A Circuit Range/Performance",  // P2227
  "Pressure Sensor B Circuit",  // P222A
  "Pressure Sensor B Circuit Intermittent/Erratic",  // P222E
  "Pressure SensorA / BCorrelation",  // P222F
  "Pressure Sensor A Circuit Intermittent/Erratic",  // P2230
  "Sensor Signal Circuit Shorted to Heater Circuit Bank 1 Sensor 1",  // P2231
  "Sensor Signal Circuit Shorted to Heater Circuit Bank 2 Sensor 1",  // P2234
  "Sensor Signal Circuit Shorted to Heater Circuit Bank 2 Sensor 2",  // P2235
  "Sensor Positive Current Control Circuit/Open Bank 1 Sensor 1",  // P2237
  "Sensor Positive Current Control Circuit Low Bank 2 Sensor 1",  // P2241
  "Sensor Positive Current Control Circuit High Bank 2 Sensor 1",  // P2242
  "Sensor Reference Voltage Circuit/Open Bank 1 Sensor 1",  // P2243
  "Sensor Reference Voltage Performance Bank 1 Sensor 1",  // P2244
  "Sensor Reference Voltage Circuit Low Bank 1 Sensor 1",  // P2245
  "Sensor Reference Voltage Circuit High Bank 1 Sensor 1",  // P2246
  "Sensor Reference Voltage Circuit/Open Bank 2 Sensor 1",  // P2247
  "Sensor Reference Voltage Performance Bank 2 Sensor 1",  // P2248
  "Sensor Reference Voltage Circuit Low Bank 2 Sensor 1",  // P2249
  "Sensor Reference Voltage Circuit High Bank 2 Sensor 1",  // P2250
  "Sensor Negative Current Control Circuit/Open Bank 1 Sensor 1",  // P2251
  "Sensor Negative Current Control Circuit Low Bank 1 Sensor 1",  // P2252
  "Sensor Negative Current Control Circuit High Bank 1 Sensor 1",  // P2253
  "Sensor Negative Current Control Circuit/Open Bank 2 Sensor 1",  // P2254
  "Sensor Negative Current Control Circuit Low Bank 2 Sensor 1",  // P2255
  "Sensor Negative Current Control Circuit High Bank 2 Sensor 1",  // P2256
  "Air Injection System Control A Circuit Low",  // P2257
  "Air Injection System Control A Circuit High",  // P2258
  "Air Injection System Control B Circuit Low",  // P2259
  "Air Injection System Control B Circuit High",  // P2260
  "in Fuel Sensor Circuit Range/Performance",  // P2265
  "in Fuel Sensor Circuit Low",  // P2266
  "in Fuel Sensor Circuit High",  // P2267
  "in Fuel Sensor Circuit Intermittent",  // P2268
  "in Fuel Lamp Control Circuit",  // P226A
  "Sensor Signal Biased/Stuck Rich Bank 1 Sensor 2",  // P2271
  "Sensor Signal Biased/Stuck Rich Bank 2 Sensor 2",  // P2273
  "Sensor Signal Biased/Stuck Lean Bank 1 Sensor 3",  // P2274
  "Flow Restriction/Air Leak Between Air Filter and MAF",  // P2280
  "Control Pressure Sensor Circuit",  // P2283
  "Control Pressure Sensor Circuit Range/Performance",  // P2284
  "Control Pressure Sensor Circuit Intermittent",  // P2287
  "Control Pressure Too High",  // P2288
  "Control Pressure Too High - Engine Off",  // P2289
  "Pressure Regulator 1 Exceeded Control Limits - Pressure Too Low",  // P228C
  "Pressure Regulator 1 Exceeded Learning Limits - Too High",  // P228F
  "Control Pressure Too Low",  // P2290
  "Control Pressure Too Low - Engine Cranking",  // P2291
  "Pressure Regulator 2 Exceeded Control Limits - Pressure Too Low",  // P229A
  "Pressure Regulator 2 Exceeded Learning Limits - Too Low",  // P229C
  "Ignition Coil A Primary Control Circuit Low",  // P2300
  "Ignition Coil A Primary Control Circuit High",  // P2301
  "Ignition Coil A Secondary Circuit",  // P2302
  "Ignition Coil B Primary Control Circuit Low",  // P2303
  "Ignition Coil B Primary Control Circuit High",  // P2304
  "Ignition Coil B Secondary Circuit",  // P2305
  "Ignition Coil C Primary Control Circuit Low",  // P2306
  "Ignition Coil C Primary Control Circuit High",  // P2307
  "Ignition Coil C Secondary Circuit",  // P2308
  "Ignition Coil D Primary Control Circuit Low",  // P2309
  "Ignition Coil D Primary Control Circuit High",  // P2310
  "Ignition Coil D Secondary Circuit",  // P2311
  "Ignition Coil E Primary Control Circuit Low",  // P2312
  "Ignition Coil E Primary Control Circuit High",  // P2313
  "Ignition Coil E Secondary Circuit",  // P2314
  "Ignition Coil F Primary Control Circuit Low",  // P2315
  "Ignition Coil F Primary Control Circuit High",  // P2316
  "Ignition Coil F Secondary Circuit",  // P2317
  "Ignition Coil G Primary Control Circuit Low",  // P2318
  "Ignition Coil G Primary Control Circuit High",  // P2319
  "Ignition Coil G Secondary Circuit",  // P2320
  "Ignition Coil H Primary Control Circuit Low",  // P2321
  "Ignition Coil H Primary Control Circuit High",  // P2322
  "Ignition Coil H Secondary Circuit",  // P2323
  "Ignition Coil I Primary Control Circuit Low",  // P2324
  "Ignition Coil I Primary Control Circuit High",  // P2325
  "Ignition Coil I Secondary Circuit",  // P2326
  "Ignition Coil J Primary Control Circuit Low",  // P2327
  "Ignition Coil J Primary Control Circuit High",  // P2328
  "Ignition Coil J Secondary Circuit",  // P2329
  "Ignition Coil K Primary Control Circuit Low",  // P2330
  "Ignition Coil K Primary Control Circuit High",  // P2331
  "Ignition Coil K Secondary Circuit",  // P2332
  "Ignition Coil L Primary Control Circuit Low",  // P2333
  "Ignition Coil L Primary Control Circuit High",  // P2334
  "Ignition Coil L Secondary Circuit",  // P2335
  "1 Above Knock Threshold",  // P2336
  "2 Above Knock Threshold",  // P2337
  "3 Above Knock Threshold",  // P2338
  "4 Above Knock Threshold",  // P2339
  "5 Above Knock Threshold",  // P2340
  "6 Above Knock Threshold",  // P2341
  "7 Above Knock Threshold",  // P2342
  "8 Above Knock Threshold",  // P2343
  "9 Above Knock Threshold",  // P2344
  "10 Above Knock Threshold",  // P2345
  "11 Above Knock Threshold",  // P2346
  "12 Above Knock Threshold",  // P2347
  "Gas Recirculation Cooling Valve Control Circuit/Open",  // P2425
  "Gas Recirculation Cooling Valve Control Circuit Low",  // P2426
  "Gas Recirculation Cooling Valve Control Circuit High",  // P2427
  "Diesel Particulate Filter Restriction - Ash Accumulation",  // P242F
  "Air Injection System Air Flow/Pressure Sensor Circuit Bank 1",  // P2430
  "Air Injection System Air Flow/Pressure Sensor Circuit Range/Performance Bank 1",  // P2431
  "Air Injection System Air Flow/Pressure Sensor Circuit Low Bank 1",  // P2432
  "Air Injection System Air Flow/Pressure Sensor Circuit High Bank 1",  // P2433
  "Air Injection System Air Flow/Pressure Sensor Circuit Bank 2",  // P2435
  "Air Injection System Air Flow/Pressure Sensor Circuit Low Bank 2",  // P2437
  "Particulate Filter Pressure Sensor A Circuit",  // P2452
  "Particulate Filter Pressure Sensor A Circuit Range/Performance",  // P2453
  "Particulate Filter Pressure Sensor A Circuit Low",  // P2454
  "Particulate Filter Pressure Sensor A Circuit High",  // P2455
  "Particulate Filter Pressure Sensor A Circuit Intermittent/Erratic",  // P2456
  "Gas Recirculation Cooling System Performance",  // P2457
  "Particulate Filter Regeneration Duration",  // P2458
  "Particulate Filter Regeneration Frequency",  // P2459
  "Gas Recirculation Cooler Bypass Control Circuit/Open",  // P245A
  "Gas Recirculation Cooler Bypass Control Circuit Range/Performance",  // P245B
  "Gas Recirculation Cooler Bypass Control Circuit Low",  // P245C
  "Particulate Filter Pressure Sensor B Circuit",  // P245E
  "Particulate Filter Pressure Sensor B Circuit Range/Performance",  // P245F
  "Particulate Filter Pressure Sensor B Circuit High",  // P2461
  "Particulate Filter Pressure Sensor B Circuit Intermittent/Erratic",  // P2462
  "Particulate Filter Restriction - Soot Accumulation",  // P2463
  "Gas Temperature Out of Range Bank 1 Sensor 1",  // P2478
  "Gas Temperature Out of Range Bank 1 Sensor 2",  // P2479
  "Gas Temperature Out of Range Bank 1 Sensor 3",  // P247A
  "Gas Temperature Out of Range Bank 1 Sensor 4",  // P247B
  "Gas Temperature Out of Range Bank 2 Sensor 1",  // P247C
  "Gas Temperature Out of Range Bank 2 Sensor 2",  // P247D
  "Gas Temperature Out of Range Bank 2 Sensor 3",  // P247E
  "Gas Temperature Out of Range Bank 2 Sensor 4",  // P247F
  "Lamp/L-Terminal Circuit Low",  // P2500
  "Lamp/L-Terminal Circuit High",  // P2501
  "Oil Level Sensor Circuit",  // P250A
  "Oil Level Sensor Circuit Range/Performance",  // P250B
  "Oil Level Sensor Circuit Low",  // P250C
  "Oil Level Sensor Circuit Intermittent/Erratic",  // P250E
  "Oil Level Too Low",  // P250F
  "Oil Quality Circuit Intermittent/Erratic",  // P252E
  "Oil Level Too High",  // P252F
  "Sense Circuit/Open",  // P253A
  "Sense Circuit Low",  // P253C
  "Sense Circuit High",  // P253D
  "Sense Circuit Intermittent/Erratic",  // P253E
  "Oil Deteriorated",  // P253F
  "Pressure Fuel System Sensor Circuit Range/Performance",  // P2540
  "Pressure Fuel System Sensor Circuit High",  // P2542
  "Pressure Fuel System Sensor Circuit Intermittent",  // P2543
  "Speed Selector Sensor/Switch 1 Circuit/Open",  // P254A
  "Speed Selector Sensor/Switch 1 Range/Performance",  // P254B
  "Speed Selector Sensor/Switch 1 Circuit Low",  // P254C
  "Coolant Level Sensor/Switch Circuit",  // P2556
  "Coolant Level Sensor/Switch Circuit Low",  // P2558
  "Speed Selector Sensor/Switch 2 Circuit High",  // P255D
  "Speed Selector Sensor/Switch 2 Circuit Intermittent/Erratic",  // P255E
  "Coolant Level Low",  // P2560
  "Boost Control Position Sensor A Circuit Range/Performance",  // P2563
  "Boost Control Position Sensor A Circuit Low",  // P2564
  "Boost Control Position Sensor A Circuit Intermittent",  // P2566
  "Boost Control Position Sensor B Circuit",  // P2586
  "Boost Control Position Sensor B Circuit Low",  // P2588
  "Turbocharger Boost Control Position Sensor B Circuit High",  // P2589
  "Boost Control Position Sensor B Circuit Intermittent/Erratic",  // P2590
  "Pump A Control Circuit/Open",  // P2600
  "Pump A Control Circuit Range/Performance",  // P2601
  "Pump A Control Circuit Low",  // P2602
  "Pump A Control Circuit High",  // P2603
  "Air Heater A Circuit Range/Performance",  // P2604
  "Air Heater B Circuit/Open",  // P2605
  "Air Heater B Circuit Range/Performance",  // P2606
  "Air Heater B Circuit Low",  // P2607
  "Air Heater System Performance",  // P2609
  "Control Circuit /Open",  // P260A
  "Control Circuit Low",  // P260B
  "Engaged Lamp Control Circuit",  // P260D
  "Pump B Control Circuit/Open",  // P261A
  "Pump B Control Circuit Range/Performance",  // P261B
  "Pump B Control Circuit Low",  // P261C
  "Pump B Control Circuit High",  // P261D
  "Sensor Pumping Current Trim Circuit/Open Bank 1 Sensor 1",  // P2626
  "Sensor Pumping Current Trim Circuit Low Bank 1 Sensor 1",  // P2627
  "Sensor Pumping Current Trim Circuit High Bank 1 Sensor 1",  // P2628
  "Sensor Pumping Current Trim Circuit Low Bank 2 Sensor 1",  // P2630
  "Sensor Pumping Current Trim Circuit High Bank 2 Sensor 1",  // P2631
  "Pump B Control Circuit /Open",  // P2632
  "Pump B Control Circuit Low",  // P2633
  "Pump B Control Circuit High",  // P2634
  "Supply Voltage B Circuit /Open",  // P2669
  "Supply Voltage B Circuit High",  // P2671
  "Supply Voltage C Circuit/Open",  // P2684
  "Supply Voltage C Circuit Low",  // P2685
  "Supply Voltage C Circuit High",  // P2686
  "Friction Element A Apply Time Range/Performance",  // P2700
  "Friction Element B Apply Time Range/Performance",  // P2701
  "Friction Element D Apply Time Range/Performance",  // P2703
  "Friction Element E Apply Time Range/Performance",  // P2704
  "Friction Element F Apply Time Range/Performance",  // P2705
  "Solenoid F Malfunction",  // P2706
  "Solenoid F Performance/Stuck Off",  // P2707
  "Solenoid F Stuck On",  // P2708
  "Solenoid F Electrical",  // P2709
  "Control Solenoid D Performance/Stuck Off",  // P2714
  "Control Solenoid D Stuck On",  // P2715
  "Control Solenoid D Electrical",  // P2716
  "Control Solenoid D Intermittent",  // P2717
  "Control Solenoid D Control Circuit/Open",  // P2718
  "Control Solenoid D Control Circuit Range/Performance",  // P2719
  "Control Solenoid D Control Circuit Low",  // P2720
  "Control Solenoid D Control Circuit High",  // P2721
  "Control SolenoidE",  // P2722
  "Control Solenoid E Performance/Stuck Off",  // P2723
  "Control Solenoid E Stuck On",  // P2724
  "Control Solenoid E Electrical",  // P2725
  "Control Solenoid E Intermittent",  // P2726
  "Control Solenoid E Control Circuit/Open",  // P2727
  "Control Solenoid E Control Circuit Range/Performance",  // P2728
  "Control Solenoid E Control Circuit Low",  // P2729
  "Control Solenoid E Control Circuit High",  // P2730
  "Control SolenoidF",  // P2731
  "Control Solenoid F Performance/Stuck Off",  // P2732
  "Control Solenoid F Stuck On",  // P2733
  "Control Solenoid F Electrical",  // P2734
  "Control Solenoid F Intermittent",  // P2735
  "Control Solenoid F Control Circuit Range/Performance",  // P2737
  "Control Solenoid F Control Circuit Low",  // P2738
  "Control Solenoid F Control Circuit High",  // P2739
  "Fluid Temperature Sensor B Circuit",  // P2740
  "Fluid Temperature Sensor B Circuit Range/Performance",  // P2741
  "Fluid Temperature Sensor B Circuit High",  // P2743
  "Fluid Temperature Sensor B Circuit Intermittent",  // P2744
  "Shaft Speed Sensor B Circuit",  // P2745
  "Shaft Speed Sensor B Circuit Intermittent",  // P2748
  "Shaft Speed Sensor C Circuit",  // P2749
  "Shaft Speed Sensor C Circuit Range/Performance",  // P2750
  "Shaft Speed Sensor C Circuit No Signal",  // P2751
  "Shaft Speed Sensor C Circuit Intermittent",  // P2752
  "Converter Clutch Circuit Low",  // P2769
  "Converter Clutch Circuit High",  // P2770
  "Range Sensor B Circuit (PRNDL Input)",  // P2800
  "Range Sensor B Circuit Range/Performance",  // P2801
  "Range Sensor B Circuit Low",  // P2802
  "Range Sensor B Circuit High",  // P2803
  "Range Sensor B Circuit Intermittent",  // P2804
  "Control Solenoid G Performance/Stuck Off",  // P2808
  "Control Solenoid G Stuck On",  // P2809
  "Control Solenoid G Intermittent",  // P2811
  "Control Solenoid G Control Circuit/Open",  // P2812
  "Control Solenoid G Control Circuit Range/Performance",  // P2813
  "Control Solenoid G Control Circuit Low",  // P2814
  "Control Solenoid G Control Circuit High",  // P2815
  "Control SolenoidH",  // P2816
  "Control Solenoid H Performance/Stuck Off",  // P2817
  "Control Solenoid H Stuck On",  // P2818
  "Control Solenoid H Intermittent",  // P281A
  "Control Solenoid H Control Circuit/Open",  // P281B
  "Control Solenoid H Control Circuit Range/Performance",  // P281C
  "Control Solenoid H Control Circuit Low",  // P281D
  "Control SolenoidJ",  // P281F
  "Control Solenoid J Performance/Stuck Off",  // P2820
  "Control Solenoid J Stuck On",  // P2821
  "Control Solenoid J Electrical",  // P2822
  "Control Solenoid J Intermittent",  // P2823
  "Control Solenoid J Control Circuit/Open",  // P2824
  "Control Solenoid J Control Circuit Range/Performance",  // P2825
  "Control Solenoid J Control Circuit Low",  // P2826
  "Control Solenoid J Control Circuit High",  // P2827
  "Control SolenoidK",  // P2828
  "Control Solenoid K Performance/Stuck Off",  // P2829
  "Control Solenoid K Stuck On",  // P282A
  "Control Solenoid K Electrical",  // P282B
  "Control Solenoid K Intermittent",  // P282C
  "Control Solenoid K Control Circuit/Open",  // P282D
  "Control Solenoid K Control Circuit Range/Performance",  // P282E
  "Control Solenoid K Control Circuit Low",  // P282F
  "Control Solenoid K Control Circuit High",  // P2830
  "Sensor Circuit Range/Performance Bank 1 Sensor 3",  // P2A02
  "Sensor Circuit Range/Performance Bank 2 Sensor 1",  // P2A03
  "Sensor Circuit Range/Performance Bank 2 Sensor 2",  // P2A04
  "Sensor Circuit Range/Performance Bank 2 Sensor 3",  // P2A05
  "Exceedence - Deactivation of EGR",  // P2BAC
  "Cylinder Deactivation System Bank 1",  // P3400
  "Cylinder 1 Deactivation/Intake Valve Control Circuit/Open",  // P3401
  "Cylinder 1 Deactivation/Intake Valve Control Circuit Performance",  // P3402
  "Cylinder 1 Deactivation/Intake Valve Control Circuit Low",  // P3403
  "Cylinder 1 Deactivation/Intake Valve Control Circuit High",  // P3404
  "Cylinder 1 Exhaust Valve Control Circuit/Open",  // P3405
  "Cylinder 1 Exhaust Valve Control Circuit Performance",  // P3406
  "Cylinder 1 Exhaust Valve Control Circuit Low",  // P3407
  "Cylinder 1 Exhaust Valve Control Circuit High",  // P3408
  "Cylinder 2 Deactivation/Intake Valve Control Circuit/Open",  // P3409
  "Cylinder 2 Deactivation/Intake Valve Control Circuit Performance",  // P3410
  "Cylinder 2 Deactivation/Intake Valve Control Circuit Low",  // P3411
  "Cylinder 2 Deactivation/Intake Valve Control Circuit High",  // P3412
  "Cylinder 2 Exhaust Valve Control Circuit/Open",  // P3413
  "Cylinder 2 Exhaust Valve Control Circuit Performance",  // P3414
  "Cylinder 2 Exhaust Valve Control Circuit Low",  // P3415
  "Cylinder 2 Exhaust Valve Control Circuit High",  // P3416
  "Cylinder 3 Deactivation/Intake Valve Control Circuit/Open",  // P3417
  "Cylinder 3 Deactivation/Intake Valve Control Circuit Performance",  // P3418
  "Cylinder 3 Deactivation/Intake Valve Control Circuit Low",  // P3419
  "Cylinder 3 Deactivation/Intake Valve Control Circuit High",  // P3420
  "Cylinder 3 Exhaust Valve Control Circuit/Open",  // P3421
  "Cylinder 3 Exhaust Valve Control Circuit Performance",  // P3422
  "Cylinder 3 Exhaust Valve Control Circuit Low",  // P3423
  "Cylinder 3 Exhaust Valve Control Circuit High",  // P3424
  "Cylinder 4 Deactivation/Intake Valve Control Circuit/Open",  // P3425
  "Cylinder 4 Deactivation/Intake Valve Control Circuit Performance",  // P3426
  "Cylinder 4 Deactivation/Intake Valve Control Circuit Low",  // P3427
  "Cylinder 4 Deactivation/Intake Valve Control Circuit High",  // P3428
  "Cylinder 4 Exhaust Valve Control Circuit/Open",  // P3429
  "Cylinder 4 Exhaust Valve Control Circuit Performance",  // P3430
  "Cylinder 4 Exhaust Valve Control Circuit Low",  // P3431
  "Cylinder 4 Exhaust Valve Control Circuit High",  // P3432
  "Cylinder 5 Deactivation/Intake Valve Control Circuit/Open",  // P3433
  "Cylinder 5 Deactivation/Intake Valve Control Circuit Performance",  // P3434
  "Cylinder 5 Deactivation/Intake Valve Control Circuit Low",  // P3435
  "Cylinder 5 Deactivation/Intake Valve Control Circuit High",  // P3436
  "Cylinder 5 Exhaust Valve Control Circuit/Open",  // P3437
  "Cylinder 5 Exhaust Valve Control Circuit Performance",  // P3438
  "Cylinder 5 Exhaust Valve Control Circuit Low",  // P3439
  "Cylinder 5 Exhaust Valve Control Circuit High",  // P3440
  "Cylinder 6 Deactivation/Intake Valve Control Circuit/Open",  // P3441
  "Cylinder 6 Deactivation/Intake Valve Control Circuit Performance",  // P3442
  "Cylinder 6 Deactivation/Intake Valve Control Circuit Low",  // P3443
  "Cylinder 6 Deactivation/Intake Valve Control Circuit High",  // P3444
  "Cylinder 6 Exhaust Valve Control Circuit/Open",  // P3445
  "Cylinder 6 Exhaust Valve Control Circuit Performance",  // P3446
  "Cylinder 6 Exhaust Valve Control Circuit Low",  // P3447
  "Cylinder 6 Exhaust Valve Control Circuit High",  // P3448
  "Cylinder 7 Deactivation/Intake Valve Control Circuit/Open",  // P3449
  "Cylinder 7 Deactivation/Intake Valve Control Circuit Performance",  // P3450
  "Cylinder 7 Deactivation/Intake Valve Control Circuit Low",  // P3451
  "Cylinder 7 Deactivation/Intake Valve Control Circuit High",  // P3452
  "Cylinder 7 Exhaust Valve Control Circuit/Open",  // P3453
  "Cylinder 7 Exhaust Valve Control Circuit Performance",  // P3454
  "Cylinder 7 Exhaust Valve Control Circuit Low",  // P3455
  "Cylinder 7 Exhaust Valve Control Circuit High",  // P3456
  "Cylinder 8 Deactivation/Intake Valve Control Circuit/Open",  // P3457
  "Cylinder 8 Deactivation/Intake Valve Control Circuit Performance",  // P3458
  "Cylinder 8 Deactivation/Intake Valve Control Circuit Low",  // P3459
  "Cylinder 8 Deactivation/Intake Valve Control Circuit High",  // P3460
  "Cylinder 8 Exhaust Valve Control Circuit/Open",  // P3461
  "Cylinder 8 Exhaust Valve Control Circuit Performance",  // P3462
  "Cylinder 8 Exhaust Valve Control Circuit Low",  // P3463
  "Cylinder 8 Exhaust Valve Control Circuit High",  // P3464
  "Cylinder 9 Deactivation/Intake Valve Control Circuit/Open",  // P3465
  "Cylinder 9 Deactivation/Intake Valve Control Circuit Performance",  // P3466
  "Cylinder 9 Deactivation/Intake Valve Control Circuit Low",  // P3467
  "Cylinder 9 Deactivation/Intake Valve Control Circuit High",  // P3468
  "Cylinder 9 Exhaust Valve Control Circuit/Open",  // P3469
  "Cylinder 9 Exhaust Valve Control Circuit Performance",  // P3470
  "Cylinder 9 Exhaust Valve Control Circuit Low",  // P3471
  "Cylinder 9 Exhaust Valve Control Circuit High",  // P3472
  "Cylinder 10 Deactivation/Intake Valve Control Circuit/Open",  // P3473
  "Cylinder 10 Deactivation/Intake Valve Control Circuit Performance",  // P3474
  "Cylinder 10 Deactivation/Intake Valve Control Circuit Low",  // P3475
  "Cylinder 10 Deactivation/Intake Valve Control Circuit High",  // P3476
  "Cylinder 10 Exhaust Valve Control Circuit/Open",  // P3477
  "Cylinder 10 Exhaust Valve Control Circuit Performance",  // P3478
  "Cylinder 10 Exhaust Valve Control Circuit Low",  // P3479
  "Cylinder 10 Exhaust Valve Control Circuit High",  // P3480
  "Cylinder 11 Deactivation/Intake Valve Control Circuit/Open",  // P3481
  "Cylinder 11 Deactivation/Intake Valve Control Circuit Performance",  // P3482
  "Cylinder 11 Deactivation/Intake Valve Control Circuit Low",  // P3483
  "Cylinder 11 Deactivation/Intake Valve Control Circuit High",  // P3484
  "Cylinder 11 Exhaust Valve Control Circuit/Open",  // P3485
  "Cylinder 11 Exhaust Valve Control Circuit Performance",  // P3486
  "Cylinder 11 Exhaust Valve Control Circuit Low",  // P3487
  "Cylinder 11 Exhaust Valve Control Circuit High",  // P3488
  "Cylinder 12 Deactivation/Intake Valve Control Circuit/Open",  // P3489
  "Cylinder 12 Deactivation/Intake Valve Control Circuit Performance",  // P3490
  "Cylinder 12 Deactivation/Intake Valve Control Circuit Low",  // P3491
  "Cylinder 12 Deactivation/Intake Valve Control Circuit High",  // P3492
  "Cylinder 12 Exhaust Valve Control Circuit/Open",  // P3493
  "Cylinder 12 Exhaust Valve Control Circuit Performance",  // P3494
  "Cylinder 12 Exhaust Valve Control Circuit Low",  // P3495
  "Cylinder 12 Exhaust Valve Control Circuit High",  // P3496
  "Cylinder Deactivation System Bank 2",  // P3497
};
