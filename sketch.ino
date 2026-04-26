// --- 1. CONFIGURACIÓN DE PINES ---
const int pinTemp = A0;
const int pinGas = A1;
const int pinVentiladorSimulado = 9;
const int pinAlarma = 8;

// --- 2. UMBRALES DE DECISIÓN ---
const float UMBRAL_TEMP_ALTA = 30.0;
const float UMBRAL_TEMP_CRITICA = 45.0;
const int UMBRAL_GAS = 300;

// --- 3. VARIABLES DE ESTADO ---
float temperaturaActual = 0;
int nivelGasActual = 0;
bool activarEnfriamiento = false;
bool activarAlarma = false;

void setup() {
  Serial.begin(9600);
  pinMode(pinVentiladorSimulado, OUTPUT);
  pinMode(pinAlarma, OUTPUT);
}

void loop() {
  leerSensores();
  evaluarCondiciones();
  ejecutarActuadores();
  
  Serial.print("Temp: "); Serial.print(temperaturaActual);
  Serial.print(" C | Gas: "); Serial.println(nivelGasActual);
}

void leerSensores() {
  // Fórmula exacta para el Sensor NTC de Wokwi
  int analogValue = analogRead(pinTemp);
  const float BETA = 3950; // Coeficiente del termistor
  temperaturaActual = 1 / (log(1 / (1023. / analogValue - 1)) / BETA + 1.0 / 298.15) - 273.15;

  nivelGasActual = analogRead(pinGas);
}

void evaluarCondiciones() {
  activarEnfriamiento = false;
  activarAlarma = false;

  // Lógica 1: Emergencia
  if (nivelGasActual > UMBRAL_GAS || temperaturaActual > UMBRAL_TEMP_CRITICA) {
    activarEnfriamiento = false;
    activarAlarma = true;
  }
  // Lógica 2: Enfriamiento preventivo
  else if (temperaturaActual > UMBRAL_TEMP_ALTA && nivelGasActual <= UMBRAL_GAS) {
    activarEnfriamiento = true;
    activarAlarma = false;
  }
}

void ejecutarActuadores() {
  if (activarEnfriamiento) {
    digitalWrite(pinVentiladorSimulado, HIGH);
  } else {
    digitalWrite(pinVentiladorSimulado, LOW);
  }

  if (activarAlarma) {
    tone(pinAlarma, 1000);
  } else {
    noTone(pinAlarma);
  }
}
