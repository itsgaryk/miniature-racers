/* geometry.c -- vectors, matrices, projection, lights */

#include <string.h>
#include <windows.h>
#include "hud.h"
#include "geometry.h"
#include "game.h"
#include "racehud.h"
#include "loader.h"
#include "music.h"
#include "raceflow.h"
#include "raster.h"
#include "results.h"
#include "sound.h"
#include "trackobj.h"
#include "view.h"
#include "winmain.h"

// GLOBAL: 0x00471df8
u32 g_471df8[3][8] =
{
    { 128, 32, 32, 128, 32, 32, 128, 16 },
    { 1, 2, 32, 64, 1, 2, 32, 64 },
    { 32, 128, 128, 128, 64, 16, 32, 16 }
};
// GLOBAL: 0x00471e58
s32 g_471e58 = 0;
// GLOBAL: 0x00471e5c
s32 g_471e5c = -1;
// GLOBAL: 0x00471e60
u32 g_471e60 = 0;
// GLOBAL: 0x00471e78
VECTOR g_471e78 = { 0, 0, 0 };
// GLOBAL: 0x00471e90
MATRIX g_471e90 = { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } }, { 0, 0, 0 } };
// GLOBAL: 0x00471eb0
MATRIX g_471eb0 = { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } }, { 0, 0, 0 } };
// GLOBAL: 0x00471ed0
light_t *g_471ed0 = 0;
// GLOBAL: 0x00471ed8
u8 g_471ed8[256] =
{
    8, 7, 6, 6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
// GLOBAL: 0x00471fd8
s32 g_471fd8 = 0;
// GLOBAL: 0x00471fdc
s32 g_471fdc = 160;
// GLOBAL: 0x00471fe0
s32 g_471fe0 = 120;
// GLOBAL: 0x00471fe4
s32 g_471fe4 = 0x1000000;
// GLOBAL: 0x004734d4
s32 g_4734d4 = 0;
// GLOBAL: 0x004734f8
MATRIX g_4734f8 = { { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } }, { 0, 0, 0 } };
// GLOBAL: 0x004756e0
s32 g_4756e0[4096] =
{
     0x10000000,  0x10000006,  0x1000000d,  0x10000013,
     0x10000019,  0x1000001f,  0x10000026,  0x1000002c,
     0x10000032,  0x10000039,   0xfff003f,   0xfff0045,
      0xfff004b,   0xfff0052,   0xfff0058,   0xfff005e,
      0xfff0065,   0xffe006b,   0xffe0071,   0xffe0077,
      0xffe007e,   0xffe0084,   0xffd008a,   0xffd0090,
      0xffd0097,   0xffd009d,   0xffc00a3,   0xffc00aa,
      0xffc00b0,   0xffc00b6,   0xffb00bc,   0xffb00c3,
      0xffb00c9,   0xffa00cf,   0xffa00d6,   0xffa00dc,
      0xff900e2,   0xff900e8,   0xff900ef,   0xff800f5,
      0xff800fb,   0xff80101,   0xff70108,   0xff7010e,
      0xff60114,   0xff6011b,   0xff50121,   0xff50127,
      0xff4012d,   0xff40134,   0xff3013a,   0xff30140,
      0xff20146,   0xff2014d,   0xff10153,   0xff10159,
      0xff0015f,   0xff00166,   0xfef016c,   0xfef0172,
      0xfee0178,   0xfed017f,   0xfed0185,   0xfec018b,
      0xfec0191,   0xfeb0198,   0xfea019e,   0xfea01a4,
      0xfe901aa,   0xfe801b1,   0xfe801b7,   0xfe701bd,
      0xfe601c3,   0xfe601ca,   0xfe501d0,   0xfe401d6,
      0xfe301dc,   0xfe301e3,   0xfe201e9,   0xfe101ef,
      0xfe001f5,   0xfe001fc,   0xfdf0202,   0xfde0208,
      0xfdd020e,   0xfdc0215,   0xfdc021b,   0xfdb0221,
      0xfda0227,   0xfd9022d,   0xfd80234,   0xfd7023a,
      0xfd60240,   0xfd50246,   0xfd5024d,   0xfd40253,
      0xfd30259,   0xfd2025f,   0xfd10265,   0xfd0026c,
      0xfcf0272,   0xfce0278,   0xfcd027e,   0xfcc0284,
      0xfcb028b,   0xfca0291,   0xfc90297,   0xfc8029d,
      0xfc702a3,   0xfc602aa,   0xfc502b0,   0xfc402b6,
      0xfc302bc,   0xfc202c2,   0xfc002c9,   0xfbf02cf,
      0xfbe02d5,   0xfbd02db,   0xfbc02e1,   0xfbb02e8,
      0xfba02ee,   0xfb802f4,   0xfb702fa,   0xfb60300,
      0xfb50306,   0xfb4030d,   0xfb30313,   0xfb10319,
      0xfb0031f,   0xfaf0325,   0xfae032b,   0xfac0332,
      0xfab0338,   0xfaa033e,   0xfa80344,   0xfa7034a,
      0xfa60350,   0xfa50356,   0xfa3035d,   0xfa20363,
      0xfa10369,   0xf9f036f,   0xf9e0375,   0xf9c037b,
      0xf9b0381,   0xf9a0388,   0xf98038e,   0xf970394,
      0xf95039a,   0xf9403a0,   0xf9303a6,   0xf9103ac,
      0xf9003b2,   0xf8e03b9,   0xf8d03bf,   0xf8b03c5,
      0xf8a03cb,   0xf8803d1,   0xf8703d7,   0xf8503dd,
      0xf8403e3,   0xf8203e9,   0xf8103ef,   0xf7f03f6,
      0xf7d03fc,   0xf7c0402,   0xf7a0408,   0xf79040e,
      0xf770414,   0xf76041a,   0xf740420,   0xf720426,
      0xf71042c,   0xf6f0432,   0xf6d0438,   0xf6c043e,
      0xf6a0444,   0xf68044b,   0xf670451,   0xf650457,
      0xf63045d,   0xf610463,   0xf600469,   0xf5e046f,
      0xf5c0475,   0xf5a047b,   0xf590481,   0xf570487,
      0xf55048d,   0xf530493,   0xf510499,   0xf50049f,
      0xf4e04a5,   0xf4c04ab,   0xf4a04b1,   0xf4804b7,
      0xf4604bd,   0xf4504c3,   0xf4304c9,   0xf4104cf,
      0xf3f04d5,   0xf3d04db,   0xf3b04e1,   0xf3904e7,
      0xf3704ed,   0xf3504f3,   0xf3304f9,   0xf3104ff,
      0xf2f0505,   0xf2d050b,   0xf2b0511,   0xf290517,
      0xf27051d,   0xf250523,   0xf230529,   0xf21052f,
      0xf1f0534,   0xf1d053a,   0xf1b0540,   0xf190546,
      0xf17054c,   0xf150552,   0xf130558,   0xf11055e,
      0xf0e0564,   0xf0c056a,   0xf0a0570,   0xf080576,
      0xf06057c,   0xf040581,   0xf020587,   0xeff058d,
      0xefd0593,   0xefb0599,   0xef9059f,   0xef705a5,
      0xef405ab,   0xef205b1,   0xef005b6,   0xeee05bc,
      0xeeb05c2,   0xee905c8,   0xee705ce,   0xee405d4,
      0xee205da,   0xee005df,   0xedd05e5,   0xedb05eb,
      0xed905f1,   0xed605f7,   0xed405fd,   0xed20602,
      0xecf0608,   0xecd060e,   0xecb0614,   0xec8061a,
      0xec6061f,   0xec30625,   0xec1062b,   0xebf0631,
      0xebc0637,   0xeba063c,   0xeb70642,   0xeb50648,
      0xeb2064e,   0xeb00654,   0xead0659,   0xeab065f,
      0xea80665,   0xea6066b,   0xea30670,   0xea10676,
      0xe9e067c,   0xe9b0682,   0xe990687,   0xe96068d,
      0xe940693,   0xe910699,   0xe8f069e,   0xe8c06a4,
      0xe8906aa,   0xe8706af,   0xe8406b5,   0xe8106bb,
      0xe7f06c1,   0xe7c06c6,   0xe7906cc,   0xe7706d2,
      0xe7406d7,   0xe7106dd,   0xe6f06e3,   0xe6c06e8,
      0xe6906ee,   0xe6606f4,   0xe6406f9,   0xe6106ff,
      0xe5e0705,   0xe5b070a,   0xe590710,   0xe560715,
      0xe53071b,   0xe500721,   0xe4d0726,   0xe4b072c,
      0xe480732,   0xe450737,   0xe42073d,   0xe3f0742,
      0xe3c0748,   0xe3a074e,   0xe370753,   0xe340759,
      0xe31075e,   0xe2e0764,   0xe2b076a,   0xe28076f,
      0xe250775,   0xe22077a,   0xe1f0780,   0xe1c0785,
      0xe19078b,   0xe160790,   0xe130796,   0xe10079b,
      0xe0d07a1,   0xe0a07a6,   0xe0707ac,   0xe0407b2,
      0xe0107b7,   0xdfe07bd,   0xdfb07c2,   0xdf807c8,
      0xdf507cd,   0xdf207d2,   0xdef07d8,   0xdec07dd,
      0xde907e3,   0xde607e8,   0xde307ee,   0xddf07f3,
      0xddc07f9,   0xdd907fe,   0xdd60804,   0xdd30809,
      0xdd0080e,   0xdcc0814,   0xdc90819,   0xdc6081f,
      0xdc30824,   0xdc0082a,   0xdbc082f,   0xdb90834,
      0xdb6083a,   0xdb3083f,   0xdb00845,   0xdac084a,
      0xda9084f,   0xda60855,   0xda2085a,   0xd9f085f,
      0xd9c0865,   0xd99086a,   0xd95086f,   0xd920875,
      0xd8f087a,   0xd8b087f,   0xd880885,   0xd85088a,
      0xd81088f,   0xd7e0895,   0xd7a089a,   0xd77089f,
      0xd7408a5,   0xd7008aa,   0xd6d08af,   0xd6908b4,
      0xd6608ba,   0xd6208bf,   0xd5f08c4,   0xd5c08c9,
      0xd5808cf,   0xd5508d4,   0xd5108d9,   0xd4e08de,
      0xd4a08e4,   0xd4708e9,   0xd4308ee,   0xd4008f3,
      0xd3c08f8,   0xd3908fe,   0xd350903,   0xd320908,
      0xd2e090d,   0xd2a0912,   0xd270918,   0xd23091d,
      0xd200922,   0xd1c0927,   0xd18092c,   0xd150931,
      0xd110937,   0xd0e093c,   0xd0a0941,   0xd060946,
      0xd03094b,   0xcff0950,   0xcfb0955,   0xcf8095a,
      0xcf4095f,   0xcf00965,   0xced096a,   0xce9096f,
      0xce50974,   0xce10979,   0xcde097e,   0xcda0983,
      0xcd60988,   0xcd2098d,   0xccf0992,   0xccb0997,
      0xcc7099c,   0xcc309a1,   0xcc009a6,   0xcbc09ab,
      0xcb809b0,   0xcb409b5,   0xcb009ba,   0xcac09bf,
      0xca909c4,   0xca509c9,   0xca109ce,   0xc9d09d3,
      0xc9909d8,   0xc9509dd,   0xc9109e2,   0xc8e09e7,
      0xc8a09ec,   0xc8609f1,   0xc8209f6,   0xc7e09fb,
      0xc7a09ff,   0xc760a04,   0xc720a09,   0xc6e0a0e,
      0xc6a0a13,   0xc660a18,   0xc620a1d,   0xc5e0a22,
      0xc5a0a26,   0xc560a2b,   0xc520a30,   0xc4e0a35,
      0xc4a0a3a,   0xc460a3f,   0xc420a44,   0xc3e0a48,
      0xc3a0a4d,   0xc360a52,   0xc320a57,   0xc2e0a5c,
      0xc2a0a60,   0xc260a65,   0xc220a6a,   0xc1e0a6f,
      0xc190a73,   0xc150a78,   0xc110a7d,   0xc0d0a82,
      0xc090a86,   0xc050a8b,   0xc010a90,   0xbfc0a95,
      0xbf80a99,   0xbf40a9e,   0xbf00aa3,   0xbec0aa7,
      0xbe80aac,   0xbe30ab1,   0xbdf0ab5,   0xbdb0aba,
      0xbd70abf,   0xbd20ac3,   0xbce0ac8,   0xbca0acd,
      0xbc60ad1,   0xbc10ad6,   0xbbd0adb,   0xbb90adf,
      0xbb50ae4,   0xbb00ae8,   0xbac0aed,   0xba80af2,
      0xba30af6,   0xb9f0afb,   0xb9b0aff,   0xb970b04,
      0xb920b08,   0xb8e0b0d,   0xb890b11,   0xb850b16,
      0xb810b1b,   0xb7c0b1f,   0xb780b24,   0xb740b28,
      0xb6f0b2d,   0xb6b0b31,   0xb660b36,   0xb620b3a,
      0xb5e0b3e,   0xb590b43,   0xb550b47,   0xb500b4c,
      0xb4c0b50,   0xb470b55,   0xb430b59,   0xb3e0b5e,
      0xb3a0b62,   0xb360b66,   0xb310b6b,   0xb2d0b6f,
      0xb280b74,   0xb240b78,   0xb1f0b7c,   0xb1b0b81,
      0xb160b85,   0xb110b89,   0xb0d0b8e,   0xb080b92,
      0xb040b97,   0xaff0b9b,   0xafb0b9f,   0xaf60ba3,
      0xaf20ba8,   0xaed0bac,   0xae80bb0,   0xae40bb5,
      0xadf0bb9,   0xadb0bbd,   0xad60bc1,   0xad10bc6,
      0xacd0bca,   0xac80bce,   0xac30bd2,   0xabf0bd7,
      0xaba0bdb,   0xab50bdf,   0xab10be3,   0xaac0be8,
      0xaa70bec,   0xaa30bf0,   0xa9e0bf4,   0xa990bf8,
      0xa950bfc,   0xa900c01,   0xa8b0c05,   0xa860c09,
      0xa820c0d,   0xa7d0c11,   0xa780c15,   0xa730c19,
      0xa6f0c1e,   0xa6a0c22,   0xa650c26,   0xa600c2a,
      0xa5c0c2e,   0xa570c32,   0xa520c36,   0xa4d0c3a,
      0xa480c3e,   0xa440c42,   0xa3f0c46,   0xa3a0c4a,
      0xa350c4e,   0xa300c52,   0xa2b0c56,   0xa260c5a,
      0xa220c5e,   0xa1d0c62,   0xa180c66,   0xa130c6a,
      0xa0e0c6e,   0xa090c72,   0xa040c76,   0x9ff0c7a,
      0x9fb0c7e,   0x9f60c82,   0x9f10c86,   0x9ec0c8a,
      0x9e70c8e,   0x9e20c91,   0x9dd0c95,   0x9d80c99,
      0x9d30c9d,   0x9ce0ca1,   0x9c90ca5,   0x9c40ca9,
      0x9bf0cac,   0x9ba0cb0,   0x9b50cb4,   0x9b00cb8,
      0x9ab0cbc,   0x9a60cc0,   0x9a10cc3,   0x99c0cc7,
      0x9970ccb,   0x9920ccf,   0x98d0cd2,   0x9880cd6,
      0x9830cda,   0x97e0cde,   0x9790ce1,   0x9740ce5,
      0x96f0ce9,   0x96a0ced,   0x9650cf0,   0x95f0cf4,
      0x95a0cf8,   0x9550cfb,   0x9500cff,   0x94b0d03,
      0x9460d06,   0x9410d0a,   0x93c0d0e,   0x9370d11,
      0x9310d15,   0x92c0d18,   0x9270d1c,   0x9220d20,
      0x91d0d23,   0x9180d27,   0x9120d2a,   0x90d0d2e,
      0x9080d32,   0x9030d35,   0x8fe0d39,   0x8f80d3c,
      0x8f30d40,   0x8ee0d43,   0x8e90d47,   0x8e40d4a,
      0x8de0d4e,   0x8d90d51,   0x8d40d55,   0x8cf0d58,
      0x8c90d5c,   0x8c40d5f,   0x8bf0d62,   0x8ba0d66,
      0x8b40d69,   0x8af0d6d,   0x8aa0d70,   0x8a50d74,
      0x89f0d77,   0x89a0d7a,   0x8950d7e,   0x88f0d81,
      0x88a0d85,   0x8850d88,   0x87f0d8b,   0x87a0d8f,
      0x8750d92,   0x86f0d95,   0x86a0d99,   0x8650d9c,
      0x85f0d9f,   0x85a0da2,   0x8550da6,   0x84f0da9,
      0x84a0dac,   0x8450db0,   0x83f0db3,   0x83a0db6,
      0x8340db9,   0x82f0dbc,   0x82a0dc0,   0x8240dc3,
      0x81f0dc6,   0x8190dc9,   0x8140dcc,   0x80e0dd0,
      0x8090dd3,   0x8040dd6,   0x7fe0dd9,   0x7f90ddc,
      0x7f30ddf,   0x7ee0de3,   0x7e80de6,   0x7e30de9,
      0x7dd0dec,   0x7d80def,   0x7d20df2,   0x7cd0df5,
      0x7c80df8,   0x7c20dfb,   0x7bd0dfe,   0x7b70e01,
      0x7b20e04,   0x7ac0e07,   0x7a60e0a,   0x7a10e0d,
      0x79b0e10,   0x7960e13,   0x7900e16,   0x78b0e19,
      0x7850e1c,   0x7800e1f,   0x77a0e22,   0x7750e25,
      0x76f0e28,   0x76a0e2b,   0x7640e2e,   0x75e0e31,
      0x7590e34,   0x7530e37,   0x74e0e3a,   0x7480e3c,
      0x7420e3f,   0x73d0e42,   0x7370e45,   0x7320e48,
      0x72c0e4b,   0x7260e4d,   0x7210e50,   0x71b0e53,
      0x7150e56,   0x7100e59,   0x70a0e5b,   0x7050e5e,
      0x6ff0e61,   0x6f90e64,   0x6f40e66,   0x6ee0e69,
      0x6e80e6c,   0x6e30e6f,   0x6dd0e71,   0x6d70e74,
      0x6d20e77,   0x6cc0e79,   0x6c60e7c,   0x6c10e7f,
      0x6bb0e81,   0x6b50e84,   0x6af0e87,   0x6aa0e89,
      0x6a40e8c,   0x69e0e8f,   0x6990e91,   0x6930e94,
      0x68d0e96,   0x6870e99,   0x6820e9b,   0x67c0e9e,
      0x6760ea1,   0x6700ea3,   0x66b0ea6,   0x6650ea8,
      0x65f0eab,   0x6590ead,   0x6540eb0,   0x64e0eb2,
      0x6480eb5,   0x6420eb7,   0x63c0eba,   0x6370ebc,
      0x6310ebf,   0x62b0ec1,   0x6250ec3,   0x61f0ec6,
      0x61a0ec8,   0x6140ecb,   0x60e0ecd,   0x6080ecf,
      0x6020ed2,   0x5fd0ed4,   0x5f70ed6,   0x5f10ed9,
      0x5eb0edb,   0x5e50edd,   0x5df0ee0,   0x5da0ee2,
      0x5d40ee4,   0x5ce0ee7,   0x5c80ee9,   0x5c20eeb,
      0x5bc0eee,   0x5b60ef0,   0x5b10ef2,   0x5ab0ef4,
      0x5a50ef7,   0x59f0ef9,   0x5990efb,   0x5930efd,
      0x58d0eff,   0x5870f02,   0x5810f04,   0x57c0f06,
      0x5760f08,   0x5700f0a,   0x56a0f0c,   0x5640f0e,
      0x55e0f11,   0x5580f13,   0x5520f15,   0x54c0f17,
      0x5460f19,   0x5400f1b,   0x53a0f1d,   0x5340f1f,
      0x52f0f21,   0x5290f23,   0x5230f25,   0x51d0f27,
      0x5170f29,   0x5110f2b,   0x50b0f2d,   0x5050f2f,
      0x4ff0f31,   0x4f90f33,   0x4f30f35,   0x4ed0f37,
      0x4e70f39,   0x4e10f3b,   0x4db0f3d,   0x4d50f3f,
      0x4cf0f41,   0x4c90f43,   0x4c30f45,   0x4bd0f46,
      0x4b70f48,   0x4b10f4a,   0x4ab0f4c,   0x4a50f4e,
      0x49f0f50,   0x4990f51,   0x4930f53,   0x48d0f55,
      0x4870f57,   0x4810f59,   0x47b0f5a,   0x4750f5c,
      0x46f0f5e,   0x4690f60,   0x4630f61,   0x45d0f63,
      0x4570f65,   0x4510f67,   0x44b0f68,   0x4440f6a,
      0x43e0f6c,   0x4380f6d,   0x4320f6f,   0x42c0f71,
      0x4260f72,   0x4200f74,   0x41a0f76,   0x4140f77,
      0x40e0f79,   0x4080f7a,   0x4020f7c,   0x3fc0f7d,
      0x3f60f7f,   0x3ef0f81,   0x3e90f82,   0x3e30f84,
      0x3dd0f85,   0x3d70f87,   0x3d10f88,   0x3cb0f8a,
      0x3c50f8b,   0x3bf0f8d,   0x3b90f8e,   0x3b20f90,
      0x3ac0f91,   0x3a60f93,   0x3a00f94,   0x39a0f95,
      0x3940f97,   0x38e0f98,   0x3880f9a,   0x3810f9b,
      0x37b0f9c,   0x3750f9e,   0x36f0f9f,   0x3690fa1,
      0x3630fa2,   0x35d0fa3,   0x3560fa5,   0x3500fa6,
      0x34a0fa7,   0x3440fa8,   0x33e0faa,   0x3380fab,
      0x3320fac,   0x32b0fae,   0x3250faf,   0x31f0fb0,
      0x3190fb1,   0x3130fb3,   0x30d0fb4,   0x3060fb5,
      0x3000fb6,   0x2fa0fb7,   0x2f40fb8,   0x2ee0fba,
      0x2e80fbb,   0x2e10fbc,   0x2db0fbd,   0x2d50fbe,
      0x2cf0fbf,   0x2c90fc0,   0x2c20fc2,   0x2bc0fc3,
      0x2b60fc4,   0x2b00fc5,   0x2aa0fc6,   0x2a30fc7,
      0x29d0fc8,   0x2970fc9,   0x2910fca,   0x28b0fcb,
      0x2840fcc,   0x27e0fcd,   0x2780fce,   0x2720fcf,
      0x26c0fd0,   0x2650fd1,   0x25f0fd2,   0x2590fd3,
      0x2530fd4,   0x24d0fd5,   0x2460fd5,   0x2400fd6,
      0x23a0fd7,   0x2340fd8,   0x22d0fd9,   0x2270fda,
      0x2210fdb,   0x21b0fdc,   0x2150fdc,   0x20e0fdd,
      0x2080fde,   0x2020fdf,   0x1fc0fe0,   0x1f50fe0,
      0x1ef0fe1,   0x1e90fe2,   0x1e30fe3,   0x1dc0fe3,
      0x1d60fe4,   0x1d00fe5,   0x1ca0fe6,   0x1c30fe6,
      0x1bd0fe7,   0x1b70fe8,   0x1b10fe8,   0x1aa0fe9,
      0x1a40fea,   0x19e0fea,   0x1980feb,   0x1910fec,
      0x18b0fec,   0x1850fed,   0x17f0fed,   0x1780fee,
      0x1720fef,   0x16c0fef,   0x1660ff0,   0x15f0ff0,
      0x1590ff1,   0x1530ff1,   0x14d0ff2,   0x1460ff2,
      0x1400ff3,   0x13a0ff3,   0x1340ff4,   0x12d0ff4,
      0x1270ff5,   0x1210ff5,   0x11b0ff6,   0x1140ff6,
      0x10e0ff7,   0x1080ff7,   0x1010ff8,    0xfb0ff8,
       0xf50ff8,    0xef0ff9,    0xe80ff9,    0xe20ff9,
       0xdc0ffa,    0xd60ffa,    0xcf0ffa,    0xc90ffb,
       0xc30ffb,    0xbc0ffb,    0xb60ffc,    0xb00ffc,
       0xaa0ffc,    0xa30ffc,    0x9d0ffd,    0x970ffd,
       0x900ffd,    0x8a0ffd,    0x840ffe,    0x7e0ffe,
       0x770ffe,    0x710ffe,    0x6b0ffe,    0x650fff,
       0x5e0fff,    0x580fff,    0x520fff,    0x4b0fff,
       0x450fff,    0x3f0fff,    0x391000,    0x321000,
       0x2c1000,    0x261000,    0x1f1000,    0x191000,
       0x131000,      856064,      397312,        4096,
           4096,     -389120,     -847872,   -0x12f000,
      -0x18f000,   -0x1ef000,   -0x25f000,   -0x2bf000,
      -0x31f000,   -0x38f000,   -0x3ef001,   -0x44f001,
      -0x4af001,   -0x51f001,   -0x57f001,   -0x5df001,
      -0x64f001,   -0x6af002,   -0x70f002,   -0x76f002,
      -0x7df002,   -0x83f002,   -0x89f003,   -0x8ff003,
      -0x96f003,   -0x9cf003,   -0xa2f004,   -0xa9f004,
      -0xaff004,   -0xb5f004,   -0xbbf005,   -0xc2f005,
      -0xc8f005,   -0xcef006,   -0xd5f006,   -0xdbf006,
      -0xe1f007,   -0xe7f007,   -0xeef007,   -0xf4f008,
      -0xfaf008,  -0x100f008,  -0x107f009,  -0x10df009,
     -0x113f00a,  -0x11af00a,  -0x120f00b,  -0x126f00b,
     -0x12cf00c,  -0x133f00c,  -0x139f00d,  -0x13ff00d,
     -0x145f00e,  -0x14cf00e,  -0x152f00f,  -0x158f00f,
     -0x15ef010,  -0x165f010,  -0x16bf011,  -0x171f011,
     -0x177f012,  -0x17ef013,  -0x184f013,  -0x18af014,
     -0x190f014,  -0x197f015,  -0x19df016,  -0x1a3f016,
     -0x1a9f017,  -0x1b0f018,  -0x1b6f018,  -0x1bcf019,
     -0x1c2f01a,  -0x1c9f01a,  -0x1cff01b,  -0x1d5f01c,
     -0x1dbf01d,  -0x1e2f01d,  -0x1e8f01e,  -0x1eef01f,
     -0x1f4f020,  -0x1fbf020,  -0x201f021,  -0x207f022,
     -0x20df023,  -0x214f024,  -0x21af024,  -0x220f025,
     -0x226f026,  -0x22cf027,  -0x233f028,  -0x239f029,
     -0x23ff02a,  -0x245f02b,  -0x24cf02b,  -0x252f02c,
     -0x258f02d,  -0x25ef02e,  -0x264f02f,  -0x26bf030,
     -0x271f031,  -0x277f032,  -0x27df033,  -0x283f034,
     -0x28af035,  -0x290f036,  -0x296f037,  -0x29cf038,
     -0x2a2f039,  -0x2a9f03a,  -0x2aff03b,  -0x2b5f03c,
     -0x2bbf03d,  -0x2c1f03e,  -0x2c8f040,  -0x2cef041,
     -0x2d4f042,  -0x2daf043,  -0x2e0f044,  -0x2e7f045,
     -0x2edf046,  -0x2f3f048,  -0x2f9f049,  -0x2fff04a,
     -0x305f04b,  -0x30cf04c,  -0x312f04d,  -0x318f04f,
     -0x31ef050,  -0x324f051,  -0x32af052,  -0x331f054,
     -0x337f055,  -0x33df056,  -0x343f058,  -0x349f059,
     -0x34ff05a,  -0x355f05b,  -0x35cf05d,  -0x362f05e,
     -0x368f05f,  -0x36ef061,  -0x374f062,  -0x37af064,
     -0x380f065,  -0x387f066,  -0x38df068,  -0x393f069,
     -0x399f06b,  -0x39ff06c,  -0x3a5f06d,  -0x3abf06f,
     -0x3b1f070,  -0x3b8f072,  -0x3bef073,  -0x3c4f075,
     -0x3caf076,  -0x3d0f078,  -0x3d6f079,  -0x3dcf07b,
     -0x3e2f07c,  -0x3e8f07e,  -0x3eef07f,  -0x3f5f081,
     -0x3fbf083,  -0x401f084,  -0x407f086,  -0x40df087,
     -0x413f089,  -0x419f08a,  -0x41ff08c,  -0x425f08e,
     -0x42bf08f,  -0x431f091,  -0x437f093,  -0x43df094,
     -0x443f096,  -0x44af098,  -0x450f099,  -0x456f09b,
     -0x45cf09d,  -0x462f09f,  -0x468f0a0,  -0x46ef0a2,
     -0x474f0a4,  -0x47af0a6,  -0x480f0a7,  -0x486f0a9,
     -0x48cf0ab,  -0x492f0ad,  -0x498f0af,  -0x49ef0b0,
     -0x4a4f0b2,  -0x4aaf0b4,  -0x4b0f0b6,  -0x4b6f0b8,
     -0x4bcf0ba,  -0x4c2f0bb,  -0x4c8f0bd,  -0x4cef0bf,
     -0x4d4f0c1,  -0x4daf0c3,  -0x4e0f0c5,  -0x4e6f0c7,
     -0x4ecf0c9,  -0x4f2f0cb,  -0x4f8f0cd,  -0x4fef0cf,
     -0x504f0d1,  -0x50af0d3,  -0x510f0d5,  -0x516f0d7,
     -0x51cf0d9,  -0x522f0db,  -0x528f0dd,  -0x52ef0df,
     -0x533f0e1,  -0x539f0e3,  -0x53ff0e5,  -0x545f0e7,
     -0x54bf0e9,  -0x551f0eb,  -0x557f0ed,  -0x55df0ef,
     -0x563f0f2,  -0x569f0f4,  -0x56ff0f6,  -0x575f0f8,
     -0x57bf0fa,  -0x580f0fc,  -0x586f0fe,  -0x58cf101,
     -0x592f103,  -0x598f105,  -0x59ef107,  -0x5a4f109,
     -0x5aaf10c,  -0x5b0f10e,  -0x5b5f110,  -0x5bbf112,
     -0x5c1f115,  -0x5c7f117,  -0x5cdf119,  -0x5d3f11c,
     -0x5d9f11e,  -0x5def120,  -0x5e4f123,  -0x5eaf125,
     -0x5f0f127,  -0x5f6f12a,  -0x5fcf12c,  -0x601f12e,
     -0x607f131,  -0x60df133,  -0x613f135,  -0x619f138,
     -0x61ef13a,  -0x624f13d,  -0x62af13f,  -0x630f141,
     -0x636f144,  -0x63bf146,  -0x641f149,  -0x647f14b,
     -0x64df14e,  -0x653f150,  -0x658f153,  -0x65ef155,
     -0x664f158,  -0x66af15a,  -0x66ff15d,  -0x675f15f,
     -0x67bf162,  -0x681f165,  -0x686f167,  -0x68cf16a,
     -0x692f16c,  -0x698f16f,  -0x69df171,  -0x6a3f174,
     -0x6a9f177,  -0x6aef179,  -0x6b4f17c,  -0x6baf17f,
     -0x6c0f181,  -0x6c5f184,  -0x6cbf187,  -0x6d1f189,
     -0x6d6f18c,  -0x6dcf18f,  -0x6e2f191,  -0x6e7f194,
     -0x6edf197,  -0x6f3f19a,  -0x6f8f19c,  -0x6fef19f,
     -0x704f1a2,  -0x709f1a5,  -0x70ff1a7,  -0x714f1aa,
     -0x71af1ad,  -0x720f1b0,  -0x725f1b3,  -0x72bf1b5,
     -0x731f1b8,  -0x736f1bb,  -0x73cf1be,  -0x741f1c1,
     -0x747f1c4,  -0x74df1c6,  -0x752f1c9,  -0x758f1cc,
     -0x75df1cf,  -0x763f1d2,  -0x769f1d5,  -0x76ef1d8,
     -0x774f1db,  -0x779f1de,  -0x77ff1e1,  -0x784f1e4,
     -0x78af1e7,  -0x78ff1ea,  -0x795f1ed,  -0x79af1f0,
     -0x7a0f1f3,  -0x7a5f1f6,  -0x7abf1f9,  -0x7b1f1fc,
     -0x7b6f1ff,  -0x7bcf202,  -0x7c1f205,  -0x7c7f208,
     -0x7ccf20b,  -0x7d1f20e,  -0x7d7f211,  -0x7dcf214,
     -0x7e2f217,  -0x7e7f21a,  -0x7edf21d,  -0x7f2f221,
     -0x7f8f224,  -0x7fdf227,  -0x803f22a,  -0x808f22d,
     -0x80df230,  -0x813f234,  -0x818f237,  -0x81ef23a,
     -0x823f23d,  -0x829f240,  -0x82ef244,  -0x833f247,
     -0x839f24a,  -0x83ef24d,  -0x844f250,  -0x849f254,
     -0x84ef257,  -0x854f25a,  -0x859f25e,  -0x85ef261,
     -0x864f264,  -0x869f267,  -0x86ef26b,  -0x874f26e,
     -0x879f271,  -0x87ef275,  -0x884f278,  -0x889f27b,
     -0x88ef27f,  -0x894f282,  -0x899f286,  -0x89ef289,
     -0x8a4f28c,  -0x8a9f290,  -0x8aef293,  -0x8b3f297,
     -0x8b9f29a,  -0x8bef29e,  -0x8c3f2a1,  -0x8c8f2a4,
     -0x8cef2a8,  -0x8d3f2ab,  -0x8d8f2af,  -0x8ddf2b2,
     -0x8e3f2b6,  -0x8e8f2b9,  -0x8edf2bd,  -0x8f2f2c0,
     -0x8f7f2c4,  -0x8fdf2c7,  -0x902f2cb,  -0x907f2ce,
     -0x90cf2d2,  -0x911f2d6,  -0x917f2d9,  -0x91cf2dd,
     -0x921f2e0,  -0x926f2e4,  -0x92bf2e8,  -0x930f2eb,
     -0x936f2ef,  -0x93bf2f2,  -0x940f2f6,  -0x945f2fa,
     -0x94af2fd,  -0x94ff301,  -0x954f305,  -0x959f308,
     -0x95ef30c,  -0x964f310,  -0x969f313,  -0x96ef317,
     -0x973f31b,  -0x978f31f,  -0x97df322,  -0x982f326,
     -0x987f32a,  -0x98cf32e,  -0x991f331,  -0x996f335,
     -0x99bf339,  -0x9a0f33d,  -0x9a5f340,  -0x9aaf344,
     -0x9aff348,  -0x9b4f34c,  -0x9b9f350,  -0x9bef354,
     -0x9c3f357,  -0x9c8f35b,  -0x9cdf35f,  -0x9d2f363,
     -0x9d7f367,  -0x9dcf36b,  -0x9e1f36f,  -0x9e6f372,
     -0x9ebf376,  -0x9f0f37a,  -0x9f5f37e,  -0x9faf382,
     -0x9fef386,  -0xa03f38a,  -0xa08f38e,  -0xa0df392,
     -0xa12f396,  -0xa17f39a,  -0xa1cf39e,  -0xa21f3a2,
     -0xa25f3a6,  -0xa2af3aa,  -0xa2ff3ae,  -0xa34f3b2,
     -0xa39f3b6,  -0xa3ef3ba,  -0xa43f3be,  -0xa47f3c2,
     -0xa4cf3c6,  -0xa51f3ca,  -0xa56f3ce,  -0xa5bf3d2,
     -0xa5ff3d6,  -0xa64f3da,  -0xa69f3de,  -0xa6ef3e2,
     -0xa72f3e7,  -0xa77f3eb,  -0xa7cf3ef,  -0xa81f3f3,
     -0xa85f3f7,  -0xa8af3fb,  -0xa8ff3ff,  -0xa94f404,
     -0xa98f408,  -0xa9df40c,  -0xaa2f410,  -0xaa6f414,
     -0xaabf418,  -0xab0f41d,  -0xab4f421,  -0xab9f425,
     -0xabef429,  -0xac2f42e,  -0xac7f432,  -0xaccf436,
     -0xad0f43a,  -0xad5f43f,  -0xadaf443,  -0xadef447,
     -0xae3f44b,  -0xae7f450,  -0xaecf454,  -0xaf1f458,
     -0xaf5f45d,  -0xafaf461,  -0xafef465,  -0xb03f469,
     -0xb07f46e,  -0xb0cf472,  -0xb10f477,  -0xb15f47b,
     -0xb1af47f,  -0xb1ef484,  -0xb23f488,  -0xb27f48c,
     -0xb2cf491,  -0xb30f495,  -0xb35f49a,  -0xb39f49e,
     -0xb3df4a2,  -0xb42f4a7,  -0xb46f4ab,  -0xb4bf4b0,
     -0xb4ff4b4,  -0xb54f4b9,  -0xb58f4bd,  -0xb5df4c2,
     -0xb61f4c6,  -0xb65f4ca,  -0xb6af4cf,  -0xb6ef4d3,
     -0xb73f4d8,  -0xb77f4dc,  -0xb7bf4e1,  -0xb80f4e5,
     -0xb84f4ea,  -0xb88f4ef,  -0xb8df4f3,  -0xb91f4f8,
     -0xb96f4fc,  -0xb9af501,  -0xb9ef505,  -0xba2f50a,
     -0xba7f50e,  -0xbabf513,  -0xbaff518,  -0xbb4f51c,
     -0xbb8f521,  -0xbbcf525,  -0xbc0f52a,  -0xbc5f52f,
     -0xbc9f533,  -0xbcdf538,  -0xbd1f53d,  -0xbd6f541,
     -0xbdaf546,  -0xbdef54b,  -0xbe2f54f,  -0xbe7f554,
     -0xbebf559,  -0xbeff55d,  -0xbf3f562,  -0xbf7f567,
     -0xbfbf56b,  -0xc00f570,  -0xc04f575,  -0xc08f57a,
     -0xc0cf57e,  -0xc10f583,  -0xc14f588,  -0xc18f58d,
     -0xc1df591,  -0xc21f596,  -0xc25f59b,  -0xc29f5a0,
     -0xc2df5a4,  -0xc31f5a9,  -0xc35f5ae,  -0xc39f5b3,
     -0xc3df5b8,  -0xc41f5bc,  -0xc45f5c1,  -0xc49f5c6,
     -0xc4df5cb,  -0xc51f5d0,  -0xc55f5d5,  -0xc59f5da,
     -0xc5df5de,  -0xc61f5e3,  -0xc65f5e8,  -0xc69f5ed,
     -0xc6df5f2,  -0xc71f5f7,  -0xc75f5fc,  -0xc79f601,
     -0xc7df605,  -0xc81f60a,  -0xc85f60f,  -0xc89f614,
     -0xc8df619,  -0xc90f61e,  -0xc94f623,  -0xc98f628,
     -0xc9cf62d,  -0xca0f632,  -0xca4f637,  -0xca8f63c,
     -0xcabf641,  -0xcaff646,  -0xcb3f64b,  -0xcb7f650,
     -0xcbbf655,  -0xcbff65a,  -0xcc2f65f,  -0xcc6f664,
     -0xccaf669,  -0xccef66e,  -0xcd1f673,  -0xcd5f678,
     -0xcd9f67d,  -0xcddf682,  -0xce0f687,  -0xce4f68c,
     -0xce8f691,  -0xcecf696,  -0xceff69b,  -0xcf3f6a1,
     -0xcf7f6a6,  -0xcfaf6ab,  -0xcfef6b0,  -0xd02f6b5,
     -0xd05f6ba,  -0xd09f6bf,  -0xd0df6c4,  -0xd10f6c9,
     -0xd14f6cf,  -0xd17f6d4,  -0xd1bf6d9,  -0xd1ff6de,
     -0xd22f6e3,  -0xd26f6e8,  -0xd29f6ee,  -0xd2df6f3,
     -0xd31f6f8,  -0xd34f6fd,  -0xd38f702,  -0xd3bf708,
     -0xd3ff70d,  -0xd42f712,  -0xd46f717,  -0xd49f71c,
     -0xd4df722,  -0xd50f727,  -0xd54f72c,  -0xd57f731,
     -0xd5bf737,  -0xd5ef73c,  -0xd61f741,  -0xd65f746,
     -0xd68f74c,  -0xd6cf751,  -0xd6ff756,  -0xd73f75b,
     -0xd76f761,  -0xd79f766,  -0xd7df76b,  -0xd80f771,
     -0xd84f776,  -0xd87f77b,  -0xd8af781,  -0xd8ef786,
     -0xd91f78b,  -0xd94f791,  -0xd98f796,  -0xd9bf79b,
     -0xd9ef7a1,  -0xda1f7a6,  -0xda5f7ab,  -0xda8f7b1,
     -0xdabf7b6,  -0xdaff7bb,  -0xdb2f7c1,  -0xdb5f7c6,
     -0xdb8f7cc,  -0xdbbf7d1,  -0xdbff7d6,  -0xdc2f7dc,
     -0xdc5f7e1,  -0xdc8f7e7,  -0xdcbf7ec,  -0xdcff7f2,
     -0xdd2f7f7,  -0xdd5f7fc,  -0xdd8f802,  -0xddbf807,
     -0xddef80d,  -0xde2f812,  -0xde5f818,  -0xde8f81d,
     -0xdebf823,  -0xdeef828,  -0xdf1f82e,  -0xdf4f833,
     -0xdf7f838,  -0xdfaf83e,  -0xdfdf843,  -0xe00f849,
     -0xe03f84e,  -0xe06f854,  -0xe09f85a,  -0xe0cf85f,
     -0xe0ff865,  -0xe12f86a,  -0xe15f870,  -0xe18f875,
     -0xe1bf87b,  -0xe1ef880,  -0xe21f886,  -0xe24f88b,
     -0xe27f891,  -0xe2af896,  -0xe2df89c,  -0xe30f8a2,
     -0xe33f8a7,  -0xe36f8ad,  -0xe39f8b2,  -0xe3bf8b8,
     -0xe3ef8be,  -0xe41f8c3,  -0xe44f8c9,  -0xe47f8ce,
     -0xe4af8d4,  -0xe4cf8da,  -0xe4ff8df,  -0xe52f8e5,
     -0xe55f8eb,  -0xe58f8f0,  -0xe5af8f6,  -0xe5df8fb,
     -0xe60f901,  -0xe63f907,  -0xe65f90c,  -0xe68f912,
     -0xe6bf918,  -0xe6ef91d,  -0xe70f923,  -0xe73f929,
     -0xe76f92e,  -0xe78f934,  -0xe7bf93a,  -0xe7ef93f,
     -0xe80f945,  -0xe83f94b,  -0xe86f951,  -0xe88f956,
     -0xe8bf95c,  -0xe8ef962,  -0xe90f967,  -0xe93f96d,
     -0xe95f973,  -0xe98f979,  -0xe9af97e,  -0xe9df984,
     -0xea0f98a,  -0xea2f990,  -0xea5f995,  -0xea7f99b,
     -0xeaaf9a1,  -0xeacf9a7,  -0xeaff9ac,  -0xeb1f9b2,
     -0xeb4f9b8,  -0xeb6f9be,  -0xeb9f9c4,  -0xebbf9c9,
     -0xebef9cf,  -0xec0f9d5,  -0xec2f9db,  -0xec5f9e1,
     -0xec7f9e6,  -0xecaf9ec,  -0xeccf9f2,  -0xecef9f8,
     -0xed1f9fe,  -0xed3fa03,  -0xed5fa09,  -0xed8fa0f,
     -0xedafa15,  -0xedcfa1b,  -0xedffa21,  -0xee1fa26,
     -0xee3fa2c,  -0xee6fa32,  -0xee8fa38,  -0xeeafa3e,
     -0xeedfa44,  -0xeeffa4a,  -0xef1fa4f,  -0xef3fa55,
     -0xef6fa5b,  -0xef8fa61,  -0xefafa67,  -0xefcfa6d,
     -0xefefa73,  -0xf01fa79,  -0xf03fa7f,  -0xf05fa84,
     -0xf07fa8a,  -0xf09fa90,  -0xf0bfa96,  -0xf0dfa9c,
     -0xf10faa2,  -0xf12faa8,  -0xf14faae,  -0xf16fab4,
     -0xf18faba,  -0xf1afac0,  -0xf1cfac6,  -0xf1efacc,
     -0xf20fad1,  -0xf22fad7,  -0xf24fadd,  -0xf26fae3,
     -0xf28fae9,  -0xf2afaef,  -0xf2cfaf5,  -0xf2efafb,
     -0xf30fb01,  -0xf32fb07,  -0xf34fb0d,  -0xf36fb13,
     -0xf38fb19,  -0xf3afb1f,  -0xf3cfb25,  -0xf3efb2b,
     -0xf40fb31,  -0xf42fb37,  -0xf44fb3d,  -0xf45fb43,
     -0xf47fb49,  -0xf49fb4f,  -0xf4bfb55,  -0xf4dfb5b,
     -0xf4ffb61,  -0xf50fb67,  -0xf52fb6d,  -0xf54fb73,
     -0xf56fb79,  -0xf58fb7f,  -0xf59fb85,  -0xf5bfb8b,
     -0xf5dfb91,  -0xf5ffb97,  -0xf60fb9d,  -0xf62fba3,
     -0xf64fba9,  -0xf66fbaf,  -0xf67fbb5,  -0xf69fbbc,
     -0xf6bfbc2,  -0xf6cfbc8,  -0xf6efbce,  -0xf70fbd4,
     -0xf71fbda,  -0xf73fbe0,  -0xf75fbe6,  -0xf76fbec,
     -0xf78fbf2,  -0xf79fbf8,  -0xf7bfbfe,  -0xf7cfc04,
     -0xf7efc0a,  -0xf80fc11,  -0xf81fc17,  -0xf83fc1d,
     -0xf84fc23,  -0xf86fc29,  -0xf87fc2f,  -0xf89fc35,
     -0xf8afc3b,  -0xf8cfc41,  -0xf8dfc47,  -0xf8ffc4e,
     -0xf90fc54,  -0xf92fc5a,  -0xf93fc60,  -0xf94fc66,
     -0xf96fc6c,  -0xf97fc72,  -0xf99fc78,  -0xf9afc7f,
     -0xf9bfc85,  -0xf9dfc8b,  -0xf9efc91,  -0xfa0fc97,
     -0xfa1fc9d,  -0xfa2fca3,  -0xfa4fcaa,  -0xfa5fcb0,
     -0xfa6fcb6,  -0xfa7fcbc,  -0xfa9fcc2,  -0xfaafcc8,
     -0xfabfcce,  -0xfadfcd5,  -0xfaefcdb,  -0xfaffce1,
     -0xfb0fce7,  -0xfb2fced,  -0xfb3fcf3,  -0xfb4fcfa,
     -0xfb5fd00,  -0xfb6fd06,  -0xfb7fd0c,  -0xfb9fd12,
     -0xfbafd18,  -0xfbbfd1f,  -0xfbcfd25,  -0xfbdfd2b,
     -0xfbefd31,  -0xfbffd37,  -0xfc1fd3e,  -0xfc2fd44,
     -0xfc3fd4a,  -0xfc4fd50,  -0xfc5fd56,  -0xfc6fd5d,
     -0xfc7fd63,  -0xfc8fd69,  -0xfc9fd6f,  -0xfcafd75,
     -0xfcbfd7c,  -0xfccfd82,  -0xfcdfd88,  -0xfcefd8e,
     -0xfcffd94,  -0xfd0fd9b,  -0xfd1fda1,  -0xfd2fda7,
     -0xfd3fdad,  -0xfd4fdb3,  -0xfd4fdba,  -0xfd5fdc0,
     -0xfd6fdc6,  -0xfd7fdcc,  -0xfd8fdd3,  -0xfd9fdd9,
     -0xfdafddf,  -0xfdbfde5,  -0xfdbfdeb,  -0xfdcfdf2,
     -0xfddfdf8,  -0xfdefdfe,  -0xfdffe04,  -0xfdffe0b,
     -0xfe0fe11,  -0xfe1fe17,  -0xfe2fe1d,  -0xfe2fe24,
     -0xfe3fe2a,  -0xfe4fe30,  -0xfe5fe36,  -0xfe5fe3d,
     -0xfe6fe43,  -0xfe7fe49,  -0xfe7fe4f,  -0xfe8fe56,
     -0xfe9fe5c,  -0xfe9fe62,  -0xfeafe68,  -0xfebfe6f,
     -0xfebfe75,  -0xfecfe7b,  -0xfecfe81,  -0xfedfe88,
     -0xfeefe8e,  -0xfeefe94,  -0xfeffe9a,  -0xfeffea1,
     -0xff0fea7,  -0xff0fead,  -0xff1feb3,  -0xff1feba,
     -0xff2fec0,  -0xff2fec6,  -0xff3fecc,  -0xff3fed3,
     -0xff4fed9,  -0xff4fedf,  -0xff5fee5,  -0xff5feec,
     -0xff6fef2,  -0xff6fef8,  -0xff7feff,  -0xff7ff05,
     -0xff7ff0b,  -0xff8ff11,  -0xff8ff18,  -0xff8ff1e,
     -0xff9ff24,  -0xff9ff2a,  -0xff9ff31,  -0xffaff37,
     -0xffaff3d,  -0xffaff44,  -0xffbff4a,  -0xffbff50,
     -0xffbff56,  -0xffbff5d,  -0xffcff63,  -0xffcff69,
     -0xffcff70,  -0xffcff76,  -0xffdff7c,  -0xffdff82,
     -0xffdff89,  -0xffdff8f,  -0xffdff95,  -0xffeff9b,
     -0xffeffa2,  -0xffeffa8,  -0xffeffae,  -0xffeffb5,
     -0xffeffbb,  -0xffeffc1,  -0xfffffc7,  -0xfffffce,
     -0xfffffd4,  -0xfffffda,  -0xfffffe1,  -0xfffffe7,
     -0xfffffed,  -0xffffff3,  -0xffffffa, -0x10000000,
    -0x10000000,  -0xfff0006,  -0xfff000d,  -0xfff0013,
     -0xfff0019,  -0xfff001f,  -0xfff0026,  -0xfff002c,
     -0xfff0032,  -0xfff0039,  -0xffe003f,  -0xffe0045,
     -0xffe004b,  -0xffe0052,  -0xffe0058,  -0xffe005e,
     -0xffe0065,  -0xffd006b,  -0xffd0071,  -0xffd0077,
     -0xffd007e,  -0xffd0084,  -0xffc008a,  -0xffc0090,
     -0xffc0097,  -0xffc009d,  -0xffb00a3,  -0xffb00aa,
     -0xffb00b0,  -0xffb00b6,  -0xffa00bc,  -0xffa00c3,
     -0xffa00c9,  -0xff900cf,  -0xff900d6,  -0xff900dc,
     -0xff800e2,  -0xff800e8,  -0xff800ef,  -0xff700f5,
     -0xff700fb,  -0xff70101,  -0xff60108,  -0xff6010e,
     -0xff50114,  -0xff5011b,  -0xff40121,  -0xff40127,
     -0xff3012d,  -0xff30134,  -0xff2013a,  -0xff20140,
     -0xff10146,  -0xff1014d,  -0xff00153,  -0xff00159,
     -0xfef015f,  -0xfef0166,  -0xfee016c,  -0xfee0172,
     -0xfed0178,  -0xfec017f,  -0xfec0185,  -0xfeb018b,
     -0xfeb0191,  -0xfea0198,  -0xfe9019e,  -0xfe901a4,
     -0xfe801aa,  -0xfe701b1,  -0xfe701b7,  -0xfe601bd,
     -0xfe501c3,  -0xfe501ca,  -0xfe401d0,  -0xfe301d6,
     -0xfe201dc,  -0xfe201e3,  -0xfe101e9,  -0xfe001ef,
     -0xfdf01f5,  -0xfdf01fc,  -0xfde0202,  -0xfdd0208,
     -0xfdc020e,  -0xfdb0215,  -0xfdb021b,  -0xfda0221,
     -0xfd90227,  -0xfd8022d,  -0xfd70234,  -0xfd6023a,
     -0xfd50240,  -0xfd40246,  -0xfd4024d,  -0xfd30253,
     -0xfd20259,  -0xfd1025f,  -0xfd00265,  -0xfcf026c,
     -0xfce0272,  -0xfcd0278,  -0xfcc027e,  -0xfcb0284,
     -0xfca028b,  -0xfc90291,  -0xfc80297,  -0xfc7029d,
     -0xfc602a3,  -0xfc502aa,  -0xfc402b0,  -0xfc302b6,
     -0xfc202bc,  -0xfc102c2,  -0xfbf02c9,  -0xfbe02cf,
     -0xfbd02d5,  -0xfbc02db,  -0xfbb02e1,  -0xfba02e8,
     -0xfb902ee,  -0xfb702f4,  -0xfb602fa,  -0xfb50300,
     -0xfb40306,  -0xfb3030d,  -0xfb20313,  -0xfb00319,
     -0xfaf031f,  -0xfae0325,  -0xfad032b,  -0xfab0332,
     -0xfaa0338,  -0xfa9033e,  -0xfa70344,  -0xfa6034a,
     -0xfa50350,  -0xfa40356,  -0xfa2035d,  -0xfa10363,
     -0xfa00369,  -0xf9e036f,  -0xf9d0375,  -0xf9b037b,
     -0xf9a0381,  -0xf990388,  -0xf97038e,  -0xf960394,
     -0xf94039a,  -0xf9303a0,  -0xf9203a6,  -0xf9003ac,
     -0xf8f03b2,  -0xf8d03b9,  -0xf8c03bf,  -0xf8a03c5,
     -0xf8903cb,  -0xf8703d1,  -0xf8603d7,  -0xf8403dd,
     -0xf8303e3,  -0xf8103e9,  -0xf8003ef,  -0xf7e03f6,
     -0xf7c03fc,  -0xf7b0402,  -0xf790408,  -0xf78040e,
     -0xf760414,  -0xf75041a,  -0xf730420,  -0xf710426,
     -0xf70042c,  -0xf6e0432,  -0xf6c0438,  -0xf6b043e,
     -0xf690444,  -0xf67044b,  -0xf660451,  -0xf640457,
     -0xf62045d,  -0xf600463,  -0xf5f0469,  -0xf5d046f,
     -0xf5b0475,  -0xf59047b,  -0xf580481,  -0xf560487,
     -0xf54048d,  -0xf520493,  -0xf500499,  -0xf4f049f,
     -0xf4d04a5,  -0xf4b04ab,  -0xf4904b1,  -0xf4704b7,
     -0xf4504bd,  -0xf4404c3,  -0xf4204c9,  -0xf4004cf,
     -0xf3e04d5,  -0xf3c04db,  -0xf3a04e1,  -0xf3804e7,
     -0xf3604ed,  -0xf3404f3,  -0xf3204f9,  -0xf3004ff,
     -0xf2e0505,  -0xf2c050b,  -0xf2a0511,  -0xf280517,
     -0xf26051d,  -0xf240523,  -0xf220529,  -0xf20052f,
     -0xf1e0534,  -0xf1c053a,  -0xf1a0540,  -0xf180546,
     -0xf16054c,  -0xf140552,  -0xf120558,  -0xf10055e,
     -0xf0d0564,  -0xf0b056a,  -0xf090570,  -0xf070576,
     -0xf05057c,  -0xf030581,  -0xf010587,  -0xefe058d,
     -0xefc0593,  -0xefa0599,  -0xef8059f,  -0xef605a5,
     -0xef305ab,  -0xef105b1,  -0xeef05b6,  -0xeed05bc,
     -0xeea05c2,  -0xee805c8,  -0xee605ce,  -0xee305d4,
     -0xee105da,  -0xedf05df,  -0xedc05e5,  -0xeda05eb,
     -0xed805f1,  -0xed505f7,  -0xed305fd,  -0xed10602,
     -0xece0608,  -0xecc060e,  -0xeca0614,  -0xec7061a,
     -0xec5061f,  -0xec20625,  -0xec0062b,  -0xebe0631,
     -0xebb0637,  -0xeb9063c,  -0xeb60642,  -0xeb40648,
     -0xeb1064e,  -0xeaf0654,  -0xeac0659,  -0xeaa065f,
     -0xea70665,  -0xea5066b,  -0xea20670,  -0xea00676,
     -0xe9d067c,  -0xe9a0682,  -0xe980687,  -0xe95068d,
     -0xe930693,  -0xe900699,  -0xe8e069e,  -0xe8b06a4,
     -0xe8806aa,  -0xe8606af,  -0xe8306b5,  -0xe8006bb,
     -0xe7e06c1,  -0xe7b06c6,  -0xe7806cc,  -0xe7606d2,
     -0xe7306d7,  -0xe7006dd,  -0xe6e06e3,  -0xe6b06e8,
     -0xe6806ee,  -0xe6506f4,  -0xe6306f9,  -0xe6006ff,
     -0xe5d0705,  -0xe5a070a,  -0xe580710,  -0xe550715,
     -0xe52071b,  -0xe4f0721,  -0xe4c0726,  -0xe4a072c,
     -0xe470732,  -0xe440737,  -0xe41073d,  -0xe3e0742,
     -0xe3b0748,  -0xe39074e,  -0xe360753,  -0xe330759,
     -0xe30075e,  -0xe2d0764,  -0xe2a076a,  -0xe27076f,
     -0xe240775,  -0xe21077a,  -0xe1e0780,  -0xe1b0785,
     -0xe18078b,  -0xe150790,  -0xe120796,  -0xe0f079b,
     -0xe0c07a1,  -0xe0907a6,  -0xe0607ac,  -0xe0307b2,
     -0xe0007b7,  -0xdfd07bd,  -0xdfa07c2,  -0xdf707c8,
     -0xdf407cd,  -0xdf107d2,  -0xdee07d8,  -0xdeb07dd,
     -0xde807e3,  -0xde507e8,  -0xde207ee,  -0xdde07f3,
     -0xddb07f9,  -0xdd807fe,  -0xdd50804,  -0xdd20809,
     -0xdcf080e,  -0xdcb0814,  -0xdc80819,  -0xdc5081f,
     -0xdc20824,  -0xdbf082a,  -0xdbb082f,  -0xdb80834,
     -0xdb5083a,  -0xdb2083f,  -0xdaf0845,  -0xdab084a,
     -0xda8084f,  -0xda50855,  -0xda1085a,  -0xd9e085f,
     -0xd9b0865,  -0xd98086a,  -0xd94086f,  -0xd910875,
     -0xd8e087a,  -0xd8a087f,  -0xd870885,  -0xd84088a,
     -0xd80088f,  -0xd7d0895,  -0xd79089a,  -0xd76089f,
     -0xd7308a5,  -0xd6f08aa,  -0xd6c08af,  -0xd6808b4,
     -0xd6508ba,  -0xd6108bf,  -0xd5e08c4,  -0xd5b08c9,
     -0xd5708cf,  -0xd5408d4,  -0xd5008d9,  -0xd4d08de,
     -0xd4908e4,  -0xd4608e9,  -0xd4208ee,  -0xd3f08f3,
     -0xd3b08f8,  -0xd3808fe,  -0xd340903,  -0xd310908,
     -0xd2d090d,  -0xd290912,  -0xd260918,  -0xd22091d,
     -0xd1f0922,  -0xd1b0927,  -0xd17092c,  -0xd140931,
     -0xd100937,  -0xd0d093c,  -0xd090941,  -0xd050946,
     -0xd02094b,  -0xcfe0950,  -0xcfa0955,  -0xcf7095a,
     -0xcf3095f,  -0xcef0965,  -0xcec096a,  -0xce8096f,
     -0xce40974,  -0xce00979,  -0xcdd097e,  -0xcd90983,
     -0xcd50988,  -0xcd1098d,  -0xcce0992,  -0xcca0997,
     -0xcc6099c,  -0xcc209a1,  -0xcbf09a6,  -0xcbb09ab,
     -0xcb709b0,  -0xcb309b5,  -0xcaf09ba,  -0xcab09bf,
     -0xca809c4,  -0xca409c9,  -0xca009ce,  -0xc9c09d3,
     -0xc9809d8,  -0xc9409dd,  -0xc9009e2,  -0xc8d09e7,
     -0xc8909ec,  -0xc8509f1,  -0xc8109f6,  -0xc7d09fb,
     -0xc7909ff,  -0xc750a04,  -0xc710a09,  -0xc6d0a0e,
     -0xc690a13,  -0xc650a18,  -0xc610a1d,  -0xc5d0a22,
     -0xc590a26,  -0xc550a2b,  -0xc510a30,  -0xc4d0a35,
     -0xc490a3a,  -0xc450a3f,  -0xc410a44,  -0xc3d0a48,
     -0xc390a4d,  -0xc350a52,  -0xc310a57,  -0xc2d0a5c,
     -0xc290a60,  -0xc250a65,  -0xc210a6a,  -0xc1d0a6f,
     -0xc180a73,  -0xc140a78,  -0xc100a7d,  -0xc0c0a82,
     -0xc080a86,  -0xc040a8b,  -0xc000a90,  -0xbfb0a95,
     -0xbf70a99,  -0xbf30a9e,  -0xbef0aa3,  -0xbeb0aa7,
     -0xbe70aac,  -0xbe20ab1,  -0xbde0ab5,  -0xbda0aba,
     -0xbd60abf,  -0xbd10ac3,  -0xbcd0ac8,  -0xbc90acd,
     -0xbc50ad1,  -0xbc00ad6,  -0xbbc0adb,  -0xbb80adf,
     -0xbb40ae4,  -0xbaf0ae8,  -0xbab0aed,  -0xba70af2,
     -0xba20af6,  -0xb9e0afb,  -0xb9a0aff,  -0xb960b04,
     -0xb910b08,  -0xb8d0b0d,  -0xb880b11,  -0xb840b16,
     -0xb800b1b,  -0xb7b0b1f,  -0xb770b24,  -0xb730b28,
     -0xb6e0b2d,  -0xb6a0b31,  -0xb650b36,  -0xb610b3a,
     -0xb5d0b3e,  -0xb580b43,  -0xb540b47,  -0xb4f0b4c,
     -0xb4b0b50,  -0xb460b55,  -0xb420b59,  -0xb3d0b5e,
     -0xb390b62,  -0xb350b66,  -0xb300b6b,  -0xb2c0b6f,
     -0xb270b74,  -0xb230b78,  -0xb1e0b7c,  -0xb1a0b81,
     -0xb150b85,  -0xb100b89,  -0xb0c0b8e,  -0xb070b92,
     -0xb030b97,  -0xafe0b9b,  -0xafa0b9f,  -0xaf50ba3,
     -0xaf10ba8,  -0xaec0bac,  -0xae70bb0,  -0xae30bb5,
     -0xade0bb9,  -0xada0bbd,  -0xad50bc1,  -0xad00bc6,
     -0xacc0bca,  -0xac70bce,  -0xac20bd2,  -0xabe0bd7,
     -0xab90bdb,  -0xab40bdf,  -0xab00be3,  -0xaab0be8,
     -0xaa60bec,  -0xaa20bf0,  -0xa9d0bf4,  -0xa980bf8,
     -0xa940bfc,  -0xa8f0c01,  -0xa8a0c05,  -0xa850c09,
     -0xa810c0d,  -0xa7c0c11,  -0xa770c15,  -0xa720c19,
     -0xa6e0c1e,  -0xa690c22,  -0xa640c26,  -0xa5f0c2a,
     -0xa5b0c2e,  -0xa560c32,  -0xa510c36,  -0xa4c0c3a,
     -0xa470c3e,  -0xa430c42,  -0xa3e0c46,  -0xa390c4a,
     -0xa340c4e,  -0xa2f0c52,  -0xa2a0c56,  -0xa250c5a,
     -0xa210c5e,  -0xa1c0c62,  -0xa170c66,  -0xa120c6a,
     -0xa0d0c6e,  -0xa080c72,  -0xa030c76,  -0x9fe0c7a,
     -0x9fa0c7e,  -0x9f50c82,  -0x9f00c86,  -0x9eb0c8a,
     -0x9e60c8e,  -0x9e10c91,  -0x9dc0c95,  -0x9d70c99,
     -0x9d20c9d,  -0x9cd0ca1,  -0x9c80ca5,  -0x9c30ca9,
     -0x9be0cac,  -0x9b90cb0,  -0x9b40cb4,  -0x9af0cb8,
     -0x9aa0cbc,  -0x9a50cc0,  -0x9a00cc3,  -0x99b0cc7,
     -0x9960ccb,  -0x9910ccf,  -0x98c0cd2,  -0x9870cd6,
     -0x9820cda,  -0x97d0cde,  -0x9780ce1,  -0x9730ce5,
     -0x96e0ce9,  -0x9690ced,  -0x9640cf0,  -0x95e0cf4,
     -0x9590cf8,  -0x9540cfb,  -0x94f0cff,  -0x94a0d03,
     -0x9450d06,  -0x9400d0a,  -0x93b0d0e,  -0x9360d11,
     -0x9300d15,  -0x92b0d18,  -0x9260d1c,  -0x9210d20,
     -0x91c0d23,  -0x9170d27,  -0x9110d2a,  -0x90c0d2e,
     -0x9070d32,  -0x9020d35,  -0x8fd0d39,  -0x8f70d3c,
     -0x8f20d40,  -0x8ed0d43,  -0x8e80d47,  -0x8e30d4a,
     -0x8dd0d4e,  -0x8d80d51,  -0x8d30d55,  -0x8ce0d58,
     -0x8c80d5c,  -0x8c30d5f,  -0x8be0d62,  -0x8b90d66,
     -0x8b30d69,  -0x8ae0d6d,  -0x8a90d70,  -0x8a40d74,
     -0x89e0d77,  -0x8990d7a,  -0x8940d7e,  -0x88e0d81,
     -0x8890d85,  -0x8840d88,  -0x87e0d8b,  -0x8790d8f,
     -0x8740d92,  -0x86e0d95,  -0x8690d99,  -0x8640d9c,
     -0x85e0d9f,  -0x8590da2,  -0x8540da6,  -0x84e0da9,
     -0x8490dac,  -0x8440db0,  -0x83e0db3,  -0x8390db6,
     -0x8330db9,  -0x82e0dbc,  -0x8290dc0,  -0x8230dc3,
     -0x81e0dc6,  -0x8180dc9,  -0x8130dcc,  -0x80d0dd0,
     -0x8080dd3,  -0x8030dd6,  -0x7fd0dd9,  -0x7f80ddc,
     -0x7f20ddf,  -0x7ed0de3,  -0x7e70de6,  -0x7e20de9,
     -0x7dc0dec,  -0x7d70def,  -0x7d10df2,  -0x7cc0df5,
     -0x7c70df8,  -0x7c10dfb,  -0x7bc0dfe,  -0x7b60e01,
     -0x7b10e04,  -0x7ab0e07,  -0x7a50e0a,  -0x7a00e0d,
     -0x79a0e10,  -0x7950e13,  -0x78f0e16,  -0x78a0e19,
     -0x7840e1c,  -0x77f0e1f,  -0x7790e22,  -0x7740e25,
     -0x76e0e28,  -0x7690e2b,  -0x7630e2e,  -0x75d0e31,
     -0x7580e34,  -0x7520e37,  -0x74d0e3a,  -0x7470e3c,
     -0x7410e3f,  -0x73c0e42,  -0x7360e45,  -0x7310e48,
     -0x72b0e4b,  -0x7250e4d,  -0x7200e50,  -0x71a0e53,
     -0x7140e56,  -0x70f0e59,  -0x7090e5b,  -0x7040e5e,
     -0x6fe0e61,  -0x6f80e64,  -0x6f30e66,  -0x6ed0e69,
     -0x6e70e6c,  -0x6e20e6f,  -0x6dc0e71,  -0x6d60e74,
     -0x6d10e77,  -0x6cb0e79,  -0x6c50e7c,  -0x6c00e7f,
     -0x6ba0e81,  -0x6b40e84,  -0x6ae0e87,  -0x6a90e89,
     -0x6a30e8c,  -0x69d0e8f,  -0x6980e91,  -0x6920e94,
     -0x68c0e96,  -0x6860e99,  -0x6810e9b,  -0x67b0e9e,
     -0x6750ea1,  -0x66f0ea3,  -0x66a0ea6,  -0x6640ea8,
     -0x65e0eab,  -0x6580ead,  -0x6530eb0,  -0x64d0eb2,
     -0x6470eb5,  -0x6410eb7,  -0x63b0eba,  -0x6360ebc,
     -0x6300ebf,  -0x62a0ec1,  -0x6240ec3,  -0x61e0ec6,
     -0x6190ec8,  -0x6130ecb,  -0x60d0ecd,  -0x6070ecf,
     -0x6010ed2,  -0x5fc0ed4,  -0x5f60ed6,  -0x5f00ed9,
     -0x5ea0edb,  -0x5e40edd,  -0x5de0ee0,  -0x5d90ee2,
     -0x5d30ee4,  -0x5cd0ee7,  -0x5c70ee9,  -0x5c10eeb,
     -0x5bb0eee,  -0x5b50ef0,  -0x5b00ef2,  -0x5aa0ef4,
     -0x5a40ef7,  -0x59e0ef9,  -0x5980efb,  -0x5920efd,
     -0x58c0eff,  -0x5860f02,  -0x5800f04,  -0x57b0f06,
     -0x5750f08,  -0x56f0f0a,  -0x5690f0c,  -0x5630f0e,
     -0x55d0f11,  -0x5570f13,  -0x5510f15,  -0x54b0f17,
     -0x5450f19,  -0x53f0f1b,  -0x5390f1d,  -0x5330f1f,
     -0x52e0f21,  -0x5280f23,  -0x5220f25,  -0x51c0f27,
     -0x5160f29,  -0x5100f2b,  -0x50a0f2d,  -0x5040f2f,
     -0x4fe0f31,  -0x4f80f33,  -0x4f20f35,  -0x4ec0f37,
     -0x4e60f39,  -0x4e00f3b,  -0x4da0f3d,  -0x4d40f3f,
     -0x4ce0f41,  -0x4c80f43,  -0x4c20f45,  -0x4bc0f46,
     -0x4b60f48,  -0x4b00f4a,  -0x4aa0f4c,  -0x4a40f4e,
     -0x49e0f50,  -0x4980f51,  -0x4920f53,  -0x48c0f55,
     -0x4860f57,  -0x4800f59,  -0x47a0f5a,  -0x4740f5c,
     -0x46e0f5e,  -0x4680f60,  -0x4620f61,  -0x45c0f63,
     -0x4560f65,  -0x4500f67,  -0x44a0f68,  -0x4430f6a,
     -0x43d0f6c,  -0x4370f6d,  -0x4310f6f,  -0x42b0f71,
     -0x4250f72,  -0x41f0f74,  -0x4190f76,  -0x4130f77,
     -0x40d0f79,  -0x4070f7a,  -0x4010f7c,  -0x3fb0f7d,
     -0x3f50f7f,  -0x3ee0f81,  -0x3e80f82,  -0x3e20f84,
     -0x3dc0f85,  -0x3d60f87,  -0x3d00f88,  -0x3ca0f8a,
     -0x3c40f8b,  -0x3be0f8d,  -0x3b80f8e,  -0x3b10f90,
     -0x3ab0f91,  -0x3a50f93,  -0x39f0f94,  -0x3990f95,
     -0x3930f97,  -0x38d0f98,  -0x3870f9a,  -0x3800f9b,
     -0x37a0f9c,  -0x3740f9e,  -0x36e0f9f,  -0x3680fa1,
     -0x3620fa2,  -0x35c0fa3,  -0x3550fa5,  -0x34f0fa6,
     -0x3490fa7,  -0x3430fa8,  -0x33d0faa,  -0x3370fab,
     -0x3310fac,  -0x32a0fae,  -0x3240faf,  -0x31e0fb0,
     -0x3180fb1,  -0x3120fb3,  -0x30c0fb4,  -0x3050fb5,
     -0x2ff0fb6,  -0x2f90fb7,  -0x2f30fb8,  -0x2ed0fba,
     -0x2e70fbb,  -0x2e00fbc,  -0x2da0fbd,  -0x2d40fbe,
     -0x2ce0fbf,  -0x2c80fc0,  -0x2c10fc2,  -0x2bb0fc3,
     -0x2b50fc4,  -0x2af0fc5,  -0x2a90fc6,  -0x2a20fc7,
     -0x29c0fc8,  -0x2960fc9,  -0x2900fca,  -0x28a0fcb,
     -0x2830fcc,  -0x27d0fcd,  -0x2770fce,  -0x2710fcf,
     -0x26b0fd0,  -0x2640fd1,  -0x25e0fd2,  -0x2580fd3,
     -0x2520fd4,  -0x24c0fd5,  -0x2450fd5,  -0x23f0fd6,
     -0x2390fd7,  -0x2330fd8,  -0x22c0fd9,  -0x2260fda,
     -0x2200fdb,  -0x21a0fdc,  -0x2140fdc,  -0x20d0fdd,
     -0x2070fde,  -0x2010fdf,  -0x1fb0fe0,  -0x1f40fe0,
     -0x1ee0fe1,  -0x1e80fe2,  -0x1e20fe3,  -0x1db0fe3,
     -0x1d50fe4,  -0x1cf0fe5,  -0x1c90fe6,  -0x1c20fe6,
     -0x1bc0fe7,  -0x1b60fe8,  -0x1b00fe8,  -0x1a90fe9,
     -0x1a30fea,  -0x19d0fea,  -0x1970feb,  -0x1900fec,
     -0x18a0fec,  -0x1840fed,  -0x17e0fed,  -0x1770fee,
     -0x1710fef,  -0x16b0fef,  -0x1650ff0,  -0x15e0ff0,
     -0x1580ff1,  -0x1520ff1,  -0x14c0ff2,  -0x1450ff2,
     -0x13f0ff3,  -0x1390ff3,  -0x1330ff4,  -0x12c0ff4,
     -0x1260ff5,  -0x1200ff5,  -0x11a0ff6,  -0x1130ff6,
     -0x10d0ff7,  -0x1070ff7,  -0x1000ff8,   -0xfa0ff8,
      -0xf40ff8,   -0xee0ff9,   -0xe70ff9,   -0xe10ff9,
      -0xdb0ffa,   -0xd50ffa,   -0xce0ffa,   -0xc80ffb,
      -0xc20ffb,   -0xbb0ffb,   -0xb50ffc,   -0xaf0ffc,
      -0xa90ffc,   -0xa20ffc,   -0x9c0ffd,   -0x960ffd,
      -0x8f0ffd,   -0x890ffd,   -0x830ffe,   -0x7d0ffe,
      -0x760ffe,   -0x700ffe,   -0x6a0ffe,   -0x640fff,
      -0x5d0fff,   -0x570fff,   -0x510fff,   -0x4a0fff,
      -0x440fff,   -0x3e0fff,   -0x381000,   -0x311000,
      -0x2b1000,   -0x251000,   -0x1e1000,   -0x181000,
      -0x121000,     -790528,     -331776,       61440,
          61440,      454656,      913408,    0x13f000,
       0x19f000,    0x1ff000,    0x26f000,    0x2cf000,
       0x32f000,    0x39f000,    0x3ff001,    0x45f001,
       0x4bf001,    0x52f001,    0x58f001,    0x5ef001,
       0x65f001,    0x6bf002,    0x71f002,    0x77f002,
       0x7ef002,    0x84f002,    0x8af003,    0x90f003,
       0x97f003,    0x9df003,    0xa3f004,    0xaaf004,
       0xb0f004,    0xb6f004,    0xbcf005,    0xc3f005,
       0xc9f005,    0xcff006,    0xd6f006,    0xdcf006,
       0xe2f007,    0xe8f007,    0xeff007,    0xf5f008,
       0xfbf008,   0x101f008,   0x108f009,   0x10ef009,
      0x114f00a,   0x11bf00a,   0x121f00b,   0x127f00b,
      0x12df00c,   0x134f00c,   0x13af00d,   0x140f00d,
      0x146f00e,   0x14df00e,   0x153f00f,   0x159f00f,
      0x15ff010,   0x166f010,   0x16cf011,   0x172f011,
      0x178f012,   0x17ff013,   0x185f013,   0x18bf014,
      0x191f014,   0x198f015,   0x19ef016,   0x1a4f016,
      0x1aaf017,   0x1b1f018,   0x1b7f018,   0x1bdf019,
      0x1c3f01a,   0x1caf01a,   0x1d0f01b,   0x1d6f01c,
      0x1dcf01d,   0x1e3f01d,   0x1e9f01e,   0x1eff01f,
      0x1f5f020,   0x1fcf020,   0x202f021,   0x208f022,
      0x20ef023,   0x215f024,   0x21bf024,   0x221f025,
      0x227f026,   0x22df027,   0x234f028,   0x23af029,
      0x240f02a,   0x246f02b,   0x24df02b,   0x253f02c,
      0x259f02d,   0x25ff02e,   0x265f02f,   0x26cf030,
      0x272f031,   0x278f032,   0x27ef033,   0x284f034,
      0x28bf035,   0x291f036,   0x297f037,   0x29df038,
      0x2a3f039,   0x2aaf03a,   0x2b0f03b,   0x2b6f03c,
      0x2bcf03d,   0x2c2f03e,   0x2c9f040,   0x2cff041,
      0x2d5f042,   0x2dbf043,   0x2e1f044,   0x2e8f045,
      0x2eef046,   0x2f4f048,   0x2faf049,   0x300f04a,
      0x306f04b,   0x30df04c,   0x313f04d,   0x319f04f,
      0x31ff050,   0x325f051,   0x32bf052,   0x332f054,
      0x338f055,   0x33ef056,   0x344f058,   0x34af059,
      0x350f05a,   0x356f05b,   0x35df05d,   0x363f05e,
      0x369f05f,   0x36ff061,   0x375f062,   0x37bf064,
      0x381f065,   0x388f066,   0x38ef068,   0x394f069,
      0x39af06b,   0x3a0f06c,   0x3a6f06d,   0x3acf06f,
      0x3b2f070,   0x3b9f072,   0x3bff073,   0x3c5f075,
      0x3cbf076,   0x3d1f078,   0x3d7f079,   0x3ddf07b,
      0x3e3f07c,   0x3e9f07e,   0x3eff07f,   0x3f6f081,
      0x3fcf083,   0x402f084,   0x408f086,   0x40ef087,
      0x414f089,   0x41af08a,   0x420f08c,   0x426f08e,
      0x42cf08f,   0x432f091,   0x438f093,   0x43ef094,
      0x444f096,   0x44bf098,   0x451f099,   0x457f09b,
      0x45df09d,   0x463f09f,   0x469f0a0,   0x46ff0a2,
      0x475f0a4,   0x47bf0a6,   0x481f0a7,   0x487f0a9,
      0x48df0ab,   0x493f0ad,   0x499f0af,   0x49ff0b0,
      0x4a5f0b2,   0x4abf0b4,   0x4b1f0b6,   0x4b7f0b8,
      0x4bdf0ba,   0x4c3f0bb,   0x4c9f0bd,   0x4cff0bf,
      0x4d5f0c1,   0x4dbf0c3,   0x4e1f0c5,   0x4e7f0c7,
      0x4edf0c9,   0x4f3f0cb,   0x4f9f0cd,   0x4fff0cf,
      0x505f0d1,   0x50bf0d3,   0x511f0d5,   0x517f0d7,
      0x51df0d9,   0x523f0db,   0x529f0dd,   0x52ff0df,
      0x534f0e1,   0x53af0e3,   0x540f0e5,   0x546f0e7,
      0x54cf0e9,   0x552f0eb,   0x558f0ed,   0x55ef0ef,
      0x564f0f2,   0x56af0f4,   0x570f0f6,   0x576f0f8,
      0x57cf0fa,   0x581f0fc,   0x587f0fe,   0x58df101,
      0x593f103,   0x599f105,   0x59ff107,   0x5a5f109,
      0x5abf10c,   0x5b1f10e,   0x5b6f110,   0x5bcf112,
      0x5c2f115,   0x5c8f117,   0x5cef119,   0x5d4f11c,
      0x5daf11e,   0x5dff120,   0x5e5f123,   0x5ebf125,
      0x5f1f127,   0x5f7f12a,   0x5fdf12c,   0x602f12e,
      0x608f131,   0x60ef133,   0x614f135,   0x61af138,
      0x61ff13a,   0x625f13d,   0x62bf13f,   0x631f141,
      0x637f144,   0x63cf146,   0x642f149,   0x648f14b,
      0x64ef14e,   0x654f150,   0x659f153,   0x65ff155,
      0x665f158,   0x66bf15a,   0x670f15d,   0x676f15f,
      0x67cf162,   0x682f165,   0x687f167,   0x68df16a,
      0x693f16c,   0x699f16f,   0x69ef171,   0x6a4f174,
      0x6aaf177,   0x6aff179,   0x6b5f17c,   0x6bbf17f,
      0x6c1f181,   0x6c6f184,   0x6ccf187,   0x6d2f189,
      0x6d7f18c,   0x6ddf18f,   0x6e3f191,   0x6e8f194,
      0x6eef197,   0x6f4f19a,   0x6f9f19c,   0x6fff19f,
      0x705f1a2,   0x70af1a5,   0x710f1a7,   0x715f1aa,
      0x71bf1ad,   0x721f1b0,   0x726f1b3,   0x72cf1b5,
      0x732f1b8,   0x737f1bb,   0x73df1be,   0x742f1c1,
      0x748f1c4,   0x74ef1c6,   0x753f1c9,   0x759f1cc,
      0x75ef1cf,   0x764f1d2,   0x76af1d5,   0x76ff1d8,
      0x775f1db,   0x77af1de,   0x780f1e1,   0x785f1e4,
      0x78bf1e7,   0x790f1ea,   0x796f1ed,   0x79bf1f0,
      0x7a1f1f3,   0x7a6f1f6,   0x7acf1f9,   0x7b2f1fc,
      0x7b7f1ff,   0x7bdf202,   0x7c2f205,   0x7c8f208,
      0x7cdf20b,   0x7d2f20e,   0x7d8f211,   0x7ddf214,
      0x7e3f217,   0x7e8f21a,   0x7eef21d,   0x7f3f221,
      0x7f9f224,   0x7fef227,   0x804f22a,   0x809f22d,
      0x80ef230,   0x814f234,   0x819f237,   0x81ff23a,
      0x824f23d,   0x82af240,   0x82ff244,   0x834f247,
      0x83af24a,   0x83ff24d,   0x845f250,   0x84af254,
      0x84ff257,   0x855f25a,   0x85af25e,   0x85ff261,
      0x865f264,   0x86af267,   0x86ff26b,   0x875f26e,
      0x87af271,   0x87ff275,   0x885f278,   0x88af27b,
      0x88ff27f,   0x895f282,   0x89af286,   0x89ff289,
      0x8a5f28c,   0x8aaf290,   0x8aff293,   0x8b4f297,
      0x8baf29a,   0x8bff29e,   0x8c4f2a1,   0x8c9f2a4,
      0x8cff2a8,   0x8d4f2ab,   0x8d9f2af,   0x8def2b2,
      0x8e4f2b6,   0x8e9f2b9,   0x8eef2bd,   0x8f3f2c0,
      0x8f8f2c4,   0x8fef2c7,   0x903f2cb,   0x908f2ce,
      0x90df2d2,   0x912f2d6,   0x918f2d9,   0x91df2dd,
      0x922f2e0,   0x927f2e4,   0x92cf2e8,   0x931f2eb,
      0x937f2ef,   0x93cf2f2,   0x941f2f6,   0x946f2fa,
      0x94bf2fd,   0x950f301,   0x955f305,   0x95af308,
      0x95ff30c,   0x965f310,   0x96af313,   0x96ff317,
      0x974f31b,   0x979f31f,   0x97ef322,   0x983f326,
      0x988f32a,   0x98df32e,   0x992f331,   0x997f335,
      0x99cf339,   0x9a1f33d,   0x9a6f340,   0x9abf344,
      0x9b0f348,   0x9b5f34c,   0x9baf350,   0x9bff354,
      0x9c4f357,   0x9c9f35b,   0x9cef35f,   0x9d3f363,
      0x9d8f367,   0x9ddf36b,   0x9e2f36f,   0x9e7f372,
      0x9ecf376,   0x9f1f37a,   0x9f6f37e,   0x9fbf382,
      0x9fff386,   0xa04f38a,   0xa09f38e,   0xa0ef392,
      0xa13f396,   0xa18f39a,   0xa1df39e,   0xa22f3a2,
      0xa26f3a6,   0xa2bf3aa,   0xa30f3ae,   0xa35f3b2,
      0xa3af3b6,   0xa3ff3ba,   0xa44f3be,   0xa48f3c2,
      0xa4df3c6,   0xa52f3ca,   0xa57f3ce,   0xa5cf3d2,
      0xa60f3d6,   0xa65f3da,   0xa6af3de,   0xa6ff3e2,
      0xa73f3e7,   0xa78f3eb,   0xa7df3ef,   0xa82f3f3,
      0xa86f3f7,   0xa8bf3fb,   0xa90f3ff,   0xa95f404,
      0xa99f408,   0xa9ef40c,   0xaa3f410,   0xaa7f414,
      0xaacf418,   0xab1f41d,   0xab5f421,   0xabaf425,
      0xabff429,   0xac3f42e,   0xac8f432,   0xacdf436,
      0xad1f43a,   0xad6f43f,   0xadbf443,   0xadff447,
      0xae4f44b,   0xae8f450,   0xaedf454,   0xaf2f458,
      0xaf6f45d,   0xafbf461,   0xafff465,   0xb04f469,
      0xb08f46e,   0xb0df472,   0xb11f477,   0xb16f47b,
      0xb1bf47f,   0xb1ff484,   0xb24f488,   0xb28f48c,
      0xb2df491,   0xb31f495,   0xb36f49a,   0xb3af49e,
      0xb3ef4a2,   0xb43f4a7,   0xb47f4ab,   0xb4cf4b0,
      0xb50f4b4,   0xb55f4b9,   0xb59f4bd,   0xb5ef4c2,
      0xb62f4c6,   0xb66f4ca,   0xb6bf4cf,   0xb6ff4d3,
      0xb74f4d8,   0xb78f4dc,   0xb7cf4e1,   0xb81f4e5,
      0xb85f4ea,   0xb89f4ef,   0xb8ef4f3,   0xb92f4f8,
      0xb97f4fc,   0xb9bf501,   0xb9ff505,   0xba3f50a,
      0xba8f50e,   0xbacf513,   0xbb0f518,   0xbb5f51c,
      0xbb9f521,   0xbbdf525,   0xbc1f52a,   0xbc6f52f,
      0xbcaf533,   0xbcef538,   0xbd2f53d,   0xbd7f541,
      0xbdbf546,   0xbdff54b,   0xbe3f54f,   0xbe8f554,
      0xbecf559,   0xbf0f55d,   0xbf4f562,   0xbf8f567,
      0xbfcf56b,   0xc01f570,   0xc05f575,   0xc09f57a,
      0xc0df57e,   0xc11f583,   0xc15f588,   0xc19f58d,
      0xc1ef591,   0xc22f596,   0xc26f59b,   0xc2af5a0,
      0xc2ef5a4,   0xc32f5a9,   0xc36f5ae,   0xc3af5b3,
      0xc3ef5b8,   0xc42f5bc,   0xc46f5c1,   0xc4af5c6,
      0xc4ef5cb,   0xc52f5d0,   0xc56f5d5,   0xc5af5da,
      0xc5ef5de,   0xc62f5e3,   0xc66f5e8,   0xc6af5ed,
      0xc6ef5f2,   0xc72f5f7,   0xc76f5fc,   0xc7af601,
      0xc7ef605,   0xc82f60a,   0xc86f60f,   0xc8af614,
      0xc8ef619,   0xc91f61e,   0xc95f623,   0xc99f628,
      0xc9df62d,   0xca1f632,   0xca5f637,   0xca9f63c,
      0xcacf641,   0xcb0f646,   0xcb4f64b,   0xcb8f650,
      0xcbcf655,   0xcc0f65a,   0xcc3f65f,   0xcc7f664,
      0xccbf669,   0xccff66e,   0xcd2f673,   0xcd6f678,
      0xcdaf67d,   0xcdef682,   0xce1f687,   0xce5f68c,
      0xce9f691,   0xcedf696,   0xcf0f69b,   0xcf4f6a1,
      0xcf8f6a6,   0xcfbf6ab,   0xcfff6b0,   0xd03f6b5,
      0xd06f6ba,   0xd0af6bf,   0xd0ef6c4,   0xd11f6c9,
      0xd15f6cf,   0xd18f6d4,   0xd1cf6d9,   0xd20f6de,
      0xd23f6e3,   0xd27f6e8,   0xd2af6ee,   0xd2ef6f3,
      0xd32f6f8,   0xd35f6fd,   0xd39f702,   0xd3cf708,
      0xd40f70d,   0xd43f712,   0xd47f717,   0xd4af71c,
      0xd4ef722,   0xd51f727,   0xd55f72c,   0xd58f731,
      0xd5cf737,   0xd5ff73c,   0xd62f741,   0xd66f746,
      0xd69f74c,   0xd6df751,   0xd70f756,   0xd74f75b,
      0xd77f761,   0xd7af766,   0xd7ef76b,   0xd81f771,
      0xd85f776,   0xd88f77b,   0xd8bf781,   0xd8ff786,
      0xd92f78b,   0xd95f791,   0xd99f796,   0xd9cf79b,
      0xd9ff7a1,   0xda2f7a6,   0xda6f7ab,   0xda9f7b1,
      0xdacf7b6,   0xdb0f7bb,   0xdb3f7c1,   0xdb6f7c6,
      0xdb9f7cc,   0xdbcf7d1,   0xdc0f7d6,   0xdc3f7dc,
      0xdc6f7e1,   0xdc9f7e7,   0xdccf7ec,   0xdd0f7f2,
      0xdd3f7f7,   0xdd6f7fc,   0xdd9f802,   0xddcf807,
      0xddff80d,   0xde3f812,   0xde6f818,   0xde9f81d,
      0xdecf823,   0xdeff828,   0xdf2f82e,   0xdf5f833,
      0xdf8f838,   0xdfbf83e,   0xdfef843,   0xe01f849,
      0xe04f84e,   0xe07f854,   0xe0af85a,   0xe0df85f,
      0xe10f865,   0xe13f86a,   0xe16f870,   0xe19f875,
      0xe1cf87b,   0xe1ff880,   0xe22f886,   0xe25f88b,
      0xe28f891,   0xe2bf896,   0xe2ef89c,   0xe31f8a2,
      0xe34f8a7,   0xe37f8ad,   0xe3af8b2,   0xe3cf8b8,
      0xe3ff8be,   0xe42f8c3,   0xe45f8c9,   0xe48f8ce,
      0xe4bf8d4,   0xe4df8da,   0xe50f8df,   0xe53f8e5,
      0xe56f8eb,   0xe59f8f0,   0xe5bf8f6,   0xe5ef8fb,
      0xe61f901,   0xe64f907,   0xe66f90c,   0xe69f912,
      0xe6cf918,   0xe6ff91d,   0xe71f923,   0xe74f929,
      0xe77f92e,   0xe79f934,   0xe7cf93a,   0xe7ff93f,
      0xe81f945,   0xe84f94b,   0xe87f951,   0xe89f956,
      0xe8cf95c,   0xe8ff962,   0xe91f967,   0xe94f96d,
      0xe96f973,   0xe99f979,   0xe9bf97e,   0xe9ef984,
      0xea1f98a,   0xea3f990,   0xea6f995,   0xea8f99b,
      0xeabf9a1,   0xeadf9a7,   0xeb0f9ac,   0xeb2f9b2,
      0xeb5f9b8,   0xeb7f9be,   0xebaf9c4,   0xebcf9c9,
      0xebff9cf,   0xec1f9d5,   0xec3f9db,   0xec6f9e1,
      0xec8f9e6,   0xecbf9ec,   0xecdf9f2,   0xecff9f8,
      0xed2f9fe,   0xed4fa03,   0xed6fa09,   0xed9fa0f,
      0xedbfa15,   0xeddfa1b,   0xee0fa21,   0xee2fa26,
      0xee4fa2c,   0xee7fa32,   0xee9fa38,   0xeebfa3e,
      0xeeefa44,   0xef0fa4a,   0xef2fa4f,   0xef4fa55,
      0xef7fa5b,   0xef9fa61,   0xefbfa67,   0xefdfa6d,
      0xefffa73,   0xf02fa79,   0xf04fa7f,   0xf06fa84,
      0xf08fa8a,   0xf0afa90,   0xf0cfa96,   0xf0efa9c,
      0xf11faa2,   0xf13faa8,   0xf15faae,   0xf17fab4,
      0xf19faba,   0xf1bfac0,   0xf1dfac6,   0xf1ffacc,
      0xf21fad1,   0xf23fad7,   0xf25fadd,   0xf27fae3,
      0xf29fae9,   0xf2bfaef,   0xf2dfaf5,   0xf2ffafb,
      0xf31fb01,   0xf33fb07,   0xf35fb0d,   0xf37fb13,
      0xf39fb19,   0xf3bfb1f,   0xf3dfb25,   0xf3ffb2b,
      0xf41fb31,   0xf43fb37,   0xf45fb3d,   0xf46fb43,
      0xf48fb49,   0xf4afb4f,   0xf4cfb55,   0xf4efb5b,
      0xf50fb61,   0xf51fb67,   0xf53fb6d,   0xf55fb73,
      0xf57fb79,   0xf59fb7f,   0xf5afb85,   0xf5cfb8b,
      0xf5efb91,   0xf60fb97,   0xf61fb9d,   0xf63fba3,
      0xf65fba9,   0xf67fbaf,   0xf68fbb5,   0xf6afbbc,
      0xf6cfbc2,   0xf6dfbc8,   0xf6ffbce,   0xf71fbd4,
      0xf72fbda,   0xf74fbe0,   0xf76fbe6,   0xf77fbec,
      0xf79fbf2,   0xf7afbf8,   0xf7cfbfe,   0xf7dfc04,
      0xf7ffc0a,   0xf81fc11,   0xf82fc17,   0xf84fc1d,
      0xf85fc23,   0xf87fc29,   0xf88fc2f,   0xf8afc35,
      0xf8bfc3b,   0xf8dfc41,   0xf8efc47,   0xf90fc4e,
      0xf91fc54,   0xf93fc5a,   0xf94fc60,   0xf95fc66,
      0xf97fc6c,   0xf98fc72,   0xf9afc78,   0xf9bfc7f,
      0xf9cfc85,   0xf9efc8b,   0xf9ffc91,   0xfa1fc97,
      0xfa2fc9d,   0xfa3fca3,   0xfa5fcaa,   0xfa6fcb0,
      0xfa7fcb6,   0xfa8fcbc,   0xfaafcc2,   0xfabfcc8,
      0xfacfcce,   0xfaefcd5,   0xfaffcdb,   0xfb0fce1,
      0xfb1fce7,   0xfb3fced,   0xfb4fcf3,   0xfb5fcfa,
      0xfb6fd00,   0xfb7fd06,   0xfb8fd0c,   0xfbafd12,
      0xfbbfd18,   0xfbcfd1f,   0xfbdfd25,   0xfbefd2b,
      0xfbffd31,   0xfc0fd37,   0xfc2fd3e,   0xfc3fd44,
      0xfc4fd4a,   0xfc5fd50,   0xfc6fd56,   0xfc7fd5d,
      0xfc8fd63,   0xfc9fd69,   0xfcafd6f,   0xfcbfd75,
      0xfccfd7c,   0xfcdfd82,   0xfcefd88,   0xfcffd8e,
      0xfd0fd94,   0xfd1fd9b,   0xfd2fda1,   0xfd3fda7,
      0xfd4fdad,   0xfd5fdb3,   0xfd5fdba,   0xfd6fdc0,
      0xfd7fdc6,   0xfd8fdcc,   0xfd9fdd3,   0xfdafdd9,
      0xfdbfddf,   0xfdcfde5,   0xfdcfdeb,   0xfddfdf2,
      0xfdefdf8,   0xfdffdfe,   0xfe0fe04,   0xfe0fe0b,
      0xfe1fe11,   0xfe2fe17,   0xfe3fe1d,   0xfe3fe24,
      0xfe4fe2a,   0xfe5fe30,   0xfe6fe36,   0xfe6fe3d,
      0xfe7fe43,   0xfe8fe49,   0xfe8fe4f,   0xfe9fe56,
      0xfeafe5c,   0xfeafe62,   0xfebfe68,   0xfecfe6f,
      0xfecfe75,   0xfedfe7b,   0xfedfe81,   0xfeefe88,
      0xfeffe8e,   0xfeffe94,   0xff0fe9a,   0xff0fea1,
      0xff1fea7,   0xff1fead,   0xff2feb3,   0xff2feba,
      0xff3fec0,   0xff3fec6,   0xff4fecc,   0xff4fed3,
      0xff5fed9,   0xff5fedf,   0xff6fee5,   0xff6feec,
      0xff7fef2,   0xff7fef8,   0xff8feff,   0xff8ff05,
      0xff8ff0b,   0xff9ff11,   0xff9ff18,   0xff9ff1e,
      0xffaff24,   0xffaff2a,   0xffaff31,   0xffbff37,
      0xffbff3d,   0xffbff44,   0xffcff4a,   0xffcff50,
      0xffcff56,   0xffcff5d,   0xffdff63,   0xffdff69,
      0xffdff70,   0xffdff76,   0xffeff7c,   0xffeff82,
      0xffeff89,   0xffeff8f,   0xffeff95,   0xfffff9b,
      0xfffffa2,   0xfffffa8,   0xfffffae,   0xfffffb5,
      0xfffffbb,   0xfffffc1,  0x1000ffc7,  0x1000ffce,
     0x1000ffd4,  0x1000ffda,  0x1000ffe1,  0x1000ffe7,
     0x1000ffed,  0x1000fff3,  0x1000fffa,  0x10000000
};
// GLOBAL: 0x004796e0
s16 g_4796e0[192] =
{
    4096, 4127, 4159, 4190, 4222, 4252, 4283, 4314, 4344, 4374, 4404, 4434, 4463, 4492, 4521, 4550,
    4579, 4608, 4636, 4664, 4692, 4720, 4748, 4775, 4802, 4830, 4857, 4884, 4910, 4937, 4964, 4990,
    5016, 5042, 5068, 5094, 5120, 5145, 5170, 5196, 5221, 5246, 5271, 5296, 5320, 5345, 5369, 5394,
    5418, 5442, 5466, 5490, 5514, 5538, 5561, 5585, 5608, 5632, 5655, 5678, 5701, 5724, 5747, 5769,
    5792, 5815, 5837, 5860, 5882, 5904, 5926, 5948, 5970, 5992, 6014, 6036, 6058, 6079, 6101, 6122,
    6144, 6165, 6186, 6207, 6228, 6249, 6270, 6291, 6312, 6333, 6353, 6374, 6394, 6415, 6435, 6456,
    6476, 6496, 6516, 6536, 6556, 6576, 6596, 6616, 6636, 6656, 6675, 6695, 6714, 6734, 6753, 6773,
    6792, 6811, 6830, 6850, 6869, 6888, 6907, 6926, 6945, 6963, 6982, 7001, 7020, 7038, 7057, 7075,
    7094, 7112, 7131, 7149, 7168, 7186, 7204, 7222, 7240, 7258, 7276, 7294, 7312, 7330, 7348, 7366,
    7384, 7401, 7419, 7437, 7454, 7472, 7489, 7507, 7524, 7542, 7559, 7576, 7594, 7611, 7628, 7645,
    7662, 7680, 7697, 7714, 7731, 7747, 7764, 7781, 7798, 7815, 7832, 7848, 7865, 7882, 7898, 7915,
    7931, 7948, 7964, 7981, 7997, 8014, 8030, 8046, 8062, 8079, 8095, 8111, 8127, 8143, 8159, 8175
};
// GLOBAL: 0x00479bb0
s16 g_479bb0[1026] =
{
      0,   1,   2,   2,   3,   3,   4,   5,   5,   6,   7,   7,   8,   9,   9,  10,
     10,  11,  12,  12,  13,  14,  14,  15,  16,  16,  17,  17,  18,  19,  19,  20,
     21,  21,  22,  23,  23,  24,  24,  25,  26,  26,  27,  28,  28,  29,  30,  30,
     31,  31,  32,  33,  33,  34,  35,  35,  36,  36,  37,  38,  38,  39,  40,  40,
     41,  42,  42,  43,  43,  44,  45,  45,  46,  47,  47,  48,  49,  49,  50,  50,
     51,  52,  52,  53,  54,  54,  55,  55,  56,  57,  57,  58,  59,  59,  60,  61,
     61,  62,  62,  63,  64,  64,  65,  66,  66,  67,  67,  68,  69,  69,  70,  71,
     71,  72,  73,  73,  74,  74,  75,  76,  76,  77,  78,  78,  79,  79,  80,  81,
     81,  82,  83,  83,  84,  84,  85,  86,  86,  87,  88,  88,  89,  89,  90,  91,
     91,  92,  93,  93,  94,  94,  95,  96,  96,  97,  98,  98,  99,  99, 100, 101,
    101, 102, 103, 103, 104, 104, 105, 106, 106, 107, 107, 108, 109, 109, 110, 111,
    111, 112, 112, 113, 114, 114, 115, 116, 116, 117, 117, 118, 119, 119, 120, 120,
    121, 122, 122, 123, 124, 124, 125, 125, 126, 127, 127, 128, 128, 129, 130, 130,
    131, 131, 132, 133, 133, 134, 135, 135, 136, 136, 137, 138, 138, 139, 139, 140,
    141, 141, 142, 142, 143, 144, 144, 145, 145, 146, 147, 147, 148, 148, 149, 150,
    150, 151, 152, 152, 153, 153, 154, 155, 155, 156, 156, 157, 158, 158, 159, 159,
    160, 161, 161, 162, 162, 163, 164, 164, 165, 165, 166, 166, 167, 168, 168, 169,
    169, 170, 171, 171, 172, 172, 173, 174, 174, 175, 175, 176, 177, 177, 178, 178,
    179, 180, 180, 181, 181, 182, 182, 183, 184, 184, 185, 185, 186, 187, 187, 188,
    188, 189, 190, 190, 191, 191, 192, 192, 193, 194, 194, 195, 195, 196, 197, 197,
    198, 198, 199, 199, 200, 201, 201, 202, 202, 203, 203, 204, 205, 205, 206, 206,
    207, 207, 208, 209, 209, 210, 210, 211, 211, 212, 213, 213, 214, 214, 215, 215,
    216, 217, 217, 218, 218, 219, 219, 220, 221, 221, 222, 222, 223, 223, 224, 225,
    225, 226, 226, 227, 227, 228, 228, 229, 230, 230, 231, 231, 232, 232, 233, 234,
    234, 235, 235, 236, 236, 237, 237, 238, 239, 239, 240, 240, 241, 241, 242, 242,
    243, 244, 244, 245, 245, 246, 246, 247, 247, 248, 248, 249, 250, 250, 251, 251,
    252, 252, 253, 253, 254, 254, 255, 256, 256, 257, 257, 258, 258, 259, 259, 260,
    260, 261, 262, 262, 263, 263, 264, 264, 265, 265, 266, 266, 267, 267, 268, 269,
    269, 270, 270, 271, 271, 272, 272, 273, 273, 274, 274, 275, 275, 276, 276, 277,
    278, 278, 279, 279, 280, 280, 281, 281, 282, 282, 283, 283, 284, 284, 285, 285,
    286, 286, 287, 288, 288, 289, 289, 290, 290, 291, 291, 292, 292, 293, 293, 294,
    294, 295, 295, 296, 296, 297, 297, 298, 298, 299, 299, 300, 300, 301, 301, 302,
    302, 303, 303, 304, 304, 305, 305, 306, 307, 307, 308, 308, 309, 309, 310, 310,
    311, 311, 312, 312, 313, 313, 314, 314, 315, 315, 316, 316, 317, 317, 318, 318,
    319, 319, 320, 320, 321, 321, 322, 322, 322, 323, 323, 324, 324, 325, 325, 326,
    326, 327, 327, 328, 328, 329, 329, 330, 330, 331, 331, 332, 332, 333, 333, 334,
    334, 335, 335, 336, 336, 337, 337, 338, 338, 339, 339, 340, 340, 340, 341, 341,
    342, 342, 343, 343, 344, 344, 345, 345, 346, 346, 347, 347, 348, 348, 349, 349,
    349, 350, 350, 351, 351, 352, 352, 353, 353, 354, 354, 355, 355, 356, 356, 356,
    357, 357, 358, 358, 359, 359, 360, 360, 361, 361, 362, 362, 362, 363, 363, 364,
    364, 365, 365, 366, 366, 367, 367, 368, 368, 368, 369, 369, 370, 370, 371, 371,
    372, 372, 372, 373, 373, 374, 374, 375, 375, 376, 376, 377, 377, 377, 378, 378,
    379, 379, 380, 380, 381, 381, 381, 382, 382, 383, 383, 384, 384, 385, 385, 385,
    386, 386, 387, 387, 388, 388, 388, 389, 389, 390, 390, 391, 391, 391, 392, 392,
    393, 393, 394, 394, 395, 395, 395, 396, 396, 397, 397, 398, 398, 398, 399, 399,
    400, 400, 401, 401, 401, 402, 402, 403, 403, 403, 404, 404, 405, 405, 406, 406,
    406, 407, 407, 408, 408, 409, 409, 409, 410, 410, 411, 411, 411, 412, 412, 413,
    413, 413, 414, 414, 415, 415, 416, 416, 416, 417, 417, 418, 418, 418, 419, 419,
    420, 420, 420, 421, 421, 422, 422, 422, 423, 423, 424, 424, 425, 425, 425, 426,
    426, 427, 427, 427, 428, 428, 429, 429, 429, 430, 430, 431, 431, 431, 432, 432,
    432, 433, 433, 434, 434, 434, 435, 435, 436, 436, 436, 437, 437, 438, 438, 438,
    439, 439, 440, 440, 440, 441, 441, 441, 442, 442, 443, 443, 443, 444, 444, 445,
    445, 445, 446, 446, 446, 447, 447, 448, 448, 448, 449, 449, 450, 450, 450, 451,
    451, 451, 452, 452, 453, 453, 453, 454, 454, 454, 455, 455, 456, 456, 456, 457,
    457, 457, 458, 458, 459, 459, 459, 460, 460, 460, 461, 461, 461, 462, 462, 463,
    463, 463, 464, 464, 464, 465, 465, 465, 466, 466, 467, 467, 467, 468, 468, 468,
    469, 469, 469, 470, 470, 471, 471, 471, 472, 472, 472, 473, 473, 473, 474, 474,
    474, 475, 475, 476, 476, 476, 477, 477, 477, 478, 478, 478, 479, 479, 479, 480,
    480, 480, 481, 481, 481, 482, 482, 483, 483, 483, 484, 484, 484, 485, 485, 485,
    486, 486, 486, 487, 487, 487, 488, 488, 488, 489, 489, 489, 490, 490, 490, 491,
    491, 491, 492, 492, 492, 493, 493, 493, 494, 494, 494, 495, 495, 495, 496, 496,
    496, 497, 497, 497, 498, 498, 498, 499, 499, 499, 500, 500, 500, 501, 501, 501,
    502, 502, 502, 503, 503, 503, 504, 504, 504, 505, 505, 505, 506, 506, 506, 507,
    507, 507, 508, 508, 508, 509, 509, 509, 510, 510, 510, 511, 511, 511, 511, 512,
    512,   0
};

// GLOBAL: 0x00544588
s32 g_544588;
// GLOBAL: 0x0054458c
s32 g_54458c;
// GLOBAL: 0x005445a0
MATRIX g_5445a0;
// GLOBAL: 0x005445c0
s32 g_5445c0;
// GLOBAL: 0x005445d0
MATRIX g_5445d0[20];
// GLOBAL: 0x00544850
EVECTOR *g_544850;
// GLOBAL: 0x00544854
s32 g_544854;

// GLOBAL: 0x00544590
s32 g_544590;
// GLOBAL: 0x005445c4
s32 g_5445c4;

// FUNCTION: 0x00448990
void sub_448990(u32 buttons)
{
    u32 pressed;
    s32 i;

    pressed = buttons & ~g_471e60;
    g_471e60 = buttons;
    if (pressed == 0)
    {
        return;
    }
    if (g_471e5c == -1)
    {
        for (i = 0; i < 3; i++)
        {
            if (g_471df8[i][0] == pressed)
            {
                g_471e58 = 1;
                g_471e5c = i;
            }
        }
        return;
    }
    if (g_471df8[g_471e5c][g_471e58] == pressed)
    {
        g_471e58++;
        if (g_471e58 != 8)
        {
            return;
        }
        sub_41d070(1, 0, 0, 128, 0);
        switch (g_471e5c)
        {
        case 0:
            g_race.unk_180 = 1;
            g_race.unk_164 = g_race.unk_164 == 0;
            sub_40e430();
            break;
        case 1:
            g_race.unk_184 = 1;
            g_race.unk_168 = g_race.unk_168 == 0;
            break;
        case 2:
            g_race.unk_18c = 1;
            g_race.unk_170 = g_race.unk_170 == 0;
            break;
        }
        g_game->unk_65[0] = 1;
        g_471e58 = 0;
        g_471e5c = -1;
        return;
    }
    g_471e58 = 0;
    g_471e5c = -1;
}

// FUNCTION: 0x00448ad0
void sub_448ad0(void)
{
    sub_450fd0(g_game->gameType == 9);
    if (g_race.unk_11c)
    {
        sub_448990(sub_450eb0());
    }
    if (g_race.unk_130 && (sub_4512c0() || (sub_450eb0() & 0x7fff)))
    {
        g_race.unk_dc = g_race.unk_10c = 1;
    }
}

// FUNCTION: 0x00448b30
void sub_448b30(void)
{
    screenPoint_t position;

    if (!g_race.unk_124)
    {
        sub_45f150();
        sub_45f020();
        g_race.unk_124 = 1;
        if (g_4734cc)
        {
            position.x = 160;
            position.y = 270;
            sub_420bd0("PAUSED", 303, -1);
        }
        else
        {
            position.x = 0;
            position.y = 100;
            sub_420bd0("PAUSED", 130, -1);
        }
        g_race.unk_144 = sub_420d40(0, &position, ICON_VISIBLE, 160, 80);
        position.x += 160;
        g_race.unk_148 = sub_420d40(0, &position, ICON_VISIBLE, 160, 80);
    }
    if (!g_4734d4)
    {
        g_race.unk_11c = 0;
        g_race.unk_124 = 0;
        sub_420c50();
        if (g_race.unk_144)
        {
            sub_420eb0(g_race.unk_144);
        }
        if (g_race.unk_148)
        {
            sub_420eb0(g_race.unk_148);
        }
        sub_45f170();
        sub_45f340(g_race.track);
    }
}

// FUNCTION: 0x00448c30
s32 sub_448c30(void)
{
    return g_race.unk_11c;
}

/* Whether the disc is in the drive: sub_4133f0 finds the drive */
// FUNCTION: 0x00448c40
s32 sub_448c40(void)
{
    char path[512];
    WIN32_FIND_DATA found;
    HANDLE search;

    if (!sub_4133f0(0, path))
    {
        return 0;
    }
    strcat(path, "micro.eng");
    search = FindFirstFile(path, &found);
    FindClose(search);
    return search != INVALID_HANDLE_VALUE;
}

// FUNCTION: 0x00448cd0
void sub_448cd0(light_t *light)
{
    light->red = light->green = light->blue = 0;
    light->direction.vx = light->direction.vy = light->direction.vz = 0;
    light->unk_14 = 0;
    light->next = NULL;
}

// FUNCTION: 0x00448cf0
void sub_448cf0(light_t *light)
{
    if (!light->next)
    {
        light->next = g_471ed0;
        g_471ed0 = light;
    }
}

// FUNCTION: 0x00448d10
void sub_448d10(light_t *light, s16 heading, s16 height)
{
    SVECTOR rotation, forward;
    MATRIX m;

    rotation.vx = 0;
    rotation.vy = (heading << 12) / -360;
    rotation.vz = (height << 12) / -360;
    rotation.pad = forward.vy = 0;
    forward.vx = -ONE;
    forward.vz = 0;
    forward.pad = 0;
    RotMatrix(&rotation, &m);
    TransMatrix(&m, &g_471e78);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    sub_4491c0(&forward, &g_5445a0, &light->direction);
}

// FUNCTION: 0x00448da0
void sub_448da0(light_t *light, u8 red, u8 green, u8 blue)
{
    light->red = (red << 12) / 256;
    light->green = (green << 12) / 256;
    light->blue = (blue << 12) / 256;
}

// FUNCTION: 0x00448df0
void sub_448df0(u8 red, u8 green, u8 blue)
{
    sub_44a7f0(red, green, blue);
    g_race.unk_3fa.vx = red;
    g_race.unk_3fa.vy = green;
    g_race.unk_3fa.vz = blue;
}

// FUNCTION: 0x00448e50
void sub_448e50(void)
{
    light_t *light;
    s32 i;

    light = g_471ed0;
    for (i = 0; i < 3; i++)
    {
        if (!light)
        {
            break;
        }
        g_471e90.m[i][0] = light->direction.vx;
        g_471e90.m[i][1] = light->direction.vy;
        g_471e90.m[i][2] = light->direction.vz;
        g_471eb0.m[0][i] = light->red;
        g_471eb0.m[1][i] = light->green;
        g_471eb0.m[2][i] = light->blue;
        light = light->next;
    }
    SetColorMatrix(&g_471eb0);
    SetLightMatrix(&g_471e90);
    sub_44a7c0(&g_471eb0, &g_race.unk_2b8);
    sub_44a7c0(&g_471e90, &g_race.unk_2f8);
}

// FUNCTION: 0x00448ee0
s32 sub_448ee0(u32 a)
{
    u32 b;

    if (a == 0)
        return 32;
    b = a >> 24;
    if (b)
        return g_471ed8[b];
    b = a >> 16;
    if (b)
        return g_471ed8[b] + 8;
    b = a >> 8;
    if (b)
        return g_471ed8[b] + 16;
    return g_471ed8[a] + 24;
}

// FUNCTION: 0x00448f40
s32 SquareRoot12(u32 a)
{
    s32 lz, shift;
    u32 half;

    if (a == 0)
        return 0;
    lz = sub_448ee0(a) & ~1;
    half = (u32)(31 - lz) >> 1;
    shift = lz - 24;
    if (shift >= 0)
        a <<= shift;
    else
        a >>= 24 - lz;
    return (u32)(g_4796e0[a - 64] << half) >> 12;
}

// FUNCTION: 0x00448f80
void SetGeomOffset(s32 ofx, s32 ofy)
{
    g_471fdc = ofx;
    g_471fe0 = ofy;
}

// FUNCTION: 0x00448f90
void SetGeomScreen(s32 h)
{
    g_471fe4 = h << 16;
}

// FUNCTION: 0x00448fa0
void SetRotMatrix(MATRIX *m)
{
    s32 *src = (s32 *)m;
    s32 *dst = (s32 *)&g_5445a0;

    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
}

// FUNCTION: 0x00448fe0
void SetTransMatrix(MATRIX *m)
{
    s32 *src = m->t;
    s32 *dst = g_5445a0.t;

    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
}

// FUNCTION: 0x00449000
void SetLightMatrix(MATRIX *m)
{
    /* does nothing on the PC */
}

// FUNCTION: 0x00449010
void SetColorMatrix(MATRIX *m)
{
    /* does nothing on the PC */
}

// FUNCTION: 0x00449020
void PopMatrix(void)
{
    if (g_471fd8 > 0)
    {
        g_471fd8--;
        g_5445a0 = g_5445d0[g_471fd8 * 20];     /* BUG: PushMatrix saves at g_5445d0[n] */
    }
    else
        g_471fd8 = 0;
}

// FUNCTION: 0x00449060
void PushMatrix(void)
{
    if (g_471fd8 < 20)
    {
        g_5445d0[g_471fd8] = g_5445a0;
        g_471fd8++;
    }
    else
        g_471fd8 = 0;
}

// FUNCTION: 0x004490a0
void ApplyMatrix(SVECTOR *v0, MATRIX *m, VECTOR *v1)
{
    v1->vx = (m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12;
    v1->vy = (m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12;
    v1->vz = (m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12;
}

// FUNCTION: 0x00449130
void ApplyMatrixSV(SVECTOR *v0, MATRIX *m, SVECTOR *v1)
{
    v1->vx = (m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12;
    v1->vy = (m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12;
    v1->vz = (m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12;
}

// FUNCTION: 0x004491c0
void sub_4491c0(SVECTOR *v0, MATRIX *m, VECTOR *v1)
{
    s32 x, y, z;

    x = (m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12;
    y = (m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12;
    z = (m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12;
    v1->vx = x + m->t[0];
    v1->vy = y + m->t[1];
    v1->vz = z + m->t[2];
}

// FUNCTION: 0x00449250
s32 RotTransPers(SVECTOR *v0, MATRIX *m, void *sxy, s32 *sz)
{
    s32 x, y, z, p;

    x = ((m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12) + m->t[0];
    y = ((m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12) + m->t[1];
    z = ((m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12) + m->t[2];
    *sz = z;
    if (z < g_471fe4 >> 18)
        z = g_471fe4 >> 18;
    p = g_471fe4 / z;
    *(s32 *)sxy = (((x * p >> 16) + g_471fdc) & 0xffff) | ((y * p & 0xffff0000) + (g_471fe0 << 16));
    if (z > 0)
        return z >> 2;
    return 0;
}

// FUNCTION: 0x00449330
s32 sub_449330(SVECTOR *v0, MATRIX *m, s32 *sxy, s32 *sz)
{
    s32 x, y, z, p;

    x = ((m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12) + m->t[0];
    y = ((m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12) + m->t[1];
    z = ((m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12) + m->t[2];
    *sz = z;
    if (z < g_471fe4 >> 16)
        z = g_471fe4 >> 16;
    p = g_471fe4 / z;
    x *= p;
    y *= p;
    if (x > 0x7fff)
        x = 0x7fff;
    if (y > 0x7fff)
        y = 0x7fff;
    *sxy = ((x >> 16) & 0xffff) | (y & 0xffff0000);
    if (z > 0)
        return z >> 2;
    return 0;
}

// FUNCTION: 0x00449410
s32 sub_449410(SVECTOR *v0, MATRIX *m, s32 radius)
{
    s32 x, y, z, p, r;

    x = ((m->m[0][0] * v0->vx + m->m[0][1] * v0->vy + m->m[0][2] * v0->vz) >> 12) + m->t[0];
    y = ((m->m[1][0] * v0->vx + m->m[1][1] * v0->vy + m->m[1][2] * v0->vz) >> 12) + m->t[1];
    z = ((m->m[2][0] * v0->vx + m->m[2][1] * v0->vy + m->m[2][2] * v0->vz) >> 12) + m->t[2];
    if (z < g_471fe4 >> 18)
        z = g_471fe4 >> 18;
    p = g_471fe4 / z;
    x *= p;
    y *= p;
    r = radius * p;
    if (x - r > g_471fdc << 16 || x + r < -(g_471fdc << 16) ||
        y - r > g_471fe0 << 16 || y + r < -(g_471fe0 << 16))
        return 0;
    return ((r >> 16) + z) >> 2;
}

// FUNCTION: 0x004494f0
void TransMatrix(MATRIX *m, VECTOR *v)
{
    m->t[0] = v->vx;
    m->t[1] = v->vy;
    m->t[2] = v->vz;
}

// FUNCTION: 0x00449510
s32 ratan2(s32 y, s32 x)
{
    s32 xNeg = 0, yNeg = 0;
    s32 a, steep;

    if (x < 0)
    {
        x = -x;
        xNeg = 1;
    }
    if (y < 0)
    {
        y = -y;
        yNeg = 1;
    }
    if (x == 0 && y == 0)
        return 0;
    steep = x > y;
    if (steep)
    {
        if (y & 0x7fe00000)
            a = y / (x >> 10);
        else
            a = (y << 10) / x;
        a = g_479bb0[a];
    }
    else
    {
        if (x & steep)          /* BUG: always 0; it should test for large values as above */
            a = x / (y >> 10);
        else
            a = (x << 10) / y;
        a = 1024 - g_479bb0[a];
    }
    if (xNeg)
        a = 2048 - a;
    if (yNeg)
        a = -a;
    return a;
}

// STUB: 0x004495b0
MATRIX *RotMatrix(SVECTOR *r, MATRIX *m)
{
    s32 sx, sy, sz, cx, cy, cz, sysz, sycz;
    s32 *out = (s32 *)m;

    if (r->vx < 0)
    {
        cx = g_4756e0[-r->vx & 0xfff];
        sx = -(s16)cx;
    }
    else
    {
        cx = g_4756e0[r->vx & 0xfff];
        sx = (s16)cx;
    }
    cx >>= 16;
    if (r->vy < 0)
    {
        cy = g_4756e0[-r->vy & 0xfff];
        sy = -(s16)cy;
    }
    else
    {
        cy = g_4756e0[r->vy & 0xfff];
        sy = (s16)cy;
    }
    cy >>= 16;
    if (r->vz < 0)
    {
        cz = g_4756e0[-r->vz & 0xfff];
        sz = -(s16)cz;
    }
    else
    {
        cz = g_4756e0[r->vz & 0xfff];
        sz = (s16)cz;
    }
    cz >>= 16;

    sy = -sy;
    sycz = sy * cz >> 12;
    sysz = sy * sz >> 12;
    out[0] = ((cz * cy >> 12) & 0xffff) | (-(sz * cy) >> 12 << 16);
    out[1] = (-sy & 0xffff) | (((sz * cx >> 12) - (sx * sycz >> 12)) << 16);
    out[2] = (((cz * cx >> 12) + (sx * sysz >> 12)) & 0xffff) | (-(cy * sx) >> 12 << 16);
    cz = (cz * sx >> 12) - (sysz * cx >> 12);
    cz <<= 16;
    out[3] = (((sz * sx >> 12) + (sycz * cx >> 12)) & 0xffff) | cz;
    out[4] = (cy * cx >> 12) & 0xffff;
    return m;
}

// STUB: 0x00449760
MATRIX *RotMatrixZ(s32 r, MATRIX *m)
{
    s32 *out = (s32 *)m;
    s32 b, b1, a0, a, s, d, c;

    if (r < 0)
    {
        c = g_4756e0[-r & 0xfff];
        s = -(s16)c;
    }
    else
    {
        c = g_4756e0[r & 0xfff];
        s = (s16)c;
    }
    c >>= 16;
    a = out[0];
    b = out[1];
    b1 = b >> 16;
    d = out[2];
    a0 = (s16)a;
    out[0] = (((a0 * c - s * b1) >> 12) & 0xffff) | ((c * (a >> 16) - (s16)d * s) >> 12 << 16);
    out[1] = (((c * (s16)b - (d >> 16) * s) >> 12) & 0xffff) | ((b1 * c + s * a0) >> 12 << 16);
    out[2] = ((((s16)d * c + (a >> 16) * s) >> 12) & 0xffff)
        | ((c * (d >> 16) + s * (s16)b) >> 12 << 16);
    return m;
}

// STUB: 0x00449870
MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v)
{
    s32 *out = (s32 *)m;
    s32 x = v->vx, y = v->vy, z = v->vz;
    s32 a;

    a = out[0];
    out[0] = (((s16)a * x >> 12) & 0xffff) | ((a >> 16) * y >> 12 << 16);
    a = out[1];
    out[1] = (((s16)a * z >> 12) & 0xffff) | ((a >> 16) * x >> 12 << 16);
    a = out[2];
    out[2] = (((s16)a * y >> 12) & 0xffff) | ((a >> 16) * z >> 12 << 16);
    a = out[3];
    out[3] = (((s16)a * x >> 12) & 0xffff) | ((a >> 16) * y >> 12 << 16);
    a = out[4];
    out[4] = (s16)a * z >> 12;
    return m;
}

#define ROW(r, n, c) \
    ((r##0 * n->m[0][c] >> 12) + (r##1 * n->m[1][c] >> 12) + (r##2 * n->m[2][c] >> 12))

// STUB: 0x00449940
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1)
{
    s32 *p = (s32 *)m0;
    s32 a, b, c, d;
    s32 a0, a1, a2, b0, b1, b2, c0, c1, c2;

    a = p[0];
    b = p[1];
    c = p[2];
    d = p[3];
    a0 = (s16)a;
    a1 = a >> 16;
    a2 = (s16)b;
    m0->m[0][0] = ROW(a, m1, 0);
    m0->m[0][1] = ROW(a, m1, 1);
    m0->m[0][2] = ROW(a, m1, 2);
    b0 = b >> 16;
    b1 = (s16)c;
    b2 = c >> 16;
    m0->m[1][0] = ROW(b, m1, 0);
    m0->m[1][1] = ROW(b, m1, 1);
    m0->m[1][2] = ROW(b, m1, 2);
    c0 = (s16)d;
    c1 = d >> 16;
    c2 = m0->m[2][2];
    m0->m[2][0] = ROW(c, m1, 0);
    m0->m[2][1] = ROW(c, m1, 1);
    m0->m[2][2] = ROW(c, m1, 2);
    return m0;
}

#define COL(n, r, a) \
    ((n->m[r][0] * a##0 >> 12) + (n->m[r][1] * a##1 >> 12) + (n->m[r][2] * a##2 >> 12))

// STUB: 0x00449b00
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1)
{
    s32 *p = (s32 *)m1;
    s32 a, b, c, d;
    s32 a0, a1, a2;

    a = p[0];
    b = p[1];
    c = p[2];
    d = p[3];
    a0 = (s16)a;
    a1 = b >> 16;
    a2 = (s16)d;
    m1->m[0][0] = COL(m0, 0, a);
    m1->m[1][0] = COL(m0, 1, a);
    m1->m[2][0] = COL(m0, 2, a);
    a0 = a >> 16;
    a1 = (s16)c;
    a2 = d >> 16;
    m1->m[0][1] = COL(m0, 0, a);
    m1->m[1][1] = COL(m0, 1, a);
    m1->m[2][1] = COL(m0, 2, a);
    a0 = (s16)b;
    a1 = c >> 16;
    a2 = m1->m[2][2];
    m1->m[0][2] = COL(m0, 0, a);
    m1->m[1][2] = COL(m0, 1, a);
    m1->m[2][2] = COL(m0, 2, a);
    return m1;
}

#define MUL(r, c) \
    ((m0->m[r][0] * m1->m[0][c] >> 12) + (m0->m[r][1] * m1->m[1][c] >> 12) \
        + (m0->m[r][2] * m1->m[2][c] >> 12))

// FUNCTION: 0x00449cd0
MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2)
{
    m2->m[0][0] = MUL(0, 0);
    m2->m[0][1] = MUL(0, 1);
    m2->m[0][2] = MUL(0, 2);
    m2->m[1][0] = MUL(1, 0);
    m2->m[1][1] = MUL(1, 1);
    m2->m[1][2] = MUL(1, 2);
    m2->m[2][0] = MUL(2, 0);
    m2->m[2][1] = MUL(2, 1);
    m2->m[2][2] = MUL(2, 2);
    return m2;
}

/* The view is halved by hand, as libgte does it: rounded towards 0. */
// FUNCTION: 0x00449eb0
void InitClip(EVECTOR *work, s32 hw, s32 vw, s32 h, s32 nearZ, s32 farZ)
{
    s32 scaleX, scaleY;

    if (hw < 0)
        hw++;
    hw >>= 1;
    scaleX = (h << 12) / hw;
    if (vw < 0)
        vw++;
    vw >>= 1;
    scaleY = (h << 12) / vw;
    hw <<= 12;
    hw /= h;
    vw <<= 12;
    vw /= h;
    g_544854 = nearZ;
    g_544588 = farZ;
    g_544850 = work;
    g_54458c = scaleX;
    g_544590 = scaleY;
    g_5445c0 = hw;
    g_5445c4 = vw;
}

// FUNCTION: 0x00449f30
s32 Clip4F(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **corners)
{
    EVECTOR *ev;
    s32 n, i, p, x, y;

    n = sub_449fa0(v0, v1, v2, v3, corners);
    for (i = 0; i < n; i++)
    {
        ev = corners[i];
        p = g_471fe4 / ev->sxyz.vz;
        x = (ev->sxyz.vx * p >> 16) + g_471fdc;
        y = (ev->sxyz.vy * p >> 16 << 16) + (g_471fe0 << 16);
        *(s32 *)&ev->sxy = (x & 0xffff) | y;
    }
    return n;
}

// FUNCTION: 0x00449fa0
s32 sub_449fa0(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **corners)
{
    s32 i;

    g_544850[0].v = *v0;
    g_544850[1].v = *v1;
    g_544850[2].v = *v3;
    g_544850[3].v = *v2;
    for (i = 0; i < 4; i++)
    {
        sub_4491c0(&g_544850[i].v, &g_5445a0, &g_544850[i].sxyz);
        g_544850[i].chx = g_544850[i].sxyz.vz * g_5445c0 >> 12;
        g_544850[i].chy = g_544850[i].sxyz.vz * g_5445c4 >> 12;
        corners[i] = &g_544850[i];
    }
    return sub_44a070(4, corners);
}

/* Clip a polygon against the six sides of the view, one side at a time. corners points to the
 * corners in order and has room for 20: each pass reads one half and writes the other, so the
 * result ends up where it started. New corners go to g_544850, after the first count. */
/* NOT MATCHING: same code, but the compiler gives the variables other registers. */
// STUB: 0x0044a070
s32 sub_44a070(s32 count, EVECTOR **corners)
{
    EVECTOR **other = corners + 10;
    EVECTOR *corner, *next;
    s32 i, n, kept, used;

    used = n = count;

    /* The far plane */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = corners[i];
        if (i == n - 1)
        {
            next = corners[0];
        }
        else
        {
            next = corners[i + 1];
        }
        if (g_544588 > corner->sxyz.vz)
        {
            other[kept++] = corner;
            if (g_544588 <= next->sxyz.vz)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           g_544588 - next->sxyz.vz,
                           corner->sxyz.vz - next->sxyz.vz);
                other[kept++] = &g_544850[used++];
            }
        }
        else if (g_544588 > next->sxyz.vz)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       g_544588 - corner->sxyz.vz,
                       next->sxyz.vz - corner->sxyz.vz);
            other[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The near plane */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = other[i];
        if (i == n - 1)
        {
            next = other[0];
        }
        else
        {
            next = other[i + 1];
        }
        if (g_544854 <= corner->sxyz.vz)
        {
            corners[kept++] = corner;
            if (g_544854 > next->sxyz.vz)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           g_544854 - next->sxyz.vz,
                           corner->sxyz.vz - next->sxyz.vz);
                corners[kept++] = &g_544850[used++];
            }
        }
        else if (g_544854 <= next->sxyz.vz)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       g_544854 - corner->sxyz.vz,
                       next->sxyz.vz - corner->sxyz.vz);
            corners[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The top of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = corners[i];
        if (i == n - 1)
        {
            next = corners[0];
        }
        else
        {
            next = corners[i + 1];
        }
        if (-corner->chy <= corner->sxyz.vy)
        {
            other[kept++] = corner;
            if (-next->chy > next->sxyz.vy)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           (next->sxyz.vy * g_544590 >> 12) + next->sxyz.vz,
                           next->sxyz.vz - corner->sxyz.vz
                               + ((next->sxyz.vy - corner->sxyz.vy) * g_544590 >> 12));
                other[kept++] = &g_544850[used++];
            }
        }
        else if (-next->chy <= next->sxyz.vy)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       (corner->sxyz.vy * g_544590 >> 12) + corner->sxyz.vz,
                       corner->sxyz.vz - next->sxyz.vz
                           + ((corner->sxyz.vy - next->sxyz.vy) * g_544590 >> 12));
            other[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The bottom of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = other[i];
        if (i == n - 1)
        {
            next = other[0];
        }
        else
        {
            next = other[i + 1];
        }
        if (corner->chy > corner->sxyz.vy)
        {
            corners[kept++] = corner;
            if (next->chy <= next->sxyz.vy)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           next->sxyz.vz - (next->sxyz.vy * g_544590 >> 12),
                           next->sxyz.vz
                               - ((next->sxyz.vy - corner->sxyz.vy) * g_544590 >> 12) - corner->sxyz.vz);
                corners[kept++] = &g_544850[used++];
            }
        }
        else if (next->chy > next->sxyz.vy)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       corner->sxyz.vz - (corner->sxyz.vy * g_544590 >> 12),
                       corner->sxyz.vz
                           - ((corner->sxyz.vy - next->sxyz.vy) * g_544590 >> 12) - next->sxyz.vz);
            corners[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The left of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = corners[i];
        if (i == n - 1)
        {
            next = corners[0];
        }
        else
        {
            next = corners[i + 1];
        }
        if (-corner->chx <= corner->sxyz.vx)
        {
            other[kept++] = corner;
            if (-next->chx > next->sxyz.vx)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           (next->sxyz.vx * g_54458c >> 12) + next->sxyz.vz,
                           next->sxyz.vz - corner->sxyz.vz
                               + ((next->sxyz.vx - corner->sxyz.vx) * g_54458c >> 12));
                other[kept++] = &g_544850[used++];
            }
        }
        else if (-next->chx <= next->sxyz.vx)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       (corner->sxyz.vx * g_54458c >> 12) + corner->sxyz.vz,
                       corner->sxyz.vz - next->sxyz.vz
                           + ((corner->sxyz.vx - next->sxyz.vx) * g_54458c >> 12));
            other[kept++] = &g_544850[used++];
        }
    }
    n = kept;

    /* The right of the view */
    kept = 0;
    for (i = 0; i < n; i++)
    {
        corner = other[i];
        if (i == n - 1)
        {
            next = other[0];
        }
        else
        {
            next = other[i + 1];
        }
        if (corner->chx > corner->sxyz.vx)
        {
            corners[kept++] = corner;
            if (next->chx <= next->sxyz.vx)
            {
                sub_44a6e0(next, corner, &g_544850[used],
                           next->sxyz.vz - (next->sxyz.vx * g_54458c >> 12),
                           next->sxyz.vz
                               - ((next->sxyz.vx - corner->sxyz.vx) * g_54458c >> 12) - corner->sxyz.vz);
                corners[kept++] = &g_544850[used++];
            }
        }
        else if (next->chx > next->sxyz.vx)
        {
            sub_44a6e0(corner, next, &g_544850[used],
                       corner->sxyz.vz - (corner->sxyz.vx * g_54458c >> 12),
                       corner->sxyz.vz
                           - ((corner->sxyz.vx - next->sxyz.vx) * g_54458c >> 12) - next->sxyz.vz);
            corners[kept++] = &g_544850[used++];
        }
    }
    return kept;
}

// FUNCTION: 0x0044a6e0
void sub_44a6e0(EVECTOR *a, EVECTOR *b, EVECTOR *out, s32 part, s32 whole)
{
    s32 rest;

    if (whole)
        whole = (part << 12) / whole;
    rest = ONE - whole;
    LoadAverageShort12(&a->v, &b->v, rest, whole, &out->v);
    sub_4491c0(&out->v, &g_5445a0, &out->sxyz);
    out->chx = out->sxyz.vz * g_5445c0 >> 12;
    out->chy = out->sxyz.vz * g_5445c4 >> 12;
}

// FUNCTION: 0x0044a750
void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2)
{
    s32 *packed = (s32 *)v2;
    s32 x, y, z;

    x = (v0->vx * p0 >> 12) + (v1->vx * p1 >> 12);
    y = (v0->vy * p0 >> 12 << 16) + (v1->vy * p1 >> 12 << 16);
    z = (v0->vz * p0 >> 12) + (v1->vz * p1 >> 12);
    packed[0] = (x & 0xffff) | y;
    packed[4] = z;              /* BUG: vz is in packed[1]; this is the corner's sxyz.vz */
}

// FUNCTION: 0x0044a7c0
void sub_44a7c0(MATRIX *src, MATRIX *dst)
{
    s32 *s = (s32 *)src;
    s32 *d = (s32 *)dst;

    *d++ = *s++;
    *d++ = *s++;
    *d++ = *s++;
    *d++ = *s++;
    *d++ = *s++;
}

// FUNCTION: 0x0044a7f0
void sub_44a7f0(s32 r, s32 g, s32 b)
{
    /* does nothing on the PC */
}
