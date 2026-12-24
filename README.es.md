🇬🇧 [Read in English](README.md)

Sistema de automatización con ESP32 y detección de movimiento que apaga luces y un ventilador en aulas vacías para reducir el desperdicio de electricidad. Desarrollado en la Universidad Privada de Santa Cruz de la Sierra (UPSA), Bolivia.

> **NOTA:** Este proyecto es un prototipo, por lo tanto usa datos y variables que permiten una demostración más sencilla. **No es un programa de aplicación directa en la vida real.**

> **Nota sobre el idioma:** Este proyecto fue creado para la UPSA en Bolivia. Los comentarios del código, los nombres de variables y el texto de la LCD están en español porque el sistema está pensado para aulas hispanohablantes.

## Problema

Las luces, los ventiladores y los aires acondicionados suelen quedar encendidos en aulas vacías porque las personas olvidan apagarlos. Considerando las más de 100 aulas del campus de la UPSA, esto genera un costo eléctrico significativo y evitable.

## Solución

Un sensor de movimiento PIR vigila el aula. Mientras detecta movimiento, un temporizador de cuenta regresiva se reinicia constantemente. Cuando no se detecta a nadie y el temporizador llega a cero, el sistema apaga automáticamente los LEDs (que simulan la iluminación del aula) y el motor DC (que simula un ventilador). Un interruptor manual es la única forma de volver a encender el sistema.

## Cómo funciona

1. **Interruptor en ON:** el sistema enciende los LEDs y el motor, e inicia una cuenta regresiva de 10 segundos.
2. **Movimiento detectado:** la cuenta regresiva se reinicia a 10.
3. **Sin movimiento:** la cuenta regresiva baja un segundo a la vez.
4. **La cuenta llega a 00:00:** todo se apaga y la LCD muestra el logo `>|<`.
5. **Para reiniciar:** apagar y volver a encender el interruptor.

El interruptor usa detección de flanco (reacciona al momento en que pasa de OFF a ON), por lo que el sistema nunca se reactiva solo mientras el interruptor sigue encendido.

## Hardware

| Componente | Función |
|---|---|
| ESP32 DevKit (Wroom) | Controlador principal |
| Sensor PIR HC-SR501 | Detección de presencia |
| LCD 2004A (20x4) con módulo I2C (dirección `0x27`) | Pantalla de estado |
| Driver L298N | Controla el motor |
| Motorreductor DC amarillo | Simula el ventilador del aula |
| 3 LEDs + resistencias de 220 Ω | Simulan la iluminación del aula |
| Interruptor ON/OFF | Activación manual |
| Porta pilas externo (6 V) | Alimenta el motor a través del L298N |

## Conexiones de pines

| Componente | Pin | ESP32 |
|---|---|---|
| Sensor PIR | OUT | GPIO26 |
| Sensor PIR | VCC / GND | 5V / GND |
| Interruptor | Señal | GPIO18 |
| Interruptor | Otro terminal | 3.3V |
| L298N | ENA | GPIO13 |
| L298N | IN1 | GPIO19 |
| L298N | IN2 | GPIO23 |
| L298N | GND | GND (común con el ESP32) |
| LED 1 | Ánodo (con 220 Ω) | GPIO25 |
| LED 2 | Ánodo (con 220 Ω) | GPIO33 |
| LED 3 | Ánodo (con 220 Ω) | GPIO32 |
| LCD I2C | SDA | GPIO21 |
| LCD I2C | SCL | GPIO22 |
| LCD I2C | VCC / GND | 5V / GND |

**Notas importantes**
- Los pines GPIO del ESP32 **no toleran 5V**. El interruptor debe ir a 3.3V, nunca a 5V.
- El motor se alimenta con el porta pilas externo, no con el ESP32. Todos los GND deben estar unidos.
- Los pines GPIO34, 35, 36 y 39 son solo de entrada y no pueden manejar salidas.

## Configuración del software

1. Instala el [Arduino IDE](https://www.arduino.cc/en/software).
2. Agrega el soporte para ESP32 (Gestor de tarjetas → busca `esp32` de Espressif).
3. Instala la librería **LiquidCrystal I2C** de Frank de Brabander (Gestor de librerías).
4. Abre `src/sistema_aulas/sistema_aulas.ino`.
5. Selecciona la placa **ESP32 Dev Module** y el puerto COM correcto.
6. Sube el código. El Monitor Serial funciona a **115200 baudios**.

Si la LCD queda en blanco, ejecuta un escáner I2C para confirmar la dirección. Este proyecto usa `0x27`; algunos módulos usan `0x3F`.

## Equipo

- Sebastian Garcia Aguilera
- Maria Victoria Marquez Santistevan
- Sergio Andres Molina Oblitas

**Asesor:** Ing. Valeria Gutierrez Yañez
Materia: TR 110 Fundamentos de TI, Facultad de Ingeniería, UPSA, 2026

## Licencia

Publicado bajo la licencia MIT. Ver [LICENSE](LICENSE).
