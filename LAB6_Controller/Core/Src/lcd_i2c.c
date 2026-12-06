#include "lcd_i2c.h"

#define LCD_RS		0x01	// P0: 0 = lenh, 1 = du lieu
#define LCD_EN		0x04	// P2: LCD chot du lieu o canh xuong
#define LCD_BL		0x08	// P3: bat den nen
#define I2C_TIMEOUT	10		// ms
#define SKIP_ADDR	0x38	// dia chi DHT20 tren cung bus, khong duoc nham la LCD

extern I2C_HandleTypeDef hi2c1;

static uint8_t lcd_addr = 0;					// dia chi 8 bit cho HAL (7 bit << 1), 0 = chua tim thay
static char    shadow[LCD_ROWS][LCD_COLS];		// noi dung dang hien tren LCD, de chi ghi ky tu thay doi

/* ---------------- Tang thap ---------------- */

// Gui 4 bit cao cua 'nibble' kem 1 xung EN (chi dung luc khoi tao)
static void lcd_send_nibble(uint8_t nibble){
	uint8_t data = (nibble & 0xF0) | LCD_BL;
	uint8_t seq[2] = { data | LCD_EN, data };		// EN = 1 roi EN = 0
	SoftwareI2C_WriteBytes(lcd_addr, seq, 2);
}

// Gui 1 byte = 2 nua, moi nua 1 xung EN -> 4 byte I2C trong 1 lan truyen. Tra ve 1 neu thanh cong
static uint8_t lcd_send(uint8_t byte, uint8_t rs){
	uint8_t hi = (byte & 0xF0)        | LCD_BL | rs;
	uint8_t lo = ((byte << 4) & 0xF0) | LCD_BL | rs;
	uint8_t seq[4] = { hi | LCD_EN, hi, lo | LCD_EN, lo };

	/* Gui tung byte rieng de Proteus PCF8574 xu ly on dinh. */
	for (uint8_t i = 0; i < 4; i++){
		if (SoftwareI2C_WriteBytes(lcd_addr, &seq[i], 1) != SOFTWARE_I2C_OK)
			return 0;
	}
	return 1;
}

static uint8_t lcd_cmd(uint8_t cmd){ return lcd_send(cmd, 0); }
static uint8_t lcd_data(uint8_t ch){ return lcd_send(ch, LCD_RS); }

/* ---------------- Public ---------------- */

void LCD_Init(void){
	// Do dia chi: PCF8574 = 0x20-0x27, PCF8574A = 0x38-0x3F (tuy cau han A0-A2)
	static const uint8_t base[2] = { 0x20, 0x38 };
	for (int b = 0; b < 2 && lcd_addr == 0; b++){
		for (uint8_t a = base[b]; a < base[b] + 8; a++){
			if (a == SKIP_ADDR) continue;
			uint8_t probe = 0x08;
			if (SoftwareI2C_WriteBytes(a << 1, &probe, 1) == SOFTWARE_I2C_OK){
				lcd_addr = a << 1;
				break;
			}
		}
	}
	if (lcd_addr == 0){
		// Khong co LCD: moi ham khac tu bo qua, chuong trinh van chay binh thuong
		Log_Printf("LCD: khong tim thay thiet bi I2C\r\n");
		return;
	}
	Log_Printf("LCD: tim thay o dia chi 0x%02X\r\n", lcd_addr >> 1);

	// Trinh tu khoi tao 4 bit (datasheet HD44780, Figure 24)
	HAL_Delay(50);								// cho LCD on dinh nguon (> 40 ms)
	lcd_send_nibble(0x30); HAL_Delay(5);
	lcd_send_nibble(0x30); HAL_Delay(1);
	lcd_send_nibble(0x30); HAL_Delay(1);
	lcd_send_nibble(0x20); HAL_Delay(1);		// chuyen sang che do 4 bit
	lcd_cmd(0x28);								// 4 bit, 2 dong, font 5x8
	lcd_cmd(0x0C);								// bat hien thi, tat con tro
	lcd_cmd(0x06);								// ghi xong tu dich con tro sang phai
	lcd_cmd(0x01); HAL_Delay(2);				// xoa man hinh (lenh cham nhat ~1.5 ms)

	/* Khoi tao buffer shadow sau khi LCD da hien thi. */
	for (int r = 0; r < LCD_ROWS; r++)
		for (int c = 0; c < LCD_COLS; c++) shadow[r][c] = ' ';
}

uint8_t LCD_IsReady(void){
	return lcd_addr != 0;
}

void LCD_SetCursor(uint8_t row, uint8_t col){
	if (!lcd_addr || row >= LCD_ROWS || col >= LCD_COLS) return;
	static const uint8_t row_start[LCD_ROWS] = { 0x00, 0x40 };	// dia chi DDRAM dau moi dong
	lcd_cmd(0x80 | (row_start[row] + col));
}

void LCD_Print(const char *s){
	if (!lcd_addr) return;
	while (*s) lcd_data((uint8_t)*s++);
}

void LCD_WriteLine(uint8_t row, const char *text){
	if (!lcd_addr || row >= LCD_ROWS) return;

	static const uint8_t row_start[LCD_ROWS] = { 0x00, 0x40 };

	uint8_t start = LCD_COLS;
	uint8_t end = LCD_COLS;
	const char *p = text;
	for (uint8_t i = 0; i < LCD_COLS; i++){
		char ch = *p ? *p++ : ' ';
		if (shadow[row][i] != ch){
			if (start == LCD_COLS) start = i;
			end = i + 1;
		}
	}

	if (start == LCD_COLS) return;

	lcd_cmd(0x80 | (row_start[row] + start));
	p = text;
	for (uint8_t i = 0; i < start; i++) (void)(*p ? *p++ : ' ');
	for (uint8_t i = start; i < end; i++){
		char ch = *p ? *p++ : ' ';
		if (!lcd_data((uint8_t)ch)){
			for (uint8_t c = i; c < LCD_COLS; c++) shadow[row][c] = 0;
			return;
		}
		shadow[row][i] = ch;
	}
}

void LCD_Clear(void){
	// Khong dung lenh 0x01 (LCD ban 1.5 ms): ghi khoang trang, chi gui o dang co chu
	LCD_WriteLine(0, "");
	LCD_WriteLine(1, "");
}
