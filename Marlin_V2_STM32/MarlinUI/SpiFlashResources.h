/*
 * SpiFlashResources.h
 *
 *  Created on: 2019年7月1日
 *      Author: MSI-PC
 */

#ifndef MARLINUI_SPIFLASHRESOURCES_H_
#define MARLINUI_SPIFLASHRESOURCES_H_


#include "lvgl.h"


#ifdef __cplusplus
extern "C" {
#endif

#ifdef USE_SPI_FLASH_FONT

////////////////// SPI FLASH RES MAP///////////////////////////////////
// spiFlash中资源表
// 数据结构
// uint32_t SIZE; //资源大小在资源入口的前4个字节中
// uint32_t ADDR; //资源在SPIFLASH中的入口地址


// partition map

// APP [0 ~ 2*1024*1024)

// IMAGE [2*1024*1024 ~ 5*1024*1024)

// FONT  [5*1024*1024 ~ 8*1024*1024)

//only support bpp 8
	#define USE_LV_FONT_DEJAVU_10_CYRILLIC  8
	#define USE_LV_FONT_DEJAVU_10           8
	#define USE_LV_FONT_DEJAVU_10_LATIN_SUP 8
	#define USE_LV_FONT_DEJAVU_20_CYRILLIC  8
	#define USE_LV_FONT_DEJAVU_20           8
	#define USE_LV_FONT_DEJAVU_20_LATIN_SUP 8
	#define USE_LV_FONT_DEJAVU_30_CYRILLIC  8
	#define USE_LV_FONT_DEJAVU_30           8
	#define USE_LV_FONT_DEJAVU_30_LATIN_SUP 8
	#define USE_LV_FONT_DEJAVU_40_CYRILLIC  8
	#define USE_LV_FONT_DEJAVU_40           8
	#define USE_LV_FONT_DEJAVU_40_LATIN_SUP 8
	#define USE_LV_FONT_SYMBOL_10           8
	#define USE_LV_FONT_SYMBOL_20           8
	#define USE_LV_FONT_SYMBOL_30           8
	#define USE_LV_FONT_SYMBOL_40           8
	#define USE_MICROSOFT_YAHEI_ASCII_16    8
	#define USE_MICROSOFT_YAHEI_ASCII_20    8
	#define USE_MICROSOFT_YAHEI_CHINESE_16  8
	#define USE_MICROSOFT_YAHEI_CHINESE_20  8
	#define USE_MICROSOFT_YAHEI_SYMBOL_16   8
	#define USE_MICROSOFT_YAHEI_SYMBOL_20   8

	#define lv_font_dejavu_10_cyrillic_glyph_bitmap 5242880
	#define lv_font_dejavu_10_cyrillic_glyph_dsc 5245850
	#define lv_font_dejavu_10_glyph_bitmap 5246106
	#define lv_font_dejavu_10_glyph_dsc 5249696
	#define lv_font_dejavu_10_latin_sup_glyph_bitmap 5250076
	#define lv_font_dejavu_10_latin_sup_glyph_dsc 5253976
	#define lv_font_dejavu_20_cyrillic_glyph_bitmap 5254360
	#define lv_font_dejavu_20_cyrillic_glyph_dsc 5267920
	#define lv_font_dejavu_20_glyph_bitmap 5268176
	#define lv_font_dejavu_20_glyph_dsc 5284276
	#define lv_font_dejavu_20_latin_sup_glyph_bitmap 5284656
	#define lv_font_dejavu_20_latin_sup_glyph_dsc 5301996
	#define lv_font_dejavu_30_cyrillic_glyph_bitmap 5302380
	#define lv_font_dejavu_30_cyrillic_glyph_dsc 5331300
	#define lv_font_dejavu_30_glyph_bitmap 5331556
	#define lv_font_dejavu_30_glyph_dsc 5365906
	#define lv_font_dejavu_30_latin_sup_glyph_bitmap 5366286
	#define lv_font_dejavu_30_latin_sup_glyph_dsc 5403156
	#define lv_font_dejavu_40_cyrillic_glyph_bitmap 5403540
	#define lv_font_dejavu_40_cyrillic_glyph_dsc 5454500
	#define lv_font_dejavu_40_glyph_bitmap 5454756
	#define lv_font_dejavu_40_glyph_dsc 5514196
	#define lv_font_dejavu_40_latin_sup_glyph_bitmap 5514576
	#define lv_font_dejavu_40_latin_sup_glyph_dsc 5578576
	#define lv_font_symbol_10_glyph_bitmap 5578960
	#define lv_font_symbol_10_glyph_dsc 5583200
	#define lv_font_symbol_20_glyph_bitmap 5583400
	#define lv_font_symbol_20_glyph_dsc 5600680
	#define lv_font_symbol_30_glyph_bitmap 5600880
	#define lv_font_symbol_30_glyph_dsc 5640120
	#define lv_font_symbol_40_glyph_bitmap 5640320
	#define lv_font_symbol_40_glyph_dsc 5710320
	#define microsoft_yahei_ascii_16_glyph_bitmap 5710520
	#define microsoft_yahei_ascii_16_glyph_dsc 5719464
	#define microsoft_yahei_ascii_20_glyph_bitmap 5719848
	#define microsoft_yahei_ascii_20_glyph_dsc 5733968
	#define microsoft_yahei_chinese_16_glyph_bitmap 5734352
	#define microsoft_yahei_chinese_16_glyph_dsc 6459536
	#define microsoft_yahei_chinese_20_glyph_bitmap 6473536
	#define microsoft_yahei_chinese_20_glyph_dsc 7651056
	#define microsoft_yahei_symbol_16_glyph_bitmap 7665056
	#define microsoft_yahei_symbol_16_glyph_dsc 7676032
	#define microsoft_yahei_symbol_20_glyph_bitmap 7676232
	#define microsoft_yahei_symbol_20_glyph_dsc 7693512

//struct lv_font_glyph_dsc_t;



//////////////////////// SPI FLASH Font  ///////////////////////////////////////

/**
 * Generic bitmap get function used in 'font->get_bitmap' when the font NOT contains all characters in the range (sparse)
 * @param font pointer to font
 * @param unicode_letter an unicode letter which bitmap should be get
 * @return pointer to the bitmap or NULL if not found
 */
const uint8_t * lv_font_get_spiflash_bitmap_sparse(const lv_font_t * font, uint32_t unicode_letter);

/**
 * Generic glyph width get function used in 'font->get_bitmap' when the font NOT contains all characters in the range (sparse)
 * @param font pointer to font
 * @param unicode_letter an unicode letter which width should be get
 * @return width of the glyph or -1 if not found
 */
int16_t lv_font_get_spiflash_width_sparse(const lv_font_t * font, uint32_t unicode_letter);

/**
 * Generic bitmap get function used in 'font->get_bitmap' when the font contains all characters in the range
 * @param font pointer to font
 * @param unicode_letter an unicode letter which bitmap should be get
 * @return pointer to the bitmap or NULL if not found
 */
const uint8_t * lv_font_get_spiflash_bitmap_continuous(const lv_font_t * font, uint32_t unicode_letter);

/**
 * Generic glyph width get function used in 'font->get_width' when the font contains all characters in the range
 * @param font pointer to font
 * @param unicode_letter an unicode letter which width should be get
 * @return width of the gylph or -1 if not found
 */
int16_t lv_font_get_spiflash_width_continuous(const lv_font_t * font, uint32_t unicode_letter);

#endif

#define lv_font_get_bitmap_sparse lv_font_get_spiflash_bitmap_sparse
#define lv_font_get_width_sparse lv_font_get_spiflash_width_sparse
#define lv_font_get_bitmap_continuous lv_font_get_spiflash_bitmap_continuous
#define lv_font_get_width_continuous lv_font_get_spiflash_width_continuous

#ifdef __cplusplus
}
#endif

#endif /* MARLINUI_SPIFLASHRESOURCES_H_ */
