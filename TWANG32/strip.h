#ifndef STRIP_H
#define STRIP_H

#include <FastLED.h>
#include "config.h"

// LED strip types you can choose on the web page or over serial.
// The position in this list is the number that is saved, so only add new types
// at the end, and add the same number to strip_init().

#ifdef USE_NEOPIXEL
const char* const STRIP_NAMES[] = {
    "WS2812B / WS2813 / SK6812 (RGB)",
    "SK6812 RGBW (extra white LED)",
    "WS2811 (red and green swapped)",
    "WS2815 (12V)",
    "PL9823",
    "APA106",
    "TM1809 / TM1804 / TM1812",
    "UCS1903B",
    "SM16703",
    "GS1903"
};
#else
const char* const STRIP_NAMES[] = { "APA102" };
#endif

#define STRIP_TYPE_COUNT (sizeof(STRIP_NAMES) / sizeof(STRIP_NAMES[0]))
#define DEFAULT_STRIP_TYPE 0

// Call once at startup. A new strip type needs a restart
void strip_init(uint8_t type, CRGB* leds) {
#ifdef USE_NEOPIXEL
    switch (type) {
        case 1:  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, MAX_LEDS).setRgbw(RgbwDefault()); break;
        case 2:  FastLED.addLeds<WS2812B, DATA_PIN, RGB>(leds, MAX_LEDS); break;
        case 3:  FastLED.addLeds<WS2815, DATA_PIN, GRB>(leds, MAX_LEDS); break;
        case 4:  FastLED.addLeds<PL9823, DATA_PIN, RGB>(leds, MAX_LEDS); break;
        case 5:  FastLED.addLeds<APA106, DATA_PIN, RGB>(leds, MAX_LEDS); break;
        case 6:  FastLED.addLeds<TM1809, DATA_PIN, RGB>(leds, MAX_LEDS); break;
        case 7:  FastLED.addLeds<UCS1903B, DATA_PIN, RGB>(leds, MAX_LEDS); break;
        case 8:  FastLED.addLeds<SM16703, DATA_PIN, RGB>(leds, MAX_LEDS); break;
        case 9:  FastLED.addLeds<GS1903, DATA_PIN, RGB>(leds, MAX_LEDS); break;
        default: FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, MAX_LEDS); break;
    }
#else
    FastLED.addLeds<LED_TYPE, DATA_PIN, CLOCK_PIN, LED_COLOR_ORDER>(leds, MAX_LEDS);
#endif
    Serial.print("\r\nLED strip type: ");
    Serial.println(STRIP_NAMES[type]);
}

#endif
