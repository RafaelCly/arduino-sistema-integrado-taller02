# 🖥️ Sistema Integrado de Enfriamiento y Alerta (Arduino)

![Estado: Completado](https://img.shields.io/badge/Estado-Completado-success)
![Curso: Sistemas Integrados](https://img.shields.io/badge/Curso-Sistemas_Integrados-blue)
![Plataforma: Wokwi](https://img.shields.io/badge/Plataforma-Wokwi-orange)

## 📌 Descripción del Proyecto
Este repositorio contiene la implementación del Taller 2. Se trata de un sistema automatizado que simula el monitoreo ambiental de un rack de servidores. El sistema evalúa en tiempo real las condiciones de temperatura y la presencia de humo/gas para tomar decisiones autónomas sobre la ventilación y la emisión de alertas de emergencia.

## 📐 Arquitectura de Software (Pipeline)
El código fuente (`/src/sketch.ino`) fue diseñado bajo un enfoque de **bajo acoplamiento** y **procesamiento orientado a eventos**, garantizando una respuesta inmediata sin bloqueos (`delay()`). El pipeline se divide en tres etapas modulares:

1. **Entrada (`leerSensores`):** Captura y conversión de señales analógicas.
   * Sensor de Temperatura (NTC) en `A0`.
   * Sensor de Gas (Simulado vía potenciómetro) en `A1`.
2. **Decisión (`evaluarCondiciones`):** Motor de reglas que utiliza lógica combinada (operadores `&&` y `||`) para determinar el estado de riesgo de la infraestructura.
3. **Acción (`ejecutarActuadores`):** Ejecución de la respuesta física.
   * LED Azul (Pin `9`): Simula la activación de los ventiladores de extracción.
   * Piezo Buzzer (Pin `8`): Activa la sirena acústica de evacuación.

## 🧪 Matriz de Casos de Prueba
Para garantizar la calidad y correcta adaptabilidad del sistema, se validaron los siguientes escenarios:

| ID | Condición del Entorno | Resultado Esperado (Sistema) | Estado Visual/Sonoro |
|:---|:---|:---|:---|
| `TC-01` | Temperatura < 30°C **Y** Gas < 300 | **Operación Normal:** No requiere acción. | LED Apagado / Buzzer Silenciado |
| `TC-02` | Temperatura > 30°C **Y** Gas < 300 | **Enfriamiento Preventivo:** Disipar calor. | LED **Encendido** / Buzzer Silenciado |
| `TC-03` | Temperatura > 45°C **O** Gas > 300 | **Emergencia Crítica:** Detener ventilación para mitigar fuego y alertar. | LED Apagado / Buzzer **Sonando** |

## 🚀 Cómo simular este proyecto
1. Ingresar a la plataforma de [Wokwi](https://wokwi.com/).
2. Importar el archivo `diagram.json` o replicar el esquema de hardware mencionado.
3. Cargar el archivo `sketch.ino` en el editor.
4. Iniciar la simulación y variar los parámetros interactuando con el sensor NTC y el deslizador de gas.

---
**Institución:** Universidad Nacional de Ingeniería (UNI) - FIIS