#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <NintendoExtensionCtrl.h>

// Pinnen van de Adafruit 2.8" TFT shield
#define TFT_DC 9
#define TFT_CS 10

// Indeling van het scherm (240 x 320, staand)
#define VAK_X      20     // linkerbovenhoek van het joystick-vak
#define VAK_Y      20
#define VAK_GROOTTE 200   // breedte en hoogte van het vak
#define STIP_R     8      // straal van de joystick-stip

#define KNOP_Y     280    // middelpunt van de knoppen
#define KNOP_C_X   70
#define KNOP_Z_X   170
#define KNOP_R     25

#define UPDATE_TIJD 30    // ms tussen twee metingen

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC);
Nunchuk nunchuk;

// Vorige waarden, zodat we alleen tekenen wat veranderd is (minder flikkeren)
int oudeStipX = -1;
int oudeStipY = -1;
int oudeC = -1;
int oudeZ = -1;

unsigned long vorigeTijd = 0;

// Teken het hulpkruis in het midden van het vak
void tekenKruis()
{
  int midden = VAK_GROOTTE / 2;
  tft.drawFastHLine(VAK_X, VAK_Y + midden, VAK_GROOTTE, ILI9341_DARKGREY);
  tft.drawFastVLine(VAK_X + midden, VAK_Y, VAK_GROOTTE, ILI9341_DARKGREY);
}

// Teken alles wat niet verandert (één keer bij het opstarten)
void tekenAchtergrond()
{
  tft.fillScreen(ILI9341_BLACK);

  tft.drawRect(VAK_X - 1, VAK_Y - 1, VAK_GROOTTE + 2, VAK_GROOTTE + 2, ILI9341_WHITE);
  tekenKruis();

  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(KNOP_C_X - 6, KNOP_Y - KNOP_R - 22);
  tft.print("C");
  tft.setCursor(KNOP_Z_X - 6, KNOP_Y - KNOP_R - 22);
  tft.print("Z");
}

// Verplaats de stip naar de nieuwe joystickpositie
void tekenJoystick(int joyX, int joyY)
{
  // 0..255 omrekenen naar een positie binnen het vak
  int stipX = VAK_X + STIP_R + (long)joyX * (VAK_GROOTTE - 2 * STIP_R) / 255;
  int stipY = VAK_Y + STIP_R + (long)(255 - joyY) * (VAK_GROOTTE - 2 * STIP_R) / 255; // omhoog = hoger op het scherm

  if (stipX == oudeStipX && stipY == oudeStipY)
  {
    return; // niets veranderd
  }

  // Oude stip wissen en kruis herstellen
  if (oudeStipX != -1)
  {
    tft.fillCircle(oudeStipX, oudeStipY, STIP_R, ILI9341_BLACK);
    tekenKruis();
  }

  tft.fillCircle(stipX, stipY, STIP_R, ILI9341_RED);
  oudeStipX = stipX;
  oudeStipY = stipY;

  // Getallen onder het vak (tekst met achtergrondkleur overschrijft de oude waarde)
  tft.setTextSize(1);
  tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);
  tft.setCursor(VAK_X, VAK_Y + VAK_GROOTTE + 6);
  tft.print("X: ");
  tft.print(joyX);
  tft.print("   Y: ");
  tft.print(joyY);
  tft.print("   ");
}

// Teken één knop: gevuld als hij is ingedrukt, alleen een rand als hij los is
void tekenKnop(int x, boolean ingedrukt, uint16_t kleur)
{
  if (ingedrukt)
  {
    tft.fillCircle(x, KNOP_Y, KNOP_R, kleur);
  }
  else
  {
    tft.fillCircle(x, KNOP_Y, KNOP_R, ILI9341_BLACK);
    tft.drawCircle(x, KNOP_Y, KNOP_R, kleur);
  }
}

void tekenKnoppen(boolean c, boolean z)
{
  if (c != oudeC)
  {
    tekenKnop(KNOP_C_X, c, ILI9341_GREEN);
    oudeC = c;
  }
  if (z != oudeZ)
  {
    tekenKnop(KNOP_Z_X, z, ILI9341_BLUE);
    oudeZ = z;
  }
}

void setup()
{
  Serial.begin(115200);

  tft.begin();
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(10, 150);
  tft.print("Nunchuk zoeken...");

  nunchuk.begin();
  while (!nunchuk.connect())
  {
    Serial.println("Nunchuk niet gevonden, controleer de bedrading...");
    delay(1000);
  }
  Serial.println("Nunchuk verbonden!");

  tekenAchtergrond();
}

int main()
{
  init();
  setup();

  for (;;)
  {
    if (millis() - vorigeTijd >= UPDATE_TIJD)
    {
      vorigeTijd = millis();

      if (nunchuk.update())
      {
        tekenJoystick(nunchuk.joyX(), nunchuk.joyY());
        tekenKnoppen(nunchuk.buttonC(), nunchuk.buttonZ());
      }
      else
      {
        Serial.println("Uitlezen mislukt, opnieuw verbinden...");
        nunchuk.connect();
      }
    }
  }

  return 0;
}
