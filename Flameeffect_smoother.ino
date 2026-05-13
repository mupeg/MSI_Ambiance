
/*
    Name:       SignBoardPWLF2025.ino
    Created:	1/31/2025 12:42:08 AM
    Author:     SHLABS\MSI
    library versions: 
*/

#include <FastLED.h>

//settings
#define NUM_LEDS          45
#define LED_PIN           D1
#define LED_TYPE          WS2812B
#define COLOR_ORDER       GRB
#define BRIGHTNESS        255
#define BRIGHTNESS_SCALE  150
#define COLOR_SCALE       30
#define TIME_SCALE        7

//global variables
CRGB leds[NUM_LEDS];

//Test palettes
// Define a gradient palette that goes from dark red to red to orange to yellow to bright yellow
DEFINE_GRADIENT_PALETTE(redToBrightYellow_gp)
{
    0,   64,  0,   0,     // At position 0: Dark Red (low intensity red)
	128,  255, 0,   0,     // At position 64: Full Red
	255, 255, 128, 0,     // At position 128: Orange (mix of red and green)
	//255, 255, 255, 0,     // At position 192: Yellow
	//255, 255, 255, 128    // At position 255: Bright Yellow (a bit of extra green/blue for extra �pop�)
};

CRGBPalette16 hotColors = CRGBPalette16
(
    CRGB::Red, CRGB::Maroon, CRGB::DarkRed, CRGB::Maroon,
    CRGB::DarkRed, CRGB::Maroon, CRGB::DarkRed, CRGB::DarkRed,
    CRGB::DarkRed, CRGB::DarkRed, CRGB::OrangeRed, CRGB::Orange,
    CRGB::Yellow, CRGB::Orange, CRGB::Red, CRGB::DarkRed
);

void setup()
{
	FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
    FastLED.setBrightness(BRIGHTNESS);
}

// Add the main program code into the continuous loop() function
void loop()
{
    static uint8_t hue = 0; // Start hue at 0
    for (int i = 0; i < NUM_LEDS; i++) {
      
        const uint8_t brightness = BRIGHTNESS; //inoise8(i * BRIGHTNESS_SCALE, millis() / (.5 * TIME_SCALE));

        const uint8_t index = static_cast<uint8_t>(map(inoise8(i * COLOR_SCALE, millis() / TIME_SCALE), 0, 255, 0, 255)); //map to get more full scale values
        leds[i] = ColorFromPalette(static_cast<CRGBPalette16>(redToBrightYellow_gp), index, brightness, LINEARBLEND); //removed tag 'noblend', sub 'LINEARBLEND
    }
    FastLED.show();
    hue++; // Increment hue for next frame
    delay(10); // Add delay for smooth transition
}
