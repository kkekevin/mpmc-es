#include <TM1637Display.h>
#include <EEPROM.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Define the pins for CLK and DIO
#define CLK_PIN 2
#define DIO_PIN 3
#define K_VIn A0
#define K_IIn A1
#define tempIn A2
#define rpmIn A3
#define ledAlarm 12
//#define fluxIn A4
//#define buzzer 12
#define OLED_RESET 4                                  // OLED library likes to see this but it isn't used here with I2C
#define OLED_ADDR 0x3C                                // OLED I2C address
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Create a display object
TM1637Display display1 = TM1637Display(CLK_PIN, DIO_PIN);
TM1637Display display2 = TM1637Display(4, 5);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// GND - GND
// VCC - 5V
// SDA - ANALOG Pin A4
// SCL - ANALOG pin A5

volatile unsigned long pulsos = 0;
float temp = 0;
//float flux = 0;
float rpm = 0;
int relays[2] = {8, 10};
int relayPressed = 1, optPressed = 1;

int modo = 0; 
unsigned long tempo_mig = 0;
char buffer[50];
byte idx = 0;
float K_V = 1.0;
float K_I = 1.0;
float I_ZERO = 0;

// ================= INTERRUPÇÃO =================
void contarPulso() {
  pulsos++;
}

// ================= EEPROM =================
void salvar() {
  EEPROM.put(0, K_V);
  EEPROM.put(10, K_I);
  EEPROM.put(20, I_ZERO);
}

void carregar() {
  EEPROM.get(0, K_V);
  EEPROM.get(10, K_I);
  EEPROM.get(20, I_ZERO);

 
  if (isnan(K_V) || K_V != 1) {
    K_V = 1.0;
    EEPROM.put(0, K_V); // Grava o valor padrão para corrigir a memória
  }
  
  if (isnan(K_I) || K_I != 1) {
    K_I = 1.0;
    EEPROM.put(10, K_I);
  }

  if (isnan(I_ZERO) || I_ZERO != 0.0) {
    I_ZERO = 0.0;
    EEPROM.put(20, I_ZERO);
  }
}

// ================= PROCESSA COMANDO =================
void processarComando(char *cmd) {
  // RELÉS
  for (int i = 1; i <= 5; i++) {
    char on[15], off[15];
    sprintf(on, "CMD:RELE%d:ON", i);
    sprintf(off, "CMD:RELE%d:OFF", i);
    if (strcmp(cmd, on) == 0) digitalWrite(relays[i-1], HIGH);
    if (strcmp(cmd, off) == 0) digitalWrite(relays[i-1], LOW);
  }

  // MODOS
  if (strcmp(cmd, "CMD:MODO:MANUAL") == 0) { 
    modo = 0; 
    for(int i=0; i<5; i++) digitalWrite(relays[i], LOW);
    Serial.println("STATUS:MANUAL"); 
  }
  if (strcmp(cmd, "CMD:MODO:SMAW") == 0) { modo = 1; Serial.println("STATUS:SMAW"); }
  if (strcmp(cmd, "CMD:MODO:MIG") == 0) { modo = 2; tempo_mig = millis(); Serial.println("STATUS:MIG"); }

  // CALIBRAÇÃO (Recebe o fator calculado pelo Python)
  if (strncmp(cmd, "CMD:CAL:IZERO:", 14) == 0) { I_ZERO = atof(cmd + 14); salvar(); }
  if (strncmp(cmd, "CMD:CAL:KI:", 11) == 0) { K_I = atof(cmd + 11); salvar(); }
  if (strncmp(cmd, "CMD:CAL:KV:", 11) == 0) { K_V = atof(cmd + 11); salvar(); }
}

void setup() {
  display1.setBrightness(0x0f); // Set maximum brightness (0x00 to 0x0f)
  display2.setBrightness(0x0f);
  Serial.begin(9600);

  if(!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
  
  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  // turn all relay off
  for (int i = 0; i < 2; i++) {
    pinMode(relays[i], OUTPUT);
    digitalWrite(relays[i], LOW);
  }

  pinMode(9, INPUT);
  pinMode(11, INPUT);

  carregar();
  Serial.println("STATUS:ONLINE");
}

void loop() {
  // SERIAL
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      buffer[idx] = '\0';
      processarComando(buffer);
      idx = 0;
    } else if (idx < sizeof(buffer) - 1) buffer[idx++] = c;
  }

  // LÓGICA MIG
  // if (modo == 2) {
  //   unsigned long t = millis() - tempo_mig;
  //   if (t < 2000) digitalWrite(relays[2], HIGH);
  //   else if (t < 8000) { digitalWrite(relays[0], HIGH); digitalWrite(relays[1], HIGH); digitalWrite(relays[3], HIGH); }
  //   else { for(int i=0; i<5; i++) digitalWrite(relays[i], LOW); modo = 0; }
  // }

  //display.setCursor(0, 0);
  //display.println("Version 1.0");
  //display.println("IHM");
  //digitalWrite(buzzer, HIGH);
  
  // read all parameters
  K_V = analogRead(K_VIn);
  K_V = (K_V / 1023.0) * 5.0;
  K_I = analogRead(K_IIn);
  K_I = (K_I / 1023.0) * 5.0;
  temp = analogRead(tempIn);
  //temp = (temp / 1023.0) * 5.0;
  rpm = analogRead(rpmIn);
  //rpm = (rpm / 1023.0) * 5.0;

  // display.setCursor(0, 24);
  // display.print(K_V);
  // display.print(" V ");
  // display.print(K_I);
  // display.println(" A ");
  // display.print(K_V);
  // display.print(" Vrms ");
  // display.print(K_I);
  // display.println(" Arms ");
  // display.print(K_V * sqrt(2));
  // display.print(" Vpeak ");
  // display.print(K_I * sqrt(2));
  // display.println(" Apeak ");
  // display.print(temp);
  // display.print(" C ");
  // display.print(rpm);
  // display.display();

  // Display numbers 0000 to 9999
  display1.showNumberDec(K_V * 100); // Display a decimal number
  display2.showNumberDec(K_I * 100);
  //display.clearDisplay();

  // Button's control
  if (digitalRead(9) == HIGH) {
    if (relayPressed) {
      digitalWrite(relays[0], HIGH);
      relayPressed = 0;
    } else {
      digitalWrite(relays[0], LOW);
      relayPressed++;
    }
  } else if (digitalRead(11) == HIGH) {
    if (optPressed) {
      digitalWrite(relays[1], HIGH);
      optPressed = 0;
    } else {
      digitalWrite(relays[1], LOW);
      optPressed++;
    }

  }
  // } else if (digitalRead(13) == HIGH) {
  //   if (ledPressed) {
  //     digitalWrite(12, HIGH);
  //     ledPressed = 0;
  //   } else {
  //     digitalWrite(12, LOW);
  //     ledPressed = 0;
  //   }
  
  // temp checker
  if (temp > 500) {
    if (rpm > 1000 || (digitalRead(relays[0]) == HIGH || digitalRead(relays[1]) == HIGH))
      digitalWrite(ledAlarm, LOW);
    else
      digitalWrite(ledAlarm, HIGH);
  } else {
    digitalWrite(ledAlarm, LOW);
  }
  delay(1000);

  // data transfer
  static unsigned long tempoEnvio = 0;
  if (millis() - tempoEnvio >= 200) {
    tempoEnvio = millis();
    
    int rV = analogRead(K_VIn);
    int rI = analogRead(K_IIn);

    // Para calibrar com os valores do video
    float ajusteV = 11;
    float ajusteVazao = 10;
    float tensaoI = (float)rI * (5.0 / 1023.0);
    float I = ((tensaoI - 2.5) / 0.100) ; 
    
    // Aplica o K_I apenas se ele for válido
    if (K_I > 0) I = I * K_I;

    float V = ajusteV*(((float)rV * (5.0 / 1023.0))*K_V);

    Serial.print("V:"); Serial.print(V, 2);
    Serial.print(",I:"); Serial.print(I, 2); // Verifique este valor no Serial Monitor
    Serial.print(",T:"); Serial.print(analogRead(tempIn), 1);
    Serial.print(",RPM:"); Serial.println(rpm, 1);
    //Serial.print(",VAZ:"); Serial.print(analogRead(K_VInAZ)*ajusteVazao* (5.0 / 1023.0));
    //Serial.print(",RV:"); Serial.print(rV);
    //Serial.print(",RI:"); Serial.println(rI);
  }
}
