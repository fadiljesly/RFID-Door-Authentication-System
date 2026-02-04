#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
#define SERVO_PIN 3

Servo servo;
LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 rfid(SS_PIN, RST_PIN);

bool lockState = true;

// Authorized RFID UIDs
String allowedUIDs[] = {
  "80 F8 34 52",
  "E3 35 7B 35",
  "25 BA 8A AB"
};

int totalCards = sizeof(allowedUIDs) / sizeof(allowedUIDs[0]);

void setup() {
  Serial.begin(9600);

  servo.attach(SERVO_PIN);
  servo.write(30);        // Locked position

  lcd.init();
  lcd.backlight();

  SPI.begin();
  rfid.PCD_Init();

  lcd.setCursor(0, 0);
  lcd.print("RFID Door Lock");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {

  lcd.setCursor(4, 0);
  lcd.print("Welcome!");
  lcd.setCursor(1, 1);
  lcd.print("Put your card");

  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scanning...");

  String cardUID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      cardUID += "0";
    }
    cardUID += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) cardUID += " ";
  }

  cardUID.toUpperCase();

  Serial.print("Card UID: ");
  Serial.println(cardUID);

  bool accessGranted = false;
  for (int i = 0; i < totalCards; i++) {
    if (cardUID == allowedUIDs[i]) {
      accessGranted = true;
      break;
    }
  }

  lcd.clear();

  if (accessGranted) {
    if (lockState) {
      servo.write(160);   // Unlock
      lcd.print("Access Granted");
      lcd.setCursor(0, 1);
      lcd.print("Door Opened");
      lockState = false;
    } else {
      servo.write(30);    // Lock
      lcd.print("Door Locked");
      lockState = true;
    }
  } else {
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Wrong Card");
  }

  delay(2000);
  lcd.clear();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}