#include <LiquidCrystal.h>
#include <Thermistor.h>
#include <NTC_Thermistor.h>
#include <IRremote.hpp>


// LCD Shield
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

// Pinos
#define BUTTONS_PIN A0      
#define PIN_LANTERNA 10 // led do display padrão
#define rele1 A2
#define rele2 A3
#define IR_RECEIVE_PIN A4
#define PINO_TERMISTOR A5

// Termometro
#define RESISTOR 10000        // resistor de referência (10k)
#define TERMISTOR_NOMINAL 10000 // valor nominal do termistor (10k a 25 °C)
#define TEMPERATURA_NOMINAL 25  // temperatura nominal (25 °C)
#define B_COEFICIENTE 3950      // coeficiente Beta do termistor

// cria o objeto para ler o termistor
NTC_Thermistor temp(PINO_TERMISTOR, RESISTOR, TERMISTOR_NOMINAL, TEMPERATURA_NOMINAL, B_COEFICIENTE);

// Relógio simples
int hora = 0;
int minuto = 0;
unsigned long ultimoMillis = 0;

bool lanternaLigada = true;
bool rele1Ligado = false;
bool rele2Ligado = false;


// ================= SETUP ======================
void setup() {
  lcd.begin(16, 2);
  pinMode(PIN_LANTERNA, OUTPUT);
  pinMode(rele1, OUTPUT);
  pinMode(rele2, OUTPUT);

  digitalWrite(rele1, HIGH);
  digitalWrite(rele2, HIGH);
  digitalWrite(PIN_LANTERNA, HIGH);
  IrReceiver.begin(IR_RECEIVE_PIN); // Start the receiver
}

// ================= LOOP =======================
void loop() {
  // --- Atualiza relógio ---
  if (millis() - ultimoMillis >= 60000) {
    ultimoMillis = millis();
    minuto++;
    if (minuto >= 60) {
      minuto = 0;
      hora = (hora + 1) % 24;
    }
  }

  // --- Atualiza LCD ---
  mostrarLCD();
  
  // --- Leitura botões ---
  int botao = lerBotao();
  if (botao == 4 && lanternaLigada == false) { // SELECT
    lanternaLigada = true;
    digitalWrite(PIN_LANTERNA, HIGH);
    delay(300);
  } else if (botao == 4 && lanternaLigada == true) { // SELECT
    lanternaLigada = false;
    digitalWrite(PIN_LANTERNA, LOW);
    delay(300);
  } 
  
  else if (botao == 1) { // Cima
    hora++;
    if (hora > 23) hora = 0;              
    delay(300);
  } else if (botao == 2) { // Baixo
    hora--;
    if (hora < 0) hora = 23;              
    delay(300);
  } else if (botao == 3) { // Esquerda
    minuto--;
    if (minuto < 0) minuto = 59;          
    delay(300);
  } else if (botao == 0) { // Direita
    minuto++;
    if (minuto > 59) minuto = 0;          
    delay(300);    
  }

  controle_remoto();
}

// ================= CONTROLE REMOTO ====================
void controle_remoto() {
  if (IrReceiver.decode()) {
      unsigned long code = IrReceiver.decodedIRData.decodedRawData;

      switch (code) {
        case 0xE31CFF00: // Botão OK
          if (lanternaLigada == false) {
            lanternaLigada = true;
            digitalWrite(PIN_LANTERNA, HIGH);
            delay(300);
          } else {
            lanternaLigada = false;
            digitalWrite(PIN_LANTERNA, LOW);
            delay(300);
          }
        break;

        case 0xE718FF00: // Cima
          hora++;
          if (hora > 23) hora = 0;       
          delay(300);
        break;

        case 0xAD52FF00: // Baixo
          hora--;
          if (hora < 0) hora = 23;
          delay(300);
        break;

        case 0xA55AFF00: // Direita
          minuto++;
          if (minuto > 59) minuto = 0;
          delay(300);
        break;

        case 0xF708FF00: // Esquerda
          minuto--;
          if (minuto < 0) minuto = 59;
          delay(300);
        break;

        case 0xBA45FF00: // Botao 1
          if (rele1Ligado == false) {
            rele1Ligado = true;
            digitalWrite(rele1, LOW);
            delay(300);
          } else {
            rele1Ligado = false;
            digitalWrite(rele1, HIGH);
            delay(300);
          }
        break;

        case 0xB946FF00: // Botão 2
          if (rele2Ligado == false) {
            rele2Ligado = true;
            digitalWrite(rele2, LOW);
            delay(300);
          } else {
            rele2Ligado = false;
            digitalWrite(rele2, HIGH);
            delay(300);
          }
        break;

        default:
        break;
      }

    IrReceiver.resume(); // Pronto para o próximo sinal
  }
}

// ================= FUNÇÕES ====================

// Atualiza LCD com status
void mostrarLCD() {
  lcd.setCursor(0, 0);
  if (hora < 10) lcd.print("0");
  lcd.print(hora);
  lcd.print(":");
  if (minuto < 10) lcd.print("0");
  lcd.print(minuto);
  lcd.print(" ");
  lcd.print("Relogino");
  lcd.setCursor(0, 1);
  int celsius = temp.readCelsius();
  lcd.print("Temp: ");
  if (celsius < 10) lcd.print("0");
  lcd.print(celsius);
  lcd.print(" .C     ");
}

// Identifica botão
int lerBotao() {
  int leitura = analogRead(BUTTONS_PIN);
  if (leitura > 1000) return -1;
  if (leitura < 100) return 0;   // Direita
  if (leitura < 200) return 1;   // Cima
  if (leitura < 400) return 2;   // Baixo
  if (leitura < 600) return 3;   // Esquerda
  if (leitura < 800) return 4;   // Select
  return -1;
}
