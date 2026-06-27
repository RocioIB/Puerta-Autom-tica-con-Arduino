# Puerta Automática con Arduino

## Descripción
Este proyecto implementa un sistema de puerta automática utilizando Arduino. La puerta se abre cuando un sensor PIR detecta movimiento y utiliza un sensor ultrasónico HC-SR04 para evitar colisiones durante su funcionamiento. El movimiento del motor DC es controlado mediante un puente H L298N y el estado del sistema se indica con LEDs.

## Características
- Detección de movimiento mediante sensor PIR.
- Detección de obstáculos con sensor ultrasónico HC-SR04.
- Control de un motor DC usando un puente H L298N.
- Indicadores visuales con LEDs para mostrar el estado del sistema.
- Automatización segura de la apertura y cierre de la puerta.

## Hardware utilizado
- Arduino UNO
- Motor DC
- Driver de motor L298N
- Sensor PIR
- Sensor ultrasónico HC-SR04
- LEDs (rojo y verde)
- Resistencias de 220 Ω
- Protoboard y cables jumper
- Fuente de alimentación

## Software utilizado
- Arduino IDE

## Cómo ejecutar

1. Realizar las conexiones del circuito.
2. Abrir el archivo `puerta_automatica.ino` en Arduino IDE.
3. Seleccionar la placa y el puerto correspondiente.
4. Cargar el programa al Arduino.
5. Alimentar el circuito y realizar pruebas de funcionamiento.

## Funcionamiento

- El sensor PIR detecta la presencia de una persona.
- El Arduino activa el motor DC para abrir la puerta.
- El sensor ultrasónico monitorea la distancia para evitar obstáculos.
- Los LEDs indican el estado o sentido de movimiento del motor.
- Una vez que no se detecta movimiento, la puerta vuelve a cerrarse.

## Documentación

La documentación completa del proyecto se encuentra en:

- [Puerta_automatica.pdf](Documentacion/Puerta_automatica.pdf)

