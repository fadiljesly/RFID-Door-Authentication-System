#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 9
#define SS_PIN  10

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  SPI.begin();
  mfrc522.PCD_Init();
  delay(4);

  mfrc522.PCD_DumpVersionToSerial();

  lcd.setCursor(2, 0);
  lcd.print("Put your card");
}

void loop() {

  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scanned UID:");

  Serial.print("Scanned UID: ");

  lcd.setCursor(0, 1);

  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) {
      Serial.print("0");
      lcd.print("0");
    }

    Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(" ");

    lcd.print(mfrc522.uid.uidByte[i], HEX);
    lcd.print(" ");
  }

  Serial.println();
  delay(2000);
  lcd.clear();

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}