#ifndef INTR_REGS_H
#define INTR_REGS_H

#include "core/addrs.h"

// L1 Intr
typedef struct
{
    volatile unsigned int intr_level;
    volatile unsigned int intr_pend;
    unsigned int RESERVED0;
    volatile unsigned int intr_clr;
    volatile unsigned int intr_msr;
    volatile unsigned int intr_broad;
    volatile unsigned int intr_err;
} LEON5_TypeDef;
#define INTR_REGS ((LEON5_TypeDef *)INTR_REGS_ADDR)

typedef struct
{
    volatile unsigned int intr_MASK_PROC0;
    volatile unsigned int intr_MASK_PROC1;
    volatile unsigned int intr_MASK_PROC2;
    volatile unsigned int intr_MASK_PROC3;
    volatile unsigned int intr_MASK_PROC4;
    volatile unsigned int intr_MASK_PROC5;
    volatile unsigned int intr_MASK_PROC6;
    volatile unsigned int intr_MASK_PROC7;
} LEON5_TypeDef1;
#define INTR_MASK_REGS ((LEON5_TypeDef1 *)INTR_MASK_REGS_ADDR)

typedef struct
{
    volatile unsigned int intr_BOOTADDR_PROC0;
    volatile unsigned int intr_BOOTADDR_PROC1;
    volatile unsigned int intr_BOOTADDR_PROC2;
    volatile unsigned int intr_BOOTADDR_PROC3;
    volatile unsigned int intr_BOOTADDR_PROC4;
    volatile unsigned int intr_BOOTADDR_PROC5;
    volatile unsigned int intr_BOOTADDR_PROC6;
    volatile unsigned int intr_BOOTADDR_PROC7;
} LEON5_TypeDef2;
#define INTR_BOOTADDR_REGS ((LEON5_TypeDef2 *)INTR_BOOTADDR_REGS_ADDR)

typedef struct
{
    volatile unsigned int intr_FORCE_PROC0;
    volatile unsigned int intr_FORCE_PROC1;
    volatile unsigned int intr_FORCE_PROC2;
    volatile unsigned int intr_FORCE_PROC3;
    volatile unsigned int intr_FORCE_PROC4;
    volatile unsigned int intr_FORCE_PROC5;
    volatile unsigned int intr_FORCE_PROC6;
    volatile unsigned int intr_FORCE_PROC7;
} LEON5_TypeDef3;
#define INTR_FORCE_REGS ((LEON5_TypeDef3 *)INTR_FORCE_REGS_ADDR)

typedef struct
{
    volatile unsigned int intr_EXTACK_PROC0;
    volatile unsigned int intr_EXTACK_PROC1;
    volatile unsigned int intr_EXTACK_PROC2;
    volatile unsigned int intr_EXTACK_PROC3;
    volatile unsigned int intr_EXTACK_PROC4;
    volatile unsigned int intr_EXTACK_PROC5;
    volatile unsigned int intr_EXTACK_PROC6;
    volatile unsigned int intr_EXTACK_PROC7;
} LEON5_TypeDef4;
#define INTR_EXTACK_REGS ((LEON5_TypeDef4 *)INTR_EXTACK_REGS_ADDR)

typedef struct
{
    volatile unsigned int intr_MAP_REG0;
    volatile unsigned int intr_MAP_REG1;
    volatile unsigned int intr_MAP_REG2;
    volatile unsigned int intr_MAP_REG3;
    volatile unsigned int intr_MAP_REG4;
    volatile unsigned int intr_MAP_REG5;
    volatile unsigned int intr_MAP_REG6;
    volatile unsigned int intr_MAP_REG7;
} LEON5_TypeDef5;
#define INTR_MAPREG_REGS ((LEON5_TypeDef5 *)INTR_MAPREG_REGS_ADDR)

// L2 Intr, BMIC
typedef struct
{
    volatile unsigned int BMICD_CTLR;
    volatile unsigned int BMICD_TYPER;
    volatile unsigned int BMICD_IIDR;
} BMICD_TypeDef;
#define BMICD_REGS ((BMICD_TypeDef *)BMICD_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_IGROUPR1;  // 32 - 63
    volatile unsigned int BMICD_IGROUPR2;  // 64 - 95
    volatile unsigned int BMICD_IGROUPR3;  // 96 - 127
    volatile unsigned int BMICD_IGROUPR4;  // 128 - 159
    volatile unsigned int BMICD_IGROUPR5;  // 160 - 191
    volatile unsigned int BMICD_IGROUPR6;  // 192 - 223
    volatile unsigned int BMICD_IGROUPR7;  // 224 - 255
    volatile unsigned int BMICD_IGROUPR8;  // 256 - 265
} BMICD_TypeDef1;
#define BMICD_IGROUPR_REGS ((BMICD_TypeDef1 *)BMICD_IGROUPR_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_ISENABLER1;  // 32 - 63
    volatile unsigned int BMICD_ISENABLER2;  // 64 - 95
    volatile unsigned int BMICD_ISENABLER3;  // 96 - 127
    volatile unsigned int BMICD_ISENABLER4;  // 128 - 159
    volatile unsigned int BMICD_ISENABLER5;  // 160 - 191
    volatile unsigned int BMICD_ISENABLER6;  // 192 - 223
    volatile unsigned int BMICD_ISENABLER7;  // 224 - 255
    volatile unsigned int BMICD_ISENABLER8;  // 256 - 265
} BMICD_TypeDef2;
#define BMICD_ISENABLER_REGS ((BMICD_TypeDef2 *)BMICD_ISENABLER_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_ICENABLER1;  // 32 - 63
    volatile unsigned int BMICD_ICENABLER2;  // 64 - 95
    volatile unsigned int BMICD_ICENABLER3;  // 96 - 127
    volatile unsigned int BMICD_ICENABLER4;  // 128 - 159
    volatile unsigned int BMICD_ICENABLER5;  // 160 - 191
    volatile unsigned int BMICD_ICENABLER6;  // 192 - 223
    volatile unsigned int BMICD_ICENABLER7;  // 224 - 255
    volatile unsigned int BMICD_ICENABLER8;  // 256 - 265
} BMICD_TypeDef3;
#define BMICD_ICENABLER_REGS ((BMICD_TypeDef3 *)BMICD_ICENABLER_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_ISPENDR1;  // 32 - 63
    volatile unsigned int BMICD_ISPENDR2;  // 64 - 95
    volatile unsigned int BMICD_ISPENDR3;  // 96 - 127
    volatile unsigned int BMICD_ISPENDR4;  // 128 - 159
    volatile unsigned int BMICD_ISPENDR5;  // 160 - 191
    volatile unsigned int BMICD_ISPENDR6;  // 192 - 223
    volatile unsigned int BMICD_ISPENDR7;  // 224 - 255
    volatile unsigned int BMICD_ISPENDR8;  // 256 - 265
} BMICD_TypeDef4;
#define BMICD_ISPENDR_REGS ((BMICD_TypeDef4 *)BMICD_ISPENDR_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_ICPENDR1;  // 32 - 63
    volatile unsigned int BMICD_ICPENDR2;  // 64 - 95
    volatile unsigned int BMICD_ICPENDR3;  // 96 - 127
    volatile unsigned int BMICD_ICPENDR4;  // 128 - 159
    volatile unsigned int BMICD_ICPENDR5;  // 160 - 191
    volatile unsigned int BMICD_ICPENDR6;  // 192 - 223
    volatile unsigned int BMICD_ICPENDR7;  // 224 - 255
    volatile unsigned int BMICD_ICPENDR8;  // 256 - 265
} BMICD_TypeDef5;
#define BMICD_ICPENDR_REGS ((BMICD_TypeDef5 *)BMICD_ICPENDR_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_ISACTIVER1;  // 32 - 63
    volatile unsigned int BMICD_ISACTIVER2;  // 64 - 95
    volatile unsigned int BMICD_ISACTIVER3;  // 96 - 127
    volatile unsigned int BMICD_ISACTIVER4;  // 128 - 159
    volatile unsigned int BMICD_ISACTIVER5;  // 160 - 191
    volatile unsigned int BMICD_ISACTIVER6;  // 192 - 223
    volatile unsigned int BMICD_ISACTIVER7;  // 224 - 255
    volatile unsigned int BMICD_ISACTIVER8;  // 256 - 265
} BMICD_TypeDef6;
#define BMICD_ISACTIVER_REGS ((BMICD_TypeDef6 *)BMICD_ISACTIVER_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_ICACTIVER1;  // 32 - 63
    volatile unsigned int BMICD_ICACTIVER2;  // 64 - 95
    volatile unsigned int BMICD_ICACTIVER3;  // 96 - 127
    volatile unsigned int BMICD_ICACTIVER4;  // 128 - 159
    volatile unsigned int BMICD_ICACTIVER5;  // 160 - 191
    volatile unsigned int BMICD_ICACTIVER6;  // 192 - 223
    volatile unsigned int BMICD_ICACTIVER7;  // 224 - 255
    volatile unsigned int BMICD_ICACTIVER8;  // 256 - 265
} BMICD_TypeDef7;
#define BMICD_ICACTIVER_REGS ((BMICD_TypeDef7 *)BMICD_ICACTIVER_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_IPRIORITYR1;   // 32 - 35
    volatile unsigned int BMICD_IPRIORITYR2;   // 36 - 39
    volatile unsigned int BMICD_IPRIORITYR3;   // 40 - 43
    volatile unsigned int BMICD_IPRIORITYR4;   // 44 - 47
    volatile unsigned int BMICD_IPRIORITYR5;   // 48 - 51
    volatile unsigned int BMICD_IPRIORITYR6;   // 52 - 55
    volatile unsigned int BMICD_IPRIORITYR7;   // 56 - 59
    volatile unsigned int BMICD_IPRIORITYR8;   // 60 - 63
    volatile unsigned int BMICD_IPRIORITYR9;   // 64 - 67
    volatile unsigned int BMICD_IPRIORITYR10;  // 68 - 71
    volatile unsigned int BMICD_IPRIORITYR11;  // 72 - 75
    volatile unsigned int BMICD_IPRIORITYR12;  // 76 - 79
    volatile unsigned int BMICD_IPRIORITYR13;  // 80 - 83
    volatile unsigned int BMICD_IPRIORITYR14;  // 84 - 87
    volatile unsigned int BMICD_IPRIORITYR15;  // 88 - 91
    volatile unsigned int BMICD_IPRIORITYR16;  // 92 - 95
    volatile unsigned int BMICD_IPRIORITYR17;  // 96 - 99
    volatile unsigned int BMICD_IPRIORITYR18;  // 100 - 103
    volatile unsigned int BMICD_IPRIORITYR19;  // 104 - 107
    volatile unsigned int BMICD_IPRIORITYR20;  // 108 - 111
    volatile unsigned int BMICD_IPRIORITYR21;  // 112 - 115
    volatile unsigned int BMICD_IPRIORITYR22;  // 116 - 119
    volatile unsigned int BMICD_IPRIORITYR23;  // 120 - 123
    volatile unsigned int BMICD_IPRIORITYR24;  // 124 - 127
    volatile unsigned int BMICD_IPRIORITYR25;  // 128 - 131
    volatile unsigned int BMICD_IPRIORITYR26;  // 132 - 135
    volatile unsigned int BMICD_IPRIORITYR27;  // 136 - 139
    volatile unsigned int BMICD_IPRIORITYR28;  // 140 - 143
    volatile unsigned int BMICD_IPRIORITYR29;  // 144 - 147
    volatile unsigned int BMICD_IPRIORITYR30;  // 148 - 151
    volatile unsigned int BMICD_IPRIORITYR31;  // 152 - 155
    volatile unsigned int BMICD_IPRIORITYR32;  // 156 - 159
    volatile unsigned int BMICD_IPRIORITYR33;  // 160 - 163
    volatile unsigned int BMICD_IPRIORITYR34;  // 164 - 167
    volatile unsigned int BMICD_IPRIORITYR35;  // 168 - 171
    volatile unsigned int BMICD_IPRIORITYR36;  // 172 - 175
    volatile unsigned int BMICD_IPRIORITYR37;  // 176 - 179
    volatile unsigned int BMICD_IPRIORITYR38;  // 180 - 183
    volatile unsigned int BMICD_IPRIORITYR39;  // 184 - 187
    volatile unsigned int BMICD_IPRIORITYR40;  // 188 - 191
    volatile unsigned int BMICD_IPRIORITYR41;  // 192 - 195
    volatile unsigned int BMICD_IPRIORITYR42;  // 196 - 199
    volatile unsigned int BMICD_IPRIORITYR43;  // 200 - 203
    volatile unsigned int BMICD_IPRIORITYR44;  // 204 - 207
    volatile unsigned int BMICD_IPRIORITYR45;  // 208 - 211
    volatile unsigned int BMICD_IPRIORITYR46;  // 212 - 215
    volatile unsigned int BMICD_IPRIORITYR47;  // 216 - 219
    volatile unsigned int BMICD_IPRIORITYR48;  // 220 - 223
    volatile unsigned int BMICD_IPRIORITYR49;  // 224 - 227
    volatile unsigned int BMICD_IPRIORITYR50;  // 228 - 231
    volatile unsigned int BMICD_IPRIORITYR51;  // 232 - 235
    volatile unsigned int BMICD_IPRIORITYR52;  // 236 - 239
    volatile unsigned int BMICD_IPRIORITYR53;  // 240 - 243
    volatile unsigned int BMICD_IPRIORITYR54;  // 244 - 247
    volatile unsigned int BMICD_IPRIORITYR55;  // 248 - 251
    volatile unsigned int BMICD_IPRIORITYR56;  // 252 - 255
    volatile unsigned int BMICD_IPRIORITYR57;  // 256 - 259
    volatile unsigned int BMICD_IPRIORITYR58;  // 260 - 263
    volatile unsigned int BMICD_IPRIORITYR59;  // 264 - 265
} BMICD_TypeDef8;
#define BMICD_IPRIORITYR_REGS ((BMICD_TypeDef8 *)BMICD_IPRIORITYR_REGS_ADDR)

// Read-As-Zero, Writes Ignored
typedef struct
{
    volatile unsigned int BMICD_ITARGETSR1;   // 32 - 35
    volatile unsigned int BMICD_ITARGETSR2;   // 36 - 39
    volatile unsigned int BMICD_ITARGETSR3;   // 40 - 43
    volatile unsigned int BMICD_ITARGETSR4;   // 44 - 47
    volatile unsigned int BMICD_ITARGETSR5;   // 48 - 51
    volatile unsigned int BMICD_ITARGETSR6;   // 52 - 55
    volatile unsigned int BMICD_ITARGETSR7;   // 56 - 59
    volatile unsigned int BMICD_ITARGETSR8;   // 60 - 63
    volatile unsigned int BMICD_ITARGETSR9;   // 64 - 67
    volatile unsigned int BMICD_ITARGETSR10;  // 68 - 71
    volatile unsigned int BMICD_ITARGETSR11;  // 72 - 75
    volatile unsigned int BMICD_ITARGETSR12;  // 76 - 79
    volatile unsigned int BMICD_ITARGETSR13;  // 80 - 83
    volatile unsigned int BMICD_ITARGETSR14;  // 84 - 87
    volatile unsigned int BMICD_ITARGETSR15;  // 88 - 91
    volatile unsigned int BMICD_ITARGETSR16;  // 92 - 95
    volatile unsigned int BMICD_ITARGETSR17;  // 96 - 99
    volatile unsigned int BMICD_ITARGETSR18;  // 100 - 103
    volatile unsigned int BMICD_ITARGETSR19;  // 104 - 107
    volatile unsigned int BMICD_ITARGETSR20;  // 108 - 111
    volatile unsigned int BMICD_ITARGETSR21;  // 112 - 115
    volatile unsigned int BMICD_ITARGETSR22;  // 116 - 119
    volatile unsigned int BMICD_ITARGETSR23;  // 120 - 123
    volatile unsigned int BMICD_ITARGETSR24;  // 124 - 127
    volatile unsigned int BMICD_ITARGETSR25;  // 128 - 131
    volatile unsigned int BMICD_ITARGETSR26;  // 132 - 135
    volatile unsigned int BMICD_ITARGETSR27;  // 136 - 139
    volatile unsigned int BMICD_ITARGETSR28;  // 140 - 143
    volatile unsigned int BMICD_ITARGETSR29;  // 144 - 147
    volatile unsigned int BMICD_ITARGETSR30;  // 148 - 151
    volatile unsigned int BMICD_ITARGETSR31;  // 152 - 155
    volatile unsigned int BMICD_ITARGETSR32;  // 156 - 159
    volatile unsigned int BMICD_ITARGETSR33;  // 160 - 163
    volatile unsigned int BMICD_ITARGETSR34;  // 164 - 167
    volatile unsigned int BMICD_ITARGETSR35;  // 168 - 171
    volatile unsigned int BMICD_ITARGETSR36;  // 172 - 175
    volatile unsigned int BMICD_ITARGETSR37;  // 176 - 179
    volatile unsigned int BMICD_ITARGETSR38;  // 180 - 183
    volatile unsigned int BMICD_ITARGETSR39;  // 184 - 187
    volatile unsigned int BMICD_ITARGETSR40;  // 188 - 191
    volatile unsigned int BMICD_ITARGETSR41;  // 192 - 195
    volatile unsigned int BMICD_ITARGETSR42;  // 196 - 199
    volatile unsigned int BMICD_ITARGETSR43;  // 200 - 203
    volatile unsigned int BMICD_ITARGETSR44;  // 204 - 207
    volatile unsigned int BMICD_ITARGETSR45;  // 208 - 211
    volatile unsigned int BMICD_ITARGETSR46;  // 212 - 215
    volatile unsigned int BMICD_ITARGETSR47;  // 216 - 219
    volatile unsigned int BMICD_ITARGETSR48;  // 220 - 223
    volatile unsigned int BMICD_ITARGETSR49;  // 224 - 227
    volatile unsigned int BMICD_ITARGETSR50;  // 228 - 231
    volatile unsigned int BMICD_ITARGETSR51;  // 232 - 235
    volatile unsigned int BMICD_ITARGETSR52;  // 236 - 239
    volatile unsigned int BMICD_ITARGETSR53;  // 240 - 243
    volatile unsigned int BMICD_ITARGETSR54;  // 244 - 247
    volatile unsigned int BMICD_ITARGETSR55;  // 248 - 251
    volatile unsigned int BMICD_ITARGETSR56;  // 252 - 255
    volatile unsigned int BMICD_ITARGETSR57;  // 256 - 259
    volatile unsigned int BMICD_ITARGETSR58;  // 260 - 263
    volatile unsigned int BMICD_ITARGETSR59;  // 264 - 265
} BMICD_TypeDef9;
#define BMICD_ITARGETSR_REGS ((BMICD_TypeDef9 *)BMICD_ITARGETSR_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICD_ICFGR1;   // 32 - 47
    volatile unsigned int BMICD_ICFGR2;   // 48 - 63
    volatile unsigned int BMICD_ICFGR3;   // 64 - 79
    volatile unsigned int BMICD_ICFGR4;   // 80 - 95
    volatile unsigned int BMICD_ICFGR5;   // 96 - 111
    volatile unsigned int BMICD_ICFGR6;   // 112 - 127
    volatile unsigned int BMICD_ICFGR7;   // 128 - 143
    volatile unsigned int BMICD_ICFGR8;   // 144 - 159
    volatile unsigned int BMICD_ICFGR9;   // 160 - 175
    volatile unsigned int BMICD_ICFGR10;  // 176 - 191
    volatile unsigned int BMICD_ICFGR11;  // 192 - 207
    volatile unsigned int BMICD_ICFGR12;  // 208 - 223
    volatile unsigned int BMICD_ICFGR13;  // 224 - 239
    volatile unsigned int BMICD_ICFGR14;  // 240 - 255
    volatile unsigned int BMICD_ICFGR15;  // 256 - 265
} BMICD_TypeDef10;
#define BMICD_ICFGR_REGS ((BMICD_TypeDef10 *)BMICD_ICFGR_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICC_CTLR;
    volatile unsigned int BMICC_PMR;
    volatile unsigned int BMICC_BPR;
    volatile unsigned int BMICC_IAR;
    volatile unsigned int BMICC_EOIR;
    volatile unsigned int BMICC_RPR;
    volatile unsigned int BMICC_HPPIR;
    volatile unsigned int BMICC_ABPR;
    volatile unsigned int BMICC_AIAR;
    volatile unsigned int BMICC_AEOIR;
    volatile unsigned int BMICC_AHPPIR;
} BMICC_TypeDef;
#define BMICC_REGS ((BMICC_TypeDef *)BMICC_REGS_ADDR)

typedef struct
{
    volatile unsigned int BMICC_APR0;
    volatile unsigned int BMICC_APR1;
    volatile unsigned int BMICC_APR2;
    volatile unsigned int BMICC_APR3;
    volatile unsigned int BMICC_NSAPR0;
    volatile unsigned int BMICC_NSAPR1;
    volatile unsigned int BMICC_NSAPR2;
    volatile unsigned int BMICC_NSAPR3;
} BMICC_TypeDef1;
#define BMICC_APR_REGS ((BMICC_TypeDef1 *)BMICC_APR_REGS_ADDR)

#define BMICC_IIDR_REG *(volatile unsigned int *)BMICC_IIDR_REG_ADDR
#define BMICC_DIR_REG *(volatile unsigned int *)BMICC_DIR_REG_ADDR

#endif
