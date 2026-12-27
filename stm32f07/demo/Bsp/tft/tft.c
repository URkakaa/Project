#include "tft.h"
#include "stm32f4xx_hal.h"

/* ==================================================================
 * 引脚映射 (8080 并行接口)
 * ------------------------------------------------------------------
 * CS  → PC6    RS  → PA8    WR  → PA15   RD  → PD0    RST → PD1
 * D0  → PD4    D1  → PD5    D2  → PD6    D3  → PD7
 * D4  → PB5    D5  → PB6    D6  → PB7    D7  → PB8
 * ================================================================== */

/* ---------- 端口与引脚宏 ---------- */
/* 控制引脚 */
#define TFT_CS_PORT   GPIOC
#define TFT_CS_PIN    GPIO_PIN_6
#define TFT_RS_PORT   GPIOA
#define TFT_RS_PIN    GPIO_PIN_8
#define TFT_WR_PORT   GPIOA
#define TFT_WR_PIN    GPIO_PIN_15
#define TFT_RD_PORT   GPIOD
#define TFT_RD_PIN    GPIO_PIN_0
#define TFT_RST_PORT  GPIOD
#define TFT_RST_PIN   GPIO_PIN_1

/* 数据引脚 — 低 4 位在 PORTD[7:4], 高 4 位在 PORTB[8:5] */
#define TFT_DATA_L_PORT  GPIOD
#define TFT_DATA_L_MASK  ((uint32_t)0xF0)   /* PD7..PD4 */
#define TFT_DATA_L_SHIFT 4

#define TFT_DATA_H_PORT  GPIOB
#define TFT_DATA_H_MASK  ((uint32_t)0x01E0) /* PB8..PB5 */
#define TFT_DATA_H_SHIFT 5

/* ================================================================== */
/* 快速 GPIO 操作 (寄存器级)                                            */
/* ================================================================== */
#define TFT_CS_L()   (TFT_CS_PORT->BSRR  = (uint32_t)TFT_CS_PIN  << 16U)
#define TFT_CS_H()   (TFT_CS_PORT->BSRR  = TFT_CS_PIN)
#define TFT_RS_L()   (TFT_RS_PORT->BSRR  = (uint32_t)TFT_RS_PIN  << 16U)
#define TFT_RS_H()   (TFT_RS_PORT->BSRR  = TFT_RS_PIN)
#define TFT_WR_L()   (TFT_WR_PORT->BSRR  = (uint32_t)TFT_WR_PIN  << 16U)
#define TFT_WR_H()   (TFT_WR_PORT->BSRR  = TFT_WR_PIN)
#define TFT_RD_L()   (TFT_RD_PORT->BSRR  = (uint32_t)TFT_RD_PIN  << 16U)
#define TFT_RD_H()   (TFT_RD_PORT->BSRR  = TFT_RD_PIN)
#define TFT_RST_L()  (TFT_RST_PORT->BSRR = (uint32_t)TFT_RST_PIN << 16U)
#define TFT_RST_H()  (TFT_RST_PORT->BSRR = TFT_RST_PIN)

/* ================================================================== */
/* 数据总线写入 — 跨 PORTD(低4位) + PORTB(高4位)                        */
/* ================================================================== */
static inline void TFT_WriteDataBus(uint8_t d)
{
    /* 清除旧数据位，写入新数据（用 BSRR 原子操作避免读-改-写） */
    uint32_t l_mask = (uint32_t)(d & 0x0F) << TFT_DATA_L_SHIFT;
    uint32_t l_clear = TFT_DATA_L_MASK << 16U;  /* BRR: 写1清零 */
    TFT_DATA_L_PORT->BSRR = l_clear | l_mask;

    uint32_t h_mask = (uint32_t)((d >> 4) & 0x0F) << TFT_DATA_H_SHIFT;
    uint32_t h_clear = TFT_DATA_H_MASK << 16U;
    TFT_DATA_H_PORT->BSRR = h_clear | h_mask;
}

/* ================================================================== */
/* 8080 写时序                                                         */
/* ================================================================== */
static void TFT_WriteCmd(uint8_t cmd)
{
    TFT_CS_L();
    TFT_RS_L();                 /* RS=0 → 命令 */
    TFT_WriteDataBus(cmd);
    TFT_WR_L();
    __NOP();
    TFT_WR_H();                 /* 上升沿锁存 */
    TFT_CS_H();
}

static void TFT_WriteData(uint8_t dat)
{
    TFT_CS_L();
    TFT_RS_H();                 /* RS=1 → 数据 */
    TFT_WriteDataBus(dat);
    TFT_WR_L();
    __NOP();
    TFT_WR_H();
    TFT_CS_H();
}

static void TFT_WriteData16(uint16_t dat)
{
    TFT_WriteData((uint8_t)(dat >> 8));
    TFT_WriteData((uint8_t)(dat & 0xFF));
}

/* ================================================================== */
/* ILI9341 初始化序列                                                   */
/* ================================================================== */
static void TFT_Reset(void)
{
    TFT_RST_H();
    HAL_Delay(10);
    TFT_RST_L();
    HAL_Delay(10);
    TFT_RST_H();
    HAL_Delay(120);
}

static void TFT_InitRegisters(void)
{
    /* 软件复位 */
    TFT_WriteCmd(0x01);
    HAL_Delay(150);

    /* 电源控制 A */
    TFT_WriteCmd(0xCB);
    TFT_WriteData(0x39);
    TFT_WriteData(0x2C);
    TFT_WriteData(0x00);
    TFT_WriteData(0x34);
    TFT_WriteData(0x02);

    /* 电源控制 B */
    TFT_WriteCmd(0xCF);
    TFT_WriteData(0x00);
    TFT_WriteData(0xC1);
    TFT_WriteData(0x30);

    /* 驱动时序控制 A */
    TFT_WriteCmd(0xE8);
    TFT_WriteData(0x85);
    TFT_WriteData(0x00);
    TFT_WriteData(0x78);

    /* 驱动时序控制 B */
    TFT_WriteCmd(0xEA);
    TFT_WriteData(0x00);
    TFT_WriteData(0x00);

    /* 上电时序控制 */
    TFT_WriteCmd(0xED);
    TFT_WriteData(0x64);
    TFT_WriteData(0x03);
    TFT_WriteData(0x12);
    TFT_WriteData(0x81);

    /* 泵比控制 */
    TFT_WriteCmd(0xF7);
    TFT_WriteData(0x20);

    /* 电源控制 1 */
    TFT_WriteCmd(0xC0);
    TFT_WriteData(0x23);

    /* 电源控制 2 */
    TFT_WriteCmd(0xC1);
    TFT_WriteData(0x10);

    /* VCOM 控制 1 */
    TFT_WriteCmd(0xC5);
    TFT_WriteData(0x3E);
    TFT_WriteData(0x28);

    /* VCOM 控制 2 */
    TFT_WriteCmd(0xC7);
    TFT_WriteData(0x86);

    /* 内存访问控制 */
    TFT_WriteCmd(0x36);
    TFT_WriteData(0x48);  /* MX | BGR → 竖向 */

    /* 像素格式: 16-bit (RGB565) */
    TFT_WriteCmd(0x3A);
    TFT_WriteData(0x55);

    /* 帧速率控制 */
    TFT_WriteCmd(0xB1);
    TFT_WriteData(0x00);
    TFT_WriteData(0x18);  /* ~70 Hz */

    /* 显示功能控制 */
    TFT_WriteCmd(0xB6);
    TFT_WriteData(0x08);
    TFT_WriteData(0x82);
    TFT_WriteData(0x27);

    /* 启用 3Gamma */
    TFT_WriteCmd(0xF2);
    TFT_WriteData(0x00);

    /* Gamma 曲线 */
    TFT_WriteCmd(0x26);
    TFT_WriteData(0x01);

    /* 正 Gamma */
    TFT_WriteCmd(0xE0);
    TFT_WriteData(0x0F);
    TFT_WriteData(0x31);
    TFT_WriteData(0x2B);
    TFT_WriteData(0x0C);
    TFT_WriteData(0x0E);
    TFT_WriteData(0x08);
    TFT_WriteData(0x4E);
    TFT_WriteData(0xF1);
    TFT_WriteData(0x37);
    TFT_WriteData(0x07);
    TFT_WriteData(0x10);
    TFT_WriteData(0x03);
    TFT_WriteData(0x0E);
    TFT_WriteData(0x09);
    TFT_WriteData(0x00);

    /* 负 Gamma */
    TFT_WriteCmd(0xE1);
    TFT_WriteData(0x00);
    TFT_WriteData(0x0E);
    TFT_WriteData(0x14);
    TFT_WriteData(0x03);
    TFT_WriteData(0x11);
    TFT_WriteData(0x07);
    TFT_WriteData(0x31);
    TFT_WriteData(0xC1);
    TFT_WriteData(0x48);
    TFT_WriteData(0x08);
    TFT_WriteData(0x0F);
    TFT_WriteData(0x0C);
    TFT_WriteData(0x31);
    TFT_WriteData(0x36);
    TFT_WriteData(0x0F);

    /* 退出休眠 */
    TFT_WriteCmd(0x11);
    HAL_Delay(120);

    /* 开启显示 */
    TFT_WriteCmd(0x29);
    HAL_Delay(20);
}

/* ================================================================== */
/* GPIO 初始化                                                         */
/* ================================================================== */
static void TFT_GPIO_Init(void)
{
    GPIO_InitTypeDef g = {0};

    /* --- 时钟使能 --- */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();

    /* --- 初始输出电平 --- */
    /* 控制脚初始全高（CS/RS/WR/RD/RST 均为 inactive） */
    HAL_GPIO_WritePin(TFT_CS_PORT,  TFT_CS_PIN,  GPIO_PIN_SET);
    HAL_GPIO_WritePin(TFT_RS_PORT,  TFT_RS_PIN,  GPIO_PIN_SET);
    HAL_GPIO_WritePin(TFT_WR_PORT,  TFT_WR_PIN,  GPIO_PIN_SET);
    HAL_GPIO_WritePin(TFT_RD_PORT,  TFT_RD_PIN,  GPIO_PIN_SET);
    HAL_GPIO_WritePin(TFT_RST_PORT, TFT_RST_PIN, GPIO_PIN_SET);

    /* 数据总线初始低 */
    GPIOB->ODR &= ~TFT_DATA_H_MASK;
    GPIOD->ODR &= ~TFT_DATA_L_MASK;

    /* --- 控制引脚 (PP输出, 高速) --- */
    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Pull  = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;

    /* PC6: CS */
    g.Pin = TFT_CS_PIN;
    HAL_GPIO_Init(TFT_CS_PORT, &g);

    /* PA8: RS */
    g.Pin = TFT_RS_PIN;
    HAL_GPIO_Init(TFT_RS_PORT, &g);

    /* PA15: WR */
    g.Pin = TFT_WR_PIN;
    HAL_GPIO_Init(TFT_WR_PORT, &g);

    /* PD0: RD */
    g.Pin = TFT_RD_PIN;
    HAL_GPIO_Init(TFT_RD_PORT, &g);

    /* PD1: RST */
    g.Pin = TFT_RST_PIN;
    HAL_GPIO_Init(TFT_RST_PORT, &g);

    /* --- 数据引脚 D0-D3: PD7..PD4 --- */
    g.Pin = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    HAL_GPIO_Init(GPIOD, &g);

    /* --- 数据引脚 D4-D7: PB8..PB5 --- */
    g.Pin = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8;
    HAL_GPIO_Init(GPIOB, &g);
}

/* ================================================================== */
/* 公开 API                                                            */
/* ================================================================== */
void TFT_Init(void)
{
    TFT_GPIO_Init();
    TFT_Reset();
    TFT_InitRegisters();
}

void TFT_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    TFT_WriteCmd(0x2A);  /* 列地址 */
    TFT_WriteData16(x1);
    TFT_WriteData16(x2);

    TFT_WriteCmd(0x2B);  /* 页地址 */
    TFT_WriteData16(y1);
    TFT_WriteData16(y2);

    TFT_WriteCmd(0x2C);  /* 内存写 */
}

void TFT_FillScreen(uint16_t color)
{
    TFT_FillRect(0, 0, TFT_WIDTH, TFT_HEIGHT, color);
}

void TFT_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    uint32_t n = (uint32_t)w * (uint32_t)h;
    if (n == 0) return;

    TFT_SetWindow(x, y, x + w - 1, y + h - 1);

    uint8_t hi = (uint8_t)(color >> 8);
    uint8_t lo = (uint8_t)(color & 0xFF);

    while (n--) {
        TFT_WriteData(hi);
        TFT_WriteData(lo);
    }
}

void TFT_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    TFT_SetWindow(x, y, x, y);
    TFT_WriteData16(color);
}

/* ================================================================== */
/* 5×7 等宽 ASCII 字体 ( ' ' ~ '~', 共 95 字符 )                        */
/* ================================================================== */
static const uint8_t font5x7[95][5] = {
    {0x00,0x00,0x00,0x00,0x00}, /*   */
    {0x00,0x00,0x5F,0x00,0x00}, /* ! */
    {0x00,0x07,0x00,0x07,0x00}, /* " */
    {0x14,0x7F,0x14,0x7F,0x14}, /* # */
    {0x24,0x2A,0x7F,0x2A,0x12}, /* $ */
    {0x23,0x13,0x08,0x64,0x62}, /* % */
    {0x36,0x49,0x55,0x22,0x50}, /* & */
    {0x00,0x05,0x03,0x00,0x00}, /* ' */
    {0x00,0x1C,0x22,0x41,0x00}, /* ( */
    {0x00,0x41,0x22,0x1C,0x00}, /* ) */
    {0x08,0x2A,0x1C,0x2A,0x08}, /* * */
    {0x08,0x08,0x3E,0x08,0x08}, /* + */
    {0x00,0x50,0x30,0x00,0x00}, /* , */
    {0x08,0x08,0x08,0x08,0x08}, /* - */
    {0x00,0x60,0x60,0x00,0x00}, /* . */
    {0x20,0x10,0x08,0x04,0x02}, /* / */
    {0x3E,0x51,0x49,0x45,0x3E}, /* 0 */
    {0x00,0x42,0x7F,0x40,0x00}, /* 1 */
    {0x42,0x61,0x51,0x49,0x46}, /* 2 */
    {0x21,0x41,0x45,0x4B,0x31}, /* 3 */
    {0x18,0x14,0x12,0x7F,0x10}, /* 4 */
    {0x27,0x45,0x45,0x45,0x39}, /* 5 */
    {0x3C,0x4A,0x49,0x49,0x30}, /* 6 */
    {0x01,0x71,0x09,0x05,0x03}, /* 7 */
    {0x36,0x49,0x49,0x49,0x36}, /* 8 */
    {0x06,0x49,0x49,0x29,0x1E}, /* 9 */
    {0x00,0x36,0x36,0x00,0x00}, /* : */
    {0x00,0x56,0x36,0x00,0x00}, /* ; */
    {0x00,0x08,0x14,0x22,0x41}, /* < */
    {0x14,0x14,0x14,0x14,0x14}, /* = */
    {0x41,0x22,0x14,0x08,0x00}, /* > */
    {0x02,0x01,0x51,0x09,0x06}, /* ? */
    {0x32,0x49,0x79,0x41,0x3E}, /* @ */
    {0x7E,0x11,0x11,0x11,0x7E}, /* A */
    {0x7F,0x49,0x49,0x49,0x36}, /* B */
    {0x3E,0x41,0x41,0x41,0x22}, /* C */
    {0x7F,0x41,0x41,0x22,0x1C}, /* D */
    {0x7F,0x49,0x49,0x49,0x41}, /* E */
    {0x7F,0x09,0x09,0x01,0x01}, /* F */
    {0x3E,0x41,0x41,0x51,0x32}, /* G */
    {0x7F,0x08,0x08,0x08,0x7F}, /* H */
    {0x00,0x41,0x7F,0x41,0x00}, /* I */
    {0x20,0x40,0x41,0x3F,0x01}, /* J */
    {0x7F,0x08,0x14,0x22,0x41}, /* K */
    {0x7F,0x40,0x40,0x40,0x40}, /* L */
    {0x7F,0x02,0x04,0x02,0x7F}, /* M */
    {0x7F,0x04,0x08,0x10,0x7F}, /* N */
    {0x3E,0x41,0x41,0x41,0x3E}, /* O */
    {0x7F,0x09,0x09,0x09,0x06}, /* P */
    {0x3E,0x41,0x51,0x21,0x5E}, /* Q */
    {0x7F,0x09,0x19,0x29,0x46}, /* R */
    {0x46,0x49,0x49,0x49,0x31}, /* S */
    {0x01,0x01,0x7F,0x01,0x01}, /* T */
    {0x3F,0x40,0x40,0x40,0x3F}, /* U */
    {0x1F,0x20,0x40,0x20,0x1F}, /* V */
    {0x7F,0x20,0x18,0x20,0x7F}, /* W */
    {0x63,0x14,0x08,0x14,0x63}, /* X */
    {0x03,0x04,0x78,0x04,0x03}, /* Y */
    {0x61,0x51,0x49,0x45,0x43}, /* Z */
    {0x00,0x00,0x7F,0x41,0x41}, /* [ */
    {0x02,0x04,0x08,0x10,0x20}, /* \ */
    {0x41,0x41,0x7F,0x00,0x00}, /* ] */
    {0x04,0x02,0x01,0x02,0x04}, /* ^ */
    {0x40,0x40,0x40,0x40,0x40}, /* _ */
    {0x00,0x01,0x02,0x04,0x00}, /* ` */
    {0x20,0x54,0x54,0x54,0x78}, /* a */
    {0x7F,0x48,0x44,0x44,0x38}, /* b */
    {0x38,0x44,0x44,0x44,0x20}, /* c */
    {0x38,0x44,0x44,0x48,0x7F}, /* d */
    {0x38,0x54,0x54,0x54,0x18}, /* e */
    {0x08,0x7E,0x09,0x01,0x02}, /* f */
    {0x08,0x14,0x54,0x54,0x3C}, /* g */
    {0x7F,0x08,0x04,0x04,0x78}, /* h */
    {0x00,0x44,0x7D,0x40,0x00}, /* i */
    {0x20,0x40,0x44,0x3D,0x00}, /* j */
    {0x00,0x7F,0x10,0x28,0x44}, /* k */
    {0x00,0x41,0x7F,0x40,0x00}, /* l */
    {0x7C,0x04,0x18,0x04,0x78}, /* m */
    {0x7C,0x08,0x04,0x04,0x78}, /* n */
    {0x38,0x44,0x44,0x44,0x38}, /* o */
    {0x7C,0x14,0x14,0x14,0x08}, /* p */
    {0x08,0x14,0x14,0x18,0x7C}, /* q */
    {0x7C,0x08,0x04,0x04,0x08}, /* r */
    {0x48,0x54,0x54,0x54,0x20}, /* s */
    {0x04,0x3F,0x44,0x40,0x20}, /* t */
    {0x3C,0x40,0x40,0x20,0x7C}, /* u */
    {0x1C,0x20,0x40,0x20,0x1C}, /* v */
    {0x3C,0x40,0x30,0x40,0x3C}, /* w */
    {0x44,0x28,0x10,0x28,0x44}, /* x */
    {0x0C,0x50,0x50,0x50,0x3C}, /* y */
    {0x44,0x64,0x54,0x4C,0x44}, /* z */
    {0x00,0x08,0x36,0x41,0x00}, /* { */
    {0x00,0x00,0x7F,0x00,0x00}, /* | */
    {0x00,0x41,0x36,0x08,0x00}, /* } */
    {0x08,0x08,0x2A,0x1C,0x08}, /* ~ */
};

void TFT_DrawChar(uint16_t x, uint16_t y, char ch, uint16_t fg, uint16_t bg)
{
    if (ch < ' ' || ch > '~') ch = ' ';

    const uint8_t *bm = font5x7[ch - ' '];

    TFT_SetWindow(x, y, x + 5, y + 7);

    for (uint8_t row = 0; row < 8; row++) {
        uint8_t line = (row < 7) ? bm[row] : 0x00;
        for (uint8_t col = 0; col < 5; col++) {
            TFT_WriteData16((line & (0x80 >> col)) ? fg : bg);
        }
        /* 字符间 1px 间隔填充背景 */
        TFT_WriteData16(bg);
    }
    /* 行间 1px 背景 */
    TFT_SetWindow(x, y + 8, x + 5, y + 8);
    for (uint8_t i = 0; i < 6; i++) TFT_WriteData16(bg);
}

void TFT_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t fg, uint16_t bg)
{
    while (*str) {
        TFT_DrawChar(x, y, *str++, fg, bg);
        x += 6;  /* 5px 字符 + 1px 间隔 */
    }
}

void TFT_SetRotation(uint8_t rot)
{
    /* 仅支持默认竖向 (MADCTL=0x48)，其他旋转可按需扩展 */
    (void)rot;
    TFT_WriteCmd(0x36);
    TFT_WriteData(0x48);
}
