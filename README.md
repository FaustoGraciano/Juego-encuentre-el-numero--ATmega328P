# 🎮 Encuentre el Número

## 📌 Descripción
**Encuentre el Número** es un juego interactivo desarrollado sobre un microcontrolador **ATmega328P**, donde el jugador debe adivinar un número aleatorio entre **0 y 99**.  
El sistema indica si el número ingresado es **mayor o menor** al buscado y mide el **tiempo total** que el jugador tarda en ganar.

El juego se ejecuta sobre hardware simulado (o real) utilizando un **display LCD 16x2** y un **teclado matricial 4x4**, y está implementado mediante una **Máquina de Estados Finitos (MEF)** temporizada con un **Timer**.

---

## ▶️ Cómo ejecutar el programa
1. Abrir el proyecto en **Proteus**.
2. Cargar el archivo `.hex` generado a partir del código en C dentro del **ATmega328P**.
3. Iniciar la simulación.
4. El display LCD mostrará el mensaje inicial de bienvenida.

---

## 🕹️ Cómo jugar
1. Al iniciar, el LCD muestra un mensaje de bienvenida y la indicación:  
   **“P/ JUGAR PULSE A”**.
2. Presionar la tecla **A** para comenzar.
3. El sistema genera un número aleatorio entre **0 y 99** (no visible).
4. Ingresar un número usando el teclado:
   - Si el número es menor al buscado → aparece el símbolo **“>”**
   - Si es mayor → aparece el símbolo **“<”**
5. Confirmar el número presionando **B** (Enter).
6. Si el número es correcto:
   - El LCD muestra **“GANADOR”**
   - Se indica el tiempo total del juego (`TIME: mm:ss:ms`)
7. Luego de 3 segundos, el sistema vuelve al estado inicial.
8. En cualquier momento, se puede cancelar la partida presionando **D**.

---

## ⚙️ Implementación (resumen técnico)
- **Microcontrolador:** ATmega328P
- **Periféricos:**
  - Display **LCD 16x2 (1602A)**
  - Teclado matricial **4x4**
- **Lenguaje:** C
- **Arquitectura del software:**
  - Máquina de Estados Finitos (modelo de Mealy)
  - Estados principales: Inicial, Jugando, Verificación y Ganador
- **Temporización:**
  - Uso del **Timer0** en modo CTC
  - Interrupciones cada **1 ms**
  - Conteo de minutos, segundos y milisegundos
- **Librerías utilizadas:**
  - `lcd.h / lcd.c` (manejo del LCD)
  - `teclado.h / teclado.c` (lectura del teclado)

---

## 📚 Contexto académico
Trabajo Práctico N.º 2  
**Circuitos Digitales y Microcontroladores – UNLP**

---

