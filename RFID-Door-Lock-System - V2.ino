//            RC522    Arduino
//             SDA      D10
//             SCK      D13
//             MOSI     D11
//             MISO     D12
//             IRQ      
//             GND      GND
//             RST      D7
//             3.3V     3.3V
#include <SPI.h>
#include <MFRC522.h>
#include <EEPROM.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define RST     7
#define SS      10
#define MAX_CARDS 10

MFRC522 mfrc522(SS, RST);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change to 0x3F if screen doesn't respond

struct Card {  byte uid[4];  char name[20]; };

Card allowedCards[MAX_CARDS] = {
  {{0xDD, 0x93, 0x04, 0x32}, "MAJDI"},
  {{0x65, 0x39, 0xAE, 0xAC}, "Ali"}
};

void setup() 
{
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("RFID Ready");
  Serial.println("Place the card near the reader...");

  pinMode(8, OUTPUT); // Buzzer or relay
  pinMode(5, OUTPUT); // Blue LED (Allowed)
  pinMode(6, OUTPUT); // Red LED (Denied)
  pinMode(4, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.print("Scan your card");
}

void loop()
{
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  Serial.print("UID : ");
  for (byte i = 0; i < mfrc522.uid.size; i++) 
  {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();

  bool isAllowed = false;
  String cardName = "";

  for (int i = 0; i < MAX_CARDS; i++) 
  {
    if (memcmp(mfrc522.uid.uidByte, allowedCards[i].uid, 4) == 0) 
    {
      isAllowed = true;
      cardName = allowedCards[i].name;
      break;
    }
  }

  if (isAllowed) 
  {
    Serial.print("Welcome "); Serial.println(cardName);
    Serial.println("Entry is allowed!");

    digitalWrite(8, HIGH);
    digitalWrite(5, HIGH); // Blue ON
    digitalWrite(6, LOW);  // Red OFF

    lcd.clear();
    lcd.print("Welcome ");
    lcd.print(cardName);

    delay(2000);
    digitalWrite(8, LOW);
    digitalWrite(5, LOW); // Blue OFF
  } 
  else 
  {
    Serial.println("This card is not allowed!");
    digitalWrite(8, LOW);
    digitalWrite(6, HIGH); // Red ON
    digitalWrite(5, LOW);  // Blue OFF
    tone(4, 1000, 500);

    lcd.clear();
    lcd.print("Wrong ID");
    lcd.setCursor(0, 1);
    lcd.print("Access Denied");
  }

  delay(2000);
  lcd.clear();
  lcd.print("Scan your card");

  digitalWrite(6, LOW); // Ensure red LED off after delay
}