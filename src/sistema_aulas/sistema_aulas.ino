/**
 * @file    sistema_aulas.ino
 * @author  Sebastian Garcia Aguilera,
 *          Maria Victoria Marquez Santistevan,
 *          Sergio Andres Molina Oblitas
 * @date    2026-05-28
 * @brief   Sistema automatizado de aula con ESP32 y sensor PIR.
 *
 */


// 1. Librerias

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>


// 2. Pines

// Comunicacion I2C con la LCD
#define SDA_PIN 21        // Linea de datos I2C
#define SCL_PIN 22        // Linea de reloj I2C

// Entradas
#define PIN_SWITCH 18     // Interruptor de encendido manual
#define PIR_PIN 26        // Salida del sensor de movimiento PIR

// Driver L298N (motor)
#define IN1 19            // Entrada 1: sentido de giro
#define IN2 23            // Entrada 2: sentido de giro
#define ENA 13            // Habilita el motor (HIGH = activo)

// LEDs que simulan la iluminacion del aula
#define LED1 25           // LED 1
#define LED2 33           // LED 2
#define LED_EXTRA 32      // LED 3


// 3. Constantes

const int TIEMPO_INACTIVIDAD_SEG = 10;           // Segundos sin movimiento
const unsigned long CICLO_MS = 1000;             // Duracion de cada ciclo
const unsigned long LOGO_ARRANQUE_MS = 3000;     // Logo al encender
const unsigned long PAUSA_APAGADO_MS = 5000;     // Pantalla 00:00 al apagar
const unsigned long VELOCIDAD_SERIAL = 115200;   // Baudios del Serial
const unsigned long VELOCIDAD_I2C = 100000;      // 100 kHz (estandar)
const int DIRECCION_LCD = 0x27;                  // Direccion I2C de la LCD
const int LCD_COLUMNAS = 20;                     // Columnas de la LCD
const int LCD_FILAS = 4;                         // Filas de la LCD


// 4. Variables globales

LiquidCrystal_I2C lcd(DIRECCION_LCD, LCD_COLUMNAS, LCD_FILAS);

int segundosRestantes = TIEMPO_INACTIVIDAD_SEG;  // Cuenta regresiva
bool estaApagado = true;               // Estado del sistema
bool estabaSwitchEncendido = false;    // Estado previo del interruptor
bool estaMostrandoLogo = false;        // El logo esta en pantalla
bool estaPantallaDibujada = false;     // Los textos fijos ya se dibujaron


// 5. Funciones de actuacion

/**
 * @brief  Enciende los LEDs y el motor.
 *
 * @note   Tambien reinicia la cuenta regresiva al tiempo completo.
 */
void encenderTodo()
{
    digitalWrite(ENA, HIGH);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED_EXTRA, HIGH);

    segundosRestantes = TIEMPO_INACTIVIDAD_SEG;
}

/**
 * @brief  Apaga los LEDs y detiene el motor.
 */
void apagarTodo()
{
    digitalWrite(ENA, LOW);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);

    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED_EXTRA, LOW);
}


// 6. Funciones auxiliares

/**
 * @brief  Convierte segundos al formato MM:SS.
 *
 * @param  segundos  Tiempo en segundos. Si es negativo se trata como 0.
 * @return Texto con el tiempo, por ejemplo "00:09".
 */
String formatearTiempo(int segundos)
{
    if (segundos < 0)
    {
        segundos = 0;
    }

    int minutos = segundos / 60;
    int segundosSobrantes = segundos % 60;

    String textoMinutos = minutos < 10 ? "0" + String(minutos)
                                       : String(minutos);
    String textoSegundos = segundosSobrantes < 10
                               ? "0" + String(segundosSobrantes)
                               : String(segundosSobrantes);

    return textoMinutos + ":" + textoSegundos;
}


// 7. Funciones de pantalla LCD

/**
 * @brief  Borra la pantalla y dibuja los textos que no cambian.
 *
 * @note   Se llama solo cuando hace falta, porque borrar la LCD en
 *         cada ciclo causaba parpadeo.
 */
void dibujarPantallaBase()
{
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("SW:");

    lcd.setCursor(14, 0);
    lcd.print("MOV:");

    lcd.setCursor(0, 3);
    lcd.print("UPSA");

    estaPantallaDibujada = true;
}

/**
 * @brief  Reescribe solo los valores que cambian en la pantalla.
 *
 * @param  estaSwitchEncendido  true si el interruptor esta encendido.
 * @param  hayMovimiento        true si el PIR detecta movimiento.
 */
void actualizarPantalla(bool estaSwitchEncendido, bool hayMovimiento)
{
    lcd.setCursor(3, 0);
    lcd.print(estaSwitchEncendido ? "ON " : "OFF");

    lcd.setCursor(18, 0);
    lcd.print(hayMovimiento ? "SI" : "NO");

    lcd.setCursor(7, 1);
    lcd.print(formatearTiempo(segundosRestantes));
    lcd.print("   ");

    lcd.setCursor(11, 3);
    if (estaApagado)
    {
        lcd.print("APAGADO  "); // Espacios blancos para borrar texto anterior
    }
    else
    {
        lcd.print("ENCENDIDO");
    }
}

/**
 * @brief  Muestra la pantalla de apagado por inactividad.
 *
 * Dibuja el logo >|< al centro y los datos del sistema en las esquinas.
 *
 * @param  estaSwitchEncendido  true si el interruptor esta encendido.
 * @param  hayMovimiento        true si el PIR detecta movimiento.
 */
void mostrarLogo(bool estaSwitchEncendido, bool hayMovimiento)
{
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("SW:");
    lcd.print(estaSwitchEncendido ? "ON " : "OFF");

    lcd.setCursor(14, 0);
    lcd.print("MOV:");
    lcd.print(hayMovimiento ? "SI" : "NO");

    lcd.setCursor(8, 1);
    lcd.print(">|<");

    lcd.setCursor(0, 3);
    lcd.print("UPSA");

    lcd.setCursor(12, 3);
    lcd.print("APAGADO");

    estaPantallaDibujada = false;
}


// 8. Setup

/**
 * @brief  Inicializa el Serial, el bus I2C, la LCD y los pines.
 *
 * Deja el sistema apagado y muestra el logo de arranque.
 */
void setup()
{
    Serial.begin(VELOCIDAD_SERIAL);
    delay(CICLO_MS);

    Wire.begin(SDA_PIN, SCL_PIN, VELOCIDAD_I2C);
    lcd.init();
    lcd.backlight();

    lcd.clear();
    lcd.setCursor(8, 1);
    lcd.print(">|<");
    delay(LOGO_ARRANQUE_MS);

    pinMode(PIR_PIN, INPUT_PULLDOWN);
    pinMode(PIN_SWITCH, INPUT_PULLDOWN);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(ENA, OUTPUT);

    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);
    pinMode(LED_EXTRA, OUTPUT);

    apagarTodo();
    dibujarPantallaBase();
}


// 9. Loop

/**
 * @brief  Ciclo principal, una iteracion por segundo.
 *
 * Lee el interruptor y el PIR, actualiza la cuenta regresiva, apaga el
 * sistema cuando llega a cero y refresca la LCD y el Monitor Serial.
 */
void loop()
{
    bool estaSwitchEncendido = digitalRead(PIN_SWITCH);
    bool hayMovimiento = digitalRead(PIR_PIN);

    bool huboFlancoSwitch = (estabaSwitchEncendido == LOW &&
                             estaSwitchEncendido == HIGH);
    estabaSwitchEncendido = estaSwitchEncendido;

    if (estaMostrandoLogo)
    {
        if (huboFlancoSwitch)
        {
            estaMostrandoLogo = false;
            estaPantallaDibujada = false;
            dibujarPantallaBase();
        }
        else
        {
            delay(CICLO_MS);
            return;
        }
    }

    if (!estaSwitchEncendido)
    {
        // Interruptor apagado
        apagarTodo();
        segundosRestantes = TIEMPO_INACTIVIDAD_SEG;
        estaApagado = true;
    }
    else
    {
        // Interruptor recien encendido
        if (huboFlancoSwitch)
        {
            estaApagado = false;
            encenderTodo();
        }

        // Sistema activo
        if (!estaApagado)
        {
            if (hayMovimiento)
            {
                segundosRestantes = TIEMPO_INACTIVIDAD_SEG;
            }
            else
            {
                segundosRestantes--;
            }

            // Tiempo agotado
            if (segundosRestantes <= 0)
            {
                segundosRestantes = 0;
                estaApagado = true;
                apagarTodo();

                mostrarLogo(estaSwitchEncendido, hayMovimiento);
                delay(PAUSA_APAGADO_MS);
                estaMostrandoLogo = true;
            }
        }
    }

    // Actualizacion de pantalla
    if (!estaMostrandoLogo)
    {
        if (!estaPantallaDibujada)
        {
            dibujarPantallaBase();
        }
        actualizarPantalla(estaSwitchEncendido, hayMovimiento);
    }

    // Monitor Serial para depuracion
    Serial.print(">|<");
    Serial.print(" | Switch: ");
    Serial.print(estaSwitchEncendido ? "ON" : "OFF");
    Serial.print(" | Mov: ");
    Serial.print(hayMovimiento);
    Serial.print(" | Timer: ");
    Serial.print(formatearTiempo(segundosRestantes));
    Serial.print(" | Apagado: ");
    Serial.println(estaApagado ? "SI" : "NO");

    delay(CICLO_MS);
}
