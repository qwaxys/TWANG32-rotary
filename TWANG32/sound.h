#ifndef SOUND_H
#define SOUND_H

#include "esp32-hal-timer.h"
#include "soc/rtc_io_reg.h"

#define ESP32_F_CPU              80000000
#define AUDIO_INTERRUPT_PRESCALER      80
#define SOUND_TIMER_NO 0
#define MIN_FREQ 20
#define MAX_FREQ 16000

hw_timer_t *sndTimer = NULL;

volatile bool sound_on = false;
volatile bool sound_wave_high = true;
volatile uint8_t sound_volume = 0;

static int dac_pin;

void sound_init(int pin);
bool sound(uint16_t freq, uint8_t volume);
void soundOff();
void sound_pause();
void sound_resume();

static void IRAM_ATTR dac_write_iram(uint8_t value) {
    if (dac_pin == 25)
        REG_SET_FIELD(RTC_IO_PAD_DAC1_REG, RTC_IO_PDAC1_DAC, value);
    else
        REG_SET_FIELD(RTC_IO_PAD_DAC2_REG, RTC_IO_PDAC2_DAC, value);
}

void IRAM_ATTR onSoundTimer() {
    if (sound_on) {
        dac_write_iram(sound_wave_high ? sound_volume : 0);
        sound_wave_high = !sound_wave_high;
    } else {
        dac_write_iram(0);
    }
}

void sound_init(int pin) {
    dac_pin = pin;
    sound_on = false;
    sound_volume = 0;

    dacWrite(dac_pin, 0);

    sndTimer = timerBegin(SOUND_TIMER_NO, AUDIO_INTERRUPT_PRESCALER, true);
    timerAttachInterrupt(sndTimer, &onSoundTimer, true);
    timerAlarmWrite(sndTimer, ESP32_F_CPU / AUDIO_INTERRUPT_PRESCALER / MIN_FREQ, true);
    timerAlarmEnable(sndTimer);
}

void sound_pause() {
    if (sndTimer != NULL)
        timerStop(sndTimer);
}

void sound_resume() {
    if (sndTimer != NULL)
        timerStart(sndTimer);
}

bool sound(uint16_t freq, uint8_t volume) {
    if (volume == 0) {
        soundOff();
        return false;
    }
    if (freq < MIN_FREQ || freq > MAX_FREQ) {
        return false;
    }
    sound_on = true;
    sound_volume = volume;
    timerAlarmWrite(sndTimer, ESP32_F_CPU / AUDIO_INTERRUPT_PRESCALER / (freq * 2), true);
    return true;
}

void soundOff() {
    sound_on = false;
    sound_volume = 0;
    timerAlarmWrite(sndTimer, ESP32_F_CPU / AUDIO_INTERRUPT_PRESCALER / MIN_FREQ, true);
}

#endif
