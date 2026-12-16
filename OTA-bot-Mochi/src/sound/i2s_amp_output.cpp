/**
 * @file i2s_amp_output.cpp
 * @brief Bounded, playback-only I2S worker for codec-less amplifiers (Guition NS4168).
 * The NS4168 needs no register setup and no master clock: it locks to BCLK, and
 * its CTRL pin is strapped high on the board (R24), so this backend is the
 * ES8311 worker minus codec initialisation and amplifier GPIO. Dormant on the
 * Guition until a speaker is fitted to the Speak socket; the board's audio
 * jumpers (R21/R22/R23) decide whether the signals reach the amplifier at all.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "../../pin_config.h"
#if MOCHI_HAS_I2S_AMP
#include "i2s_amp_output.h"
#include "pcm_tone.h"
#include "sd_audio.h"
#include <Arduino.h>
#include <atomic>
#include <driver/i2s_std.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

namespace {
i2s_chan_handle_t channel = nullptr;
bool initialized = false;
struct AudioCommand {
	SoundNote notes[5] = {};
	uint8_t count = 0, level = 0, sd_cue = 255;
	uint32_t revision = 0, updated = 0;
	bool sequence = false;
};
StaticSemaphore_t command_storage;
SemaphoreHandle_t command_lock = nullptr;
AudioCommand command;
std::atomic<bool> transport_failed{false}, playing{false};

/** @brief Publish under the same lock used by the worker's state updates. @param next Copied command. */
void publish(AudioCommand next) {
	xSemaphoreTake(command_lock, portMAX_DELAY);
	next.revision = command.revision + 1;
	command = next;
	playing.store(next.sequence);
	xSemaphoreGive(command_lock);
}

/** @brief Generate bounded tone/SD PCM and leave five silent blocks for the four DMA descriptors to drain. @param out Stereo block. @param next Coherent command. @return Output active. */
bool render_block(int16_t *out, const AudioCommand &next) {
	static PcmSequence sequence;
	static PcmTone oscillator;
	static SdAudio sd;
	static bool sd_selected = false;
	static uint32_t revision = 0;
	static uint8_t drain = 0;
	if (revision != next.revision) {
		revision = next.revision; drain = 0;
		sd_selected = false;
		if (next.sequence && next.sd_cue != 255) { sd_selected = sd.start(next.sd_cue); }
		else { sd.release(); }
		sequence.start(next.notes, next.sequence ? next.count : 0, next.level);
	}
	bool audible = next.sequence ? (sd_selected ? sd.playing() : sequence.playing()) :
		(next.notes[0].hz && next.level && uint32_t(millis() - next.updated) <= 100);
	if (sd_selected) { sd.render(out, 80, next.level); }
	else if (next.sequence) { sequence.render(out, 80); }
	else { oscillator.render(out, 80, audible ? next.notes[0].hz : 0, next.level); }
	bool enabled = audible || drain;
	if (audible) { drain = 5; }
	else if (drain) { --drain; }
	return enabled;
}

/** @brief Own PCM/DMA; never access preferences here. @param unused Unused. */
void audio_task(void *) {
	int16_t samples[160];
	for (;;) {
		if (transport_failed.load()) { vTaskDelay(pdMS_TO_TICKS(10)); continue; }
		xSemaphoreTake(command_lock, portMAX_DELAY);
		AudioCommand next = command;
		xSemaphoreGive(command_lock);
		bool enabled = render_block(samples, next);
		xSemaphoreTake(command_lock, portMAX_DELAY);
		if (command.revision == next.revision) {
			playing.store(next.sequence && enabled);
		}
		xSemaphoreGive(command_lock);
		size_t written = 0;
		esp_err_t error = i2s_channel_write(channel, samples, sizeof(samples), &written, 20);
		if (error != ESP_OK || written != sizeof(samples)) {
			transport_failed.store(true); playing.store(false);
		}
	}
}

/** @brief Create the TX-only standard channel; the amplifier derives its clocks from BCLK. @return Success. */
bool start_i2s() {
	i2s_chan_config_t config = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
	config.dma_desc_num = 4;
	config.dma_frame_num = 80;
	config.auto_clear = true;
	if (i2s_new_channel(&config, &channel, nullptr) != ESP_OK) { return false; }
	i2s_std_config_t standard = {};
	standard.clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(16000);
	standard.slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
	standard.gpio_cfg.mclk = I2S_GPIO_UNUSED;
	standard.gpio_cfg.bclk = gpio_num_t(I2S_BCK_IO);
	standard.gpio_cfg.ws = gpio_num_t(I2S_WS_IO);
	standard.gpio_cfg.dout = gpio_num_t(I2S_DO_IO);
	standard.gpio_cfg.din = I2S_GPIO_UNUSED;
	return i2s_channel_init_std_mode(channel, &standard) == ESP_OK &&
		i2s_channel_enable(channel) == ESP_OK;
}

/** @brief Release a partially initialized channel before any worker owns it. */
void cleanup() {
	if (!channel) { return; }
	// Disabling a not-yet-enabled channel is harmless during partial-init cleanup.
	i2s_channel_disable(channel);
	i2s_del_channel(channel);
	channel = nullptr;
}
}

bool i2s_amp_begin() {
	if (initialized) { transport_failed.store(false); return true; }
	if (!command_lock) { command_lock = xSemaphoreCreateMutexStatic(&command_storage); }
	if (!command_lock) { return false; }
	if (!start_i2s()) {
		cleanup();
		Serial.println("I2S amplifier initialization failed; output muted");
		return false;
	}
	if (xTaskCreate(audio_task, "mochi-audio", 6144, nullptr, 2, nullptr) != pdPASS) {
		cleanup();
		Serial.println("I2S amplifier PCM task allocation failed; output muted");
		return false;
	}
	initialized = true;
	Serial.println("I2S amplifier ready: playback, 16000 Hz");
	return true;
}

bool i2s_amp_write(uint16_t hz, uint8_t percent) {
	if (!initialized || transport_failed.load() || percent > 30 ||
		(hz && (hz < 300 || hz > 4000))) { return false; }
	AudioCommand next;
	next.notes[0] = {hz, 0};
	next.level = hz ? percent : 0;
	next.updated = millis();
	publish(next);
	return true;
}

bool i2s_amp_play(const SoundNote *notes, uint8_t count, uint8_t percent, uint8_t sd_cue) {
	if (!initialized || transport_failed.load() || !PcmSequence::valid(notes, count, percent)) { return false; }
	AudioCommand next;
	for (uint8_t i = 0; i < count; ++i) { next.notes[i] = notes[i]; }
	next.count = count; next.level = percent; next.sequence = true; next.sd_cue = sd_cue;
	publish(next);
	return true;
}

void i2s_amp_end() {
	if (initialized && command_lock) { publish(AudioCommand{}); }
}

bool i2s_amp_playing() { return playing.load(); }
bool i2s_amp_healthy() { return !transport_failed.load(); }
#endif
