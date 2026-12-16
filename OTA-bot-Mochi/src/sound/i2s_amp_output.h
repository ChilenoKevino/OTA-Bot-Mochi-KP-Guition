/**
 * @file i2s_amp_output.h
 * @brief Lazy, playback-only codec-less I2S amplifier backend (Guition NS4168).
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include <stdint.h>
#include "pcm_sequence.h"
/** @brief Start the I2S channel and PCM worker, initially silent. @return Success. */
bool i2s_amp_begin();
/** @brief Publish one bounded tone without waiting for DMA. @param hz Hertz, or zero. @param percent Amplitude 0..30. @return Success. */
bool i2s_amp_write(uint16_t hz, uint8_t percent);
/** @brief Copy one complete cue for sample-clocked playback, without main-loop refresh. @param notes Notes. @param count Count, at most five. @param percent Amplitude. @param sd_cue Optional cue/reaction-family SD file ID; 255 uses built-in notes. @return Accepted. */
bool i2s_amp_play(const SoundNote *notes, uint8_t count, uint8_t percent, uint8_t sd_cue = 255);
/** @brief Include queued notes and the bounded DMA drain in playback state. @return Busy. */
bool i2s_amp_playing();
/** @brief Mute output immediately; retain the lazy worker for reuse. */
void i2s_amp_end();
/** @brief Read the PCM worker's latched transport failure. @return Healthy. */
bool i2s_amp_healthy();
