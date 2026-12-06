# Simulación de Conectividad Wi-Fi con Arduino UNO y ESP-01S (ESP8266)

Proyecto correspondiente a la **Entrega Final (Semana 7)** del módulo **Internet de las Cosas** (Politécnico Grancolombiano). Implementa y documenta en entorno virtual la interconexión entre una tarjeta **Arduino UNO** y un módulo Wi-Fi **ESP-01S (ESP8266)** mediante enlace serial por software (`SoftwareSerial`), validando la transmisión de comandos orientados a conectividad inalámbrica y envío de datos por vía IP.

---

## Autores
* **Johan Daniel Aguirre Ardila**
* **Michael Steven Quila Rodríguez**

---

## Componentes del Circuito
* **1x** Tarjeta **Arduino UNO**
* **1x** Módulo Wi-Fi **ESP-01S (ESP8266EX)**
* **Cables de conexión** (alimentación a `3.3V`, tierra `GND` y líneas de datos digitales)

---

## Esquema de Conexiones

El montaje replica la conexión de referencia del laboratorio utilizando `SoftwareSerial` en los pines digitales **2** y **3** para mantener libre el puerto serie principal USB (`Serial` en pines `0` y `1`):

| Pin Arduino UNO | Destino en ESP-01S | Color de cable (Esquema) | Función |
| :--- | :--- | :--- | :--- |
| **`3.3V`** | Alimentación / Habilitación (`3V3` / `EN`) | Rojo | Alimentación de 3.3 V |
| **`GND`** | Tierra (`GND`) | Gris / Negro | Referencia común de tierra |
| **`Pin Digital 2`** | Línea Serial (`RX` en `SoftwareSerial`) | Verde | Recepción de datos seriales |
| **`Pin Digital 3`** | Línea Serial (`TX` en `SoftwareSerial`) | Azul | Transmisión de datos seriales |

---

## Funcionamiento del Código (`codigo.ino`)

1. **Comunicación Serial Dual (`9600` baudios):**
   * `Serial`: gestiona la interacción con el usuario a través del Monitor / Consola de simulación.
   * `espSerial(2, 3)`: emula el canal de comunicación entre el microcontrolador y el módulo **ESP-01S**.
2. **Temporización No Bloqueante (`millis()`):**
   * El *sketch* evita el uso de `delay()` bloqueante, utilizando `millis()` para mantener el bucle `loop()` receptivo de forma continua tanto a la entrada desde consola como a posibles respuestas desde `espSerial`.
3. **Flujo de Comandos y Pruebas en Consola:**
   * Al iniciar, el sistema despliega los comandos de prueba disponibles (`AT`, `WIFI`, `SEND`).
   * Cada cadena ingresada en la consola es transmitida byte a byte hacia los pines `2` y `3` (`espSerial.write(c)`), confirmando en pantalla `[Serial -> ESP8266 pines 2/3] Comando enviado.` al detectar el salto de línea (`\n`).
   * *Nota sobre el entorno de simulación:* Dado que el módulo ESP-01S opera como componente estático sin firmware activo en el simulador, la validación se centra en la correcta estructuración del circuito, el direccionamiento de pines y la verificación del flujo de transmisión serial desde el Arduino UNO.

---

## Registro de Pruebas Ejecutadas

| Prueba | Comando / Entrada | Canal de Salida | Resultado Observado en Consola |
| :---: | :--- | :--- | :--- |
| **1** | Inicio del sistema | Monitor Serie (`9600` bps) | Despliegue del menú de comandos (`AT`, `WIFI`, `SEND`) |
| **2** | `WIFI` | `SoftwareSerial` (Pines 2/3) | `[Serial -> ESP8266 pines 2/3] Comando enviado.` |
| **3** | `AT` | `SoftwareSerial` (Pines 2/3) | `[Serial -> ESP8266 pines 2/3] Comando enviado.` |
| **4** | `SEND` | `SoftwareSerial` (Pines 2/3) | `[Serial -> ESP8266 pines 2/3] Comando enviado.` |

---

## Estructura del Repositorio

```text
├── README.md          # Documentación técnica del montaje y pruebas
├── codigo.ino         # Código fuente en C++ (Arduino) con SoftwareSerial y millis()
└── evidencias/        # Capturas de pantalla del circuito y consola de simulación
