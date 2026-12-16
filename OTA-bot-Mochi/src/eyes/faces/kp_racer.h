/**
 * @file kp_racer.h
 * @brief Kevin's 86 racer: a helmeted mochi character with five driving tempers.
 * @details One catalog face whose temper cycles while it is shown: a boost
 *          burst on entry, then idle, cool, determined, boost and a brief
 *          panic startle. All geometry is drawn in a 480-unit design space
 *          and scaled to the panel, so the character survives any screen.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "../face_support.h"
#include "../face_backgrounds.h"

namespace face_defs { namespace kp_racer_face {

/** @brief The character's tempers, in reel order. */
enum KpTemper : uint8_t { KP_IDLE, KP_COOL, KP_DETERMINED, KP_BOOST, KP_PANIC };

inline constexpr uint16_t KP_NAVY = eye_rgb(12, 18, 30);
inline constexpr uint16_t KP_INK = eye_rgb(24, 24, 32);
inline constexpr uint16_t KP_CREAM = eye_rgb(250, 242, 200);
inline constexpr uint16_t KP_RED = eye_rgb(233, 44, 50);
inline constexpr uint16_t KP_RED_DK = eye_rgb(169, 18, 24);
inline constexpr uint16_t KP_WHITE = eye_rgb(245, 245, 245);
inline constexpr uint16_t KP_PIPE = eye_rgb(120, 120, 130);
inline constexpr uint16_t KP_PIPE_DK = eye_rgb(40, 40, 48);
inline constexpr uint16_t KP_BLUSH = eye_rgb(254, 162, 177);
inline constexpr uint16_t KP_AMBER = eye_rgb(253, 152, 44);
inline constexpr uint16_t KP_AMBER_DK = eye_rgb(146, 64, 2);
inline constexpr uint16_t KP_CYAN = eye_rgb(12, 231, 235);
inline constexpr uint16_t KP_YELLOW = eye_rgb(255, 209, 26);
inline constexpr uint16_t KP_MOUTH = eye_rgb(146, 26, 34);
inline constexpr uint16_t KP_TONGUE = eye_rgb(244, 114, 182);
inline constexpr uint16_t KP_SWEAT = eye_rgb(147, 197, 253);
inline constexpr uint16_t KP_GLOSS = eye_rgb(255, 150, 155);
inline constexpr uint16_t KP_FLAME = eye_rgb(249, 115, 22);

/** @brief Speed kanji stamp extracted from Kevin's idle artwork (50x46, one bit per pixel). */
inline constexpr uint64_t KP_KANJI[46] = {
	0x00000003F8000ULL, 0x01800003F8000ULL, 0x03C00003F8000ULL, 0x07E00003F8000ULL,
	0x0FF83FFFFFFFEULL, 0x1FFC3FFFFFFFEULL, 0x0FFE3FFFFFFFEULL, 0x07FF3FFFFFFFEULL,
	0x03FF3FFFFFFFEULL, 0x01FF3FFFFFFFCULL, 0x00FE0003F8000ULL, 0x007C0003F8000ULL,
	0x00381FFFFFFF8ULL, 0x00001FFFFFFF8ULL, 0x00001FFFFFFF8ULL, 0x00001FFFFFFF8ULL,
	0x00001FFFFFFF8ULL, 0x00001FC3F83F8ULL, 0x00001FC3F83F8ULL, 0x1FFE1FC3F83F8ULL,
	0x3FFF1FC7FC3F8ULL, 0x3FFF1FFFFFFF8ULL, 0x3FFF1FFFFFFF8ULL, 0x3FFF1FFFFFFF8ULL,
	0x3FFF1FFFFFFF8ULL, 0x00FF0FFFFFFF0ULL, 0x007F003FFF800ULL, 0x007F007FFFC00ULL,
	0x007F01FFFFF00ULL, 0x007F03FFFFF80ULL, 0x007F0FFFFFFE0ULL, 0x007F1FFBFBFFCULL,
	0x007E7FF3F9FFEULL, 0x007F7FE3F8FFCULL, 0x00FF3FC3F83F8ULL, 0x00FF1F03F81F0ULL,
	0x01FF8E03F8070ULL, 0x07FFE003F8000ULL, 0x1FFFF00000000ULL, 0x3FFFFFA0005FFULL,
	0x3FFFFFFFFFFFFULL, 0x1FE7FFFFFFFFEULL, 0x1FC1FFFFFFFFEULL, 0x0F80FFFFFFFFEULL,
	0x0F003FFFFFFFCULL, 0x040003FFFFFFCULL};

/** @brief Per-frame placement: scale, centering and the temper's motion offset. */
struct KpPose {
	int32_t s = 480;		/**< Short-side pixels; design space is 480. */
	int32_t ox = 0, oy = 0;	/**< Centering offset in device pixels. */
	int32_t dx = 0, dy = 0;	/**< Motion offset in design units. */
	float blink = 1;		/**< Eye-open fraction for the calm tempers. */
	KpTemper temper = KP_IDLE;
	uint32_t ms = 0;
};

/** @brief Map a design X coordinate to the panel. */
inline int16_t kx(const EyeConfig &cfg, const KpPose &p, int32_t v) {
	(void)cfg; return int16_t(p.ox + (v + p.dx) * p.s / 480);
}
/** @brief Map a design Y coordinate to the panel. */
inline int16_t ky(const EyeConfig &cfg, const KpPose &p, int32_t v) {
	(void)cfg; return int16_t(p.oy + (v + p.dy) * p.s / 480);
}
/** @brief Map a design length to the panel, never below one pixel when positive. */
inline int16_t kl(const KpPose &p, int32_t v) {
	int32_t out = v * p.s / 480; return int16_t(out < 1 && v > 0 ? 1 : out);
}

/** @brief Filled rectangle in design space. */
inline void kp_rect(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color) {
	gfx->fillRect(kx(cfg, p, x), ky(cfg, p, y), kl(p, w), kl(p, h), color);
}
/** @brief Filled rounded rectangle in design space. */
inline void kp_round(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t x, int32_t y, int32_t w, int32_t h, int32_t r, uint16_t color) {
	gfx->fillRoundRect(kx(cfg, p, x), ky(cfg, p, y), kl(p, w), kl(p, h), kl(p, r), color);
}
/** @brief Filled circle in design space. */
inline void kp_circle(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t cx, int32_t cy, int32_t r, uint16_t color) {
	gfx->fillCircle(kx(cfg, p, cx), ky(cfg, p, cy), kl(p, r), color);
}
/** @brief Filled ellipse in design space. */
inline void kp_ellipse(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t cx, int32_t cy, int32_t rx, int32_t ry, uint16_t color) {
	gfx->fillEllipse(kx(cfg, p, cx), ky(cfg, p, cy), kl(p, rx), kl(p, ry), color);
}
/** @brief Filled triangle in design space. */
inline void kp_tri(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint16_t color) {
	gfx->fillTriangle(kx(cfg, p, x0), ky(cfg, p, y0), kx(cfg, p, x1), ky(cfg, p, y1),
		kx(cfg, p, x2), ky(cfg, p, y2), color);
}
/** @brief Filled quad in design space, as two triangles. */
inline void kp_quad(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2,
		int32_t x3, int32_t y3, uint16_t color) {
	kp_tri(gfx, cfg, p, x0, y0, x1, y1, x2, y2, color);
	kp_tri(gfx, cfg, p, x0, y0, x2, y2, x3, y3, color);
}
/** @brief Thick line in design space, drawn as a quad. */
inline void kp_thick(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t w, uint16_t color) {
	float dx = float(x1 - x0), dy = float(y1 - y0);
	float len = sqrtf(dx * dx + dy * dy); if (len < 1) { return; }
	int32_t px = int32_t(-dy / len * w / 2), py = int32_t(dx / len * w / 2);
	kp_quad(gfx, cfg, p, x0 + px, y0 + py, x1 + px, y1 + py, x1 - px, y1 - py, x0 - px, y0 - py, color);
}
/** @brief Dotted arc: filled dots along a circular arc, angles in degrees. */
inline void kp_arc(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t cx, int32_t cy, int32_t r, int32_t from, int32_t to, int32_t dot, uint16_t color) {
	for (int32_t a = from; a <= to; a += 12) {
		float rad = float(a) * 0.0174533f;
		kp_circle(gfx, cfg, p, cx + int32_t(cosf(rad) * r), cy + int32_t(sinf(rad) * r), dot, color);
	}
}
/** @brief Four-point sparkle star in design space. */
inline void kp_star(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t cx, int32_t cy, int32_t r, uint16_t color) {
	int32_t q = r / 4;
	kp_tri(gfx, cfg, p, cx, cy - r, cx + q, cy - q, cx - q, cy - q, color);
	kp_tri(gfx, cfg, p, cx, cy + r, cx + q, cy + q, cx - q, cy + q, color);
	kp_tri(gfx, cfg, p, cx - r, cy, cx - q, cy - q, cx - q, cy + q, color);
	kp_tri(gfx, cfg, p, cx + r, cy, cx + q, cy - q, cx + q, cy + q, color);
}
/** @brief Centered built-in-font text; size is in design units of the 6x8 font scale. */
inline void kp_text(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p, const char *text,
		int32_t cx, int32_t cy, int32_t size, uint16_t color) {
	int32_t dev = size * p.s / 480; if (dev < 1) { dev = 1; }
	gfx->setTextSize(uint8_t(dev));
	gfx->setTextColor(color);
	int32_t w = int32_t(strlen(text)) * 6 * size;
	gfx->setCursor(kx(cfg, p, cx - w / 2), ky(cfg, p, cy - 4 * size));
	gfx->print(text);
}
/** @brief Draw the speed kanji stamp into the headband, merging horizontal runs. */
inline void kp_kanji(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	int32_t block = kl(p, 1);
	for (int32_t row = 0; row < 46; ++row) {
		uint64_t bits = KP_KANJI[row];
		for (int32_t col = 0; col < 50;) {
			if (!(bits & (1ULL << (49 - col)))) { ++col; continue; }
			int32_t start = col;
			while (col < 50 && (bits & (1ULL << (49 - col)))) { ++col; }
			gfx->fillRect(kx(cfg, p, 215 + start), ky(cfg, p, 148 + row),
				kl(p, col - start), block, KP_RED);
		}
	}
}

/** @brief Thin line in design space. */
inline void kp_line(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint16_t color) {
	gfx->drawLine(kx(cfg, p, x0), ky(cfg, p, y0), kx(cfg, p, x1), ky(cfg, p, y1), color);
}
/** @brief One sweat drop: a circle with a triangle tip above it. */
inline void kp_drop(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t cx, int32_t cy, int32_t r) {
	kp_circle(gfx, cfg, p, cx, cy + r, r, KP_SWEAT);
	kp_tri(gfx, cfg, p, cx - r, cy + r, cx + r, cy + r, cx, cy - r - 2, KP_SWEAT);
}

/** @brief Backdrop per temper: grid floor, chevrons, or radiating speed rays. */
inline void kp_background(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	KpPose flat = p; flat.dx = 0; flat.dy = 0;
	gfx->fillRect(0, 0, cfg.screenW, cfg.screenH, KP_NAVY);
	if (p.temper == KP_IDLE || p.temper == KP_COOL) {
		uint16_t grid = eye_mix(KP_CYAN, KP_NAVY, 55);
		for (int32_t i = -5; i <= 5; ++i) {
			kp_line(gfx, cfg, flat, 240 + i * 36, 398, 240 + i * 118, 479, grid);
		}
		int32_t shift = p.temper == KP_COOL ? int32_t(p.ms / 80 % 14) : 0;
		for (int32_t y : {408, 422, 440, 462}) {
			if (y + shift < 478) { kp_line(gfx, cfg, flat, 8, y + shift, 472, y + shift, grid); }
		}
		const int32_t spark[3][3] = {{66, 84, 9}, {414, 70, 7}, {388, 150, 6}};
		for (int32_t i = 0; i < 3; ++i) {
			if ((p.ms / 700 + i) % 3) {
				kp_star(gfx, cfg, flat, spark[i][0], spark[i][1], spark[i][2],
					eye_mix(KP_WHITE, KP_NAVY, 25));
			}
		}
	} else if (p.temper == KP_DETERMINED) {
		uint16_t chev = eye_mix(KP_RED, KP_NAVY, 45);
		for (int32_t cy : {150, 240, 330}) {
			kp_quad(gfx, cfg, flat, 26, cy - 28, 64, cy, 26, cy + 28, 42, cy, chev);
		}
		for (int32_t i = 0; i < 5; ++i) {
			int32_t len = 40 + int32_t((p.ms / 30 + i * 37) % 60);
			kp_rect(gfx, cfg, flat, 440 - len, 120 + i * 64, len, 4, eye_mix(KP_CYAN, KP_NAVY, 60));
		}
	} else {
		uint16_t ray = eye_mix(p.temper == KP_BOOST ? KP_CYAN : KP_RED, KP_NAVY, 62);
		int32_t spin = p.temper == KP_BOOST ? int32_t(p.ms / 90 % 30) : 0;
		for (int32_t i = 0; i < 12; ++i) {
			float rad = float(i * 30 + spin) * 0.0174533f;
			kp_line(gfx, cfg, flat, 240, 240, 240 + int32_t(cosf(rad) * 330),
				240 + int32_t(sinf(rad) * 330), ray);
		}
		if (p.temper == KP_BOOST) {
			kp_star(gfx, cfg, flat, 56, 60, 16, KP_YELLOW);
			kp_star(gfx, cfg, flat, 424, 84, 12, KP_YELLOW);
		}
	}
}

/** @brief One exhaust flame: layered triangles along a direction given in tenths. */
inline void kp_flame(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t tx, int32_t ty, int32_t dx, int32_t dy, int32_t len, int32_t w, uint16_t color) {
	int32_t px = -dy * w / 10, py = dx * w / 10;
	kp_tri(gfx, cfg, p, tx + px, ty + py, tx - px, ty - py, tx + dx * len / 10, ty + dy * len / 10, color);
}
/** @brief Twin stacked exhausts per side, with flames or steam by temper. */
inline void kp_exhausts(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	const int32_t tips[4][2] = {{52, 303}, {55, 353}, {428, 303}, {425, 353}};
	kp_thick(gfx, cfg, p, 98, 270, 52, 303, 25, KP_INK);
	kp_thick(gfx, cfg, p, 98, 270, 52, 303, 18, KP_PIPE);
	kp_thick(gfx, cfg, p, 98, 318, 55, 353, 25, KP_INK);
	kp_thick(gfx, cfg, p, 98, 318, 55, 353, 18, KP_PIPE);
	kp_thick(gfx, cfg, p, 382, 270, 428, 303, 25, KP_INK);
	kp_thick(gfx, cfg, p, 382, 270, 428, 303, 18, KP_PIPE);
	kp_thick(gfx, cfg, p, 382, 318, 425, 353, 25, KP_INK);
	kp_thick(gfx, cfg, p, 382, 318, 425, 353, 18, KP_PIPE);
	for (auto &tip : tips) {
		kp_circle(gfx, cfg, p, tip[0], tip[1], 12, KP_INK);
		kp_circle(gfx, cfg, p, tip[0], tip[1], 8, KP_PIPE_DK);
	}
	if (p.temper == KP_DETERMINED || p.temper == KP_BOOST) {
		int32_t len = p.temper == KP_BOOST ? 34 + int32_t(p.ms / 70 % 3) * 6
			: 26 + int32_t(p.ms / 90 % 3) * 5;
		for (auto &tip : tips) {
			int32_t dx = tip[0] < 240 ? -6 : 6;
			kp_flame(gfx, cfg, p, tip[0], tip[1], dx, 8, len, 13, KP_FLAME);
			kp_flame(gfx, cfg, p, tip[0], tip[1], dx, 8, len * 7 / 10, 9, KP_AMBER);
			kp_flame(gfx, cfg, p, tip[0], tip[1], dx, 8, len * 45 / 100, 5, KP_YELLOW);
		}
	}
	if (p.temper == KP_PANIC) {
		int32_t phase = int32_t(p.ms / 120 % 3);
		uint16_t steam = eye_mix(KP_WHITE, KP_NAVY, uint8_t(30 + phase * 25));
		kp_circle(gfx, cfg, p, 38, 314, 8 + phase * 5, steam);
		kp_circle(gfx, cfg, p, 41, 364, 8 + phase * 5, steam);
		kp_circle(gfx, cfg, p, 442, 314, 8 + phase * 5, steam);
		kp_circle(gfx, cfg, p, 439, 364, 8 + phase * 5, steam);
	}
}

/** @brief One scanline pass of the helmet dome; stripes are cut into white passes. */
inline void kp_dome_pass(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p,
		int32_t rx, int32_t ry, uint16_t color, bool stripes) {
	for (int32_t y = 134 - ry; y <= 141; y += 2) {
		float f = float(y - 134) / float(ry);
		int32_t half = int32_t(rx * sqrtf(1 - f * f));
		kp_rect(gfx, cfg, p, 240 - half, y, 2 * half, 3, color);
		if (stripes) {
			for (int32_t sx : {168, 240, 312}) {
				if (sx - 15 > 240 - half && sx + 15 < 240 + half) {
					kp_rect(gfx, cfg, p, sx - 15, y, 30, 3, KP_RED);
				}
			}
		}
	}
}
/** @brief Helmet dome: striped for idle, solid red with a dark brow band otherwise. */
inline void kp_dome(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	bool idle = p.temper == KP_IDLE;
	kp_dome_pass(gfx, cfg, p, 170, 111, KP_INK, false);
	kp_dome_pass(gfx, cfg, p, 167, 108, idle ? KP_WHITE : KP_RED, idle);
	if (!idle) { kp_rect(gfx, cfg, p, 110, 102, 260, 38, KP_RED_DK); }
	kp_ellipse(gfx, cfg, p, 173, 64, 49, 20, idle ? eye_rgb(210, 215, 225) : KP_GLOSS);
}
/** @brief Face, helmet, headband with kanji stamp, and the 86 plate. */
inline void kp_helmet(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	kp_round(gfx, cfg, p, 92, 126, 296, 277, 78, KP_INK);
	kp_round(gfx, cfg, p, 101, 134, 278, 261, 70, KP_CREAM);
	kp_dome(gfx, cfg, p);
	if (p.temper == KP_IDLE) {
		kp_round(gfx, cfg, p, 96, 206, 30, 104, 13, KP_INK);
		kp_round(gfx, cfg, p, 354, 206, 30, 104, 13, KP_INK);
		kp_round(gfx, cfg, p, 101, 211, 20, 94, 10, KP_RED);
		kp_round(gfx, cfg, p, 359, 211, 20, 94, 10, KP_RED);
	}
	kp_rect(gfx, cfg, p, 80, 144, 320, 54, KP_INK);
	kp_rect(gfx, cfg, p, 84, 148, 312, 46, KP_WHITE);
	kp_quad(gfx, cfg, p, 398, 152, 452, 140, 458, 168, 402, 172, KP_INK);
	kp_quad(gfx, cfg, p, 402, 156, 448, 146, 452, 164, 404, 167, KP_WHITE);
	kp_quad(gfx, cfg, p, 400, 176, 448, 178, 442, 200, 402, 192, KP_INK);
	kp_quad(gfx, cfg, p, 404, 180, 443, 181, 439, 194, 405, 188, KP_WHITE);
	kp_kanji(gfx, cfg, p);
}
/** @brief The 86 plate, drawn last so wide face features never cover it. */
inline void kp_plate(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	kp_round(gfx, cfg, p, 334, 231, 54, 45, 9, KP_INK);
	kp_round(gfx, cfg, p, 338, 235, 46, 37, 7, KP_WHITE);
	kp_text(gfx, cfg, p, "86", 361, 254, 3, KP_INK);
}

/** @brief Idle face: glossy eyes with a slow glance, blush, cat mouth. */
inline void kp_face_idle(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	int32_t gx = (int32_t(p.ms / 1700 % 3) - 1) * 6;
	int32_t ry = int32_t(32 * p.blink); if (ry < 4) { ry = 4; }
	for (int32_t cx : {183, 297}) {
		kp_ellipse(gfx, cfg, p, cx + gx, 254, 18, ry, KP_INK);
		if (p.blink > 0.5f) {
			kp_circle(gfx, cfg, p, cx + gx - 6, 240, 5, KP_WHITE);
			kp_circle(gfx, cfg, p, cx + gx + 7, 264, 3, KP_WHITE);
		}
	}
	kp_ellipse(gfx, cfg, p, 138, 296, 17, 10, KP_BLUSH);
	kp_ellipse(gfx, cfg, p, 342, 296, 17, 10, KP_BLUSH);
	kp_arc(gfx, cfg, p, 228, 316, 11, 15, 165, 3, KP_INK);
	kp_arc(gfx, cfg, p, 252, 316, 11, 15, 165, 3, KP_INK);
}
/** @brief Cool face: cyan shades with light streaks, smirk and one fang. */
inline void kp_face_cool(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	kp_round(gfx, cfg, p, 133, 208, 214, 72, 26, KP_INK);
	kp_round(gfx, cfg, p, 139, 214, 202, 61, 22, KP_CYAN);
	kp_round(gfx, cfg, p, 150, 225, 180, 40, 16, KP_INK);
	uint16_t streak = eye_mix(KP_WHITE, KP_CYAN, 55);
	kp_quad(gfx, cfg, p, 168, 222, 206, 222, 182, 258, 156, 258, streak);
	kp_quad(gfx, cfg, p, 232, 222, 254, 222, 240, 258, 224, 258, streak);
	kp_arc(gfx, cfg, p, 240, 312, 16, 20, 140, 3, KP_INK);
	kp_tri(gfx, cfg, p, 262, 320, 276, 320, 269, 334, KP_WHITE);
}
/** @brief Determined face: slanted amber eyes under angled brows, gritted teeth. */
inline void kp_face_determined(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	kp_quad(gfx, cfg, p, 150, 224, 218, 236, 222, 268, 156, 278, KP_WHITE);
	kp_quad(gfx, cfg, p, 330, 224, 262, 236, 258, 268, 324, 278, KP_WHITE);
	for (int32_t cx : {188, 292}) {
		kp_circle(gfx, cfg, p, cx, 252, 17, KP_AMBER);
		kp_ellipse(gfx, cfg, p, cx, 240, 17, 8, KP_AMBER_DK);
		kp_ellipse(gfx, cfg, p, cx, 254, 7, 10, KP_INK);
		kp_circle(gfx, cfg, p, cx - 6, 246, 3, KP_WHITE);
	}
	kp_quad(gfx, cfg, p, 144, 202, 224, 218, 228, 232, 150, 216, KP_INK);
	kp_quad(gfx, cfg, p, 336, 202, 256, 218, 252, 232, 330, 216, KP_INK);
	kp_round(gfx, cfg, p, 205, 318, 70, 26, 6, KP_INK);
	kp_round(gfx, cfg, p, 209, 322, 62, 18, 4, KP_WHITE);
	kp_rect(gfx, cfg, p, 224, 322, 3, 18, KP_INK);
	kp_rect(gfx, cfg, p, 239, 322, 3, 18, KP_INK);
	kp_rect(gfx, cfg, p, 254, 322, 3, 18, KP_INK);
	kp_rect(gfx, cfg, p, 209, 330, 62, 3, KP_INK);
}
/** @brief Boost face: star eyes and a fanged open grin, with the BOOST burst. */
inline void kp_face_boost(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	for (int32_t cx : {183, 297}) {
		kp_ellipse(gfx, cfg, p, cx, 252, 22, 28, KP_INK);
		kp_star(gfx, cfg, p, cx, 252, 19, KP_YELLOW);
		kp_star(gfx, cfg, p, cx, 252, 9, KP_WHITE);
	}
	kp_ellipse(gfx, cfg, p, 240, 328, 40, 27, KP_MOUTH);
	kp_rect(gfx, cfg, p, 196, 292, 88, 26, KP_CREAM);
	kp_ellipse(gfx, cfg, p, 240, 342, 22, 11, KP_TONGUE);
	kp_tri(gfx, cfg, p, 210, 318, 234, 318, 222, 348, KP_WHITE);
	kp_tri(gfx, cfg, p, 246, 318, 270, 318, 258, 348, KP_WHITE);
	kp_ellipse(gfx, cfg, p, 336, 421, 66, 34, KP_YELLOW);
	kp_star(gfx, cfg, p, 282, 392, 12, KP_YELLOW);
	kp_star(gfx, cfg, p, 392, 398, 10, KP_YELLOW);
	kp_text(gfx, cfg, p, "BOOST!", 336, 421, 3, KP_INK);
}
/** @brief Panic face: wide eyes, scream mouth, sliding sweat and alarm bursts. */
inline void kp_face_panic(Arduino_GFX *gfx, const EyeConfig &cfg, const KpPose &p) {
	for (int32_t cx : {183, 297}) {
		kp_circle(gfx, cfg, p, cx, 250, 29, KP_INK);
		kp_circle(gfx, cfg, p, cx, 250, 26, KP_WHITE);
		kp_circle(gfx, cfg, p, cx, 243, 6, KP_INK);
	}
	kp_arc(gfx, cfg, p, 183, 208, 24, 200, 340, 3, KP_INK);
	kp_arc(gfx, cfg, p, 297, 208, 24, 200, 340, 3, KP_INK);
	kp_ellipse(gfx, cfg, p, 240, 332, 26, 34, KP_INK);
	kp_ellipse(gfx, cfg, p, 240, 336, 19, 27, KP_MOUTH);
	kp_ellipse(gfx, cfg, p, 240, 348, 13, 8, KP_TONGUE);
	int32_t dy = int32_t(p.ms / 280 % 4) * 3;
	kp_drop(gfx, cfg, p, 148, 190 + dy, 6);
	kp_drop(gfx, cfg, p, 332, 190 + dy, 6);
	kp_drop(gfx, cfg, p, 104, 262 + dy, 5);
	kp_drop(gfx, cfg, p, 376, 262 + dy, 5);
	kp_arc(gfx, cfg, p, 118, 300, 16, -40, 50, 3, KP_INK);
	kp_arc(gfx, cfg, p, 362, 300, 16, 130, 220, 3, KP_INK);
	kp_star(gfx, cfg, p, 52, 58, 26, KP_YELLOW);
	kp_star(gfx, cfg, p, 428, 58, 26, KP_YELLOW);
	kp_text(gfx, cfg, p, "!", 52, 58, 3, KP_INK);
	kp_text(gfx, cfg, p, "!", 428, 58, 3, KP_INK);
}

/** @brief Pick the temper for this frame and apply its motion. */
inline KpPose kp_pose(const EyeConfig &cfg, uint32_t elapsed) {
	KpPose p; p.ms = elapsed;
	p.s = cfg.screenW < cfg.screenH ? cfg.screenW : cfg.screenH;
	p.ox = (cfg.screenW - p.s) / 2; p.oy = (cfg.screenH - p.s) / 2;
	uint32_t t = elapsed % 60000;
	if (elapsed < 2400) { p.temper = KP_BOOST; }
	else if (t < 34000) { p.temper = KP_IDLE; }
	else if (t < 44000) { p.temper = KP_COOL; }
	else if (t < 51000) { p.temper = KP_DETERMINED; }
	else if (t < 55000) { p.temper = KP_BOOST; }
	else if (t < 57000) { p.temper = KP_PANIC; }
	switch (p.temper) {
		case KP_IDLE: p.dy = int32_t(sinf(elapsed * 0.0016f) * 3); break;
		case KP_COOL: p.dy = int32_t(sinf(elapsed * 0.0011f) * 2); break;
		case KP_DETERMINED: p.dx = (elapsed / 40 % 2) ? 2 : -2; break;
		case KP_BOOST: p.dy = -int32_t(fabsf(sinf(elapsed * 0.011f)) * 7); break;
		case KP_PANIC: p.dx = (elapsed / 30 % 2) ? 2 : -2; p.dy = (elapsed / 45 % 2) ? 1 : -1; break;
	}
	if (p.temper == KP_IDLE || p.temper == KP_COOL) {
		p.blink = (elapsed % 3400 > 3250) ? 0.12f : 1.0f;
	}
	return p;
}
/** @brief kp_racer scene procedure: the whole character, redrawn every frame. */
inline bool scene(Arduino_GFX *gfx, const EyeConfig &cfg, const EyeLayout &layout, uint32_t elapsed, float a) {
	(void)layout;
	if (a <= 0.0f) { elapsed = 0; } /* Performance rest contract: amount 0 draws the rest frame. */
	KpPose p = kp_pose(cfg, elapsed);
	kp_background(gfx, cfg, p);
	kp_exhausts(gfx, cfg, p);
	kp_helmet(gfx, cfg, p);
	switch (p.temper) {
		case KP_IDLE: kp_face_idle(gfx, cfg, p); break;
		case KP_COOL: kp_face_cool(gfx, cfg, p); break;
		case KP_DETERMINED: kp_face_determined(gfx, cfg, p); break;
		case KP_BOOST: kp_face_boost(gfx, cfg, p); break;
		case KP_PANIC: kp_face_panic(gfx, cfg, p); break;
	}
	kp_plate(gfx, cfg, p);
	return true;
}
/** @brief Immutable KP Racer face; a full scene like the gauge face. */
inline constexpr FacePreset preset = [] {
	FacePreset p;
	p.name = "kp_racer";
	p.fullScene = true;
	p.scene = scene;
	p.performanceScene = scene; /* The same reel when the performance system asks. */
	p.bounds = face_backgrounds::full_bounds;
	return p;
}();
static_assert(face_preset_valid(preset), "Invalid KP Racer face parameters");
} }
