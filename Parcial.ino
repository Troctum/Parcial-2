// Declaracion de variables globales
int BotonVerde = 0;
int BotonRojo = 0;
int LM35 = 0;
int PromTotal = 0;
int Fin = 0;

// Variables para el antirebote del botón verde
unsigned long tiempoUltimoCambio = 0;
const unsigned long retardoAntirebote = 50;  // Tiempo en ms para eliminar rebote
int estadoAnteriorVerde = LOW;
int estadoEstableVerde = LOW;

void setup() {
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");

  // Configuracion de pines de entrada (botones y sensor)
  pinMode(35, INPUT);  // Botón verde (Pull-down externo)
  pinMode(34, INPUT);  // Sensor LM35 (Potenciometro)
  pinMode(32, INPUT);  // Botón rojo

  // Configuracion de pines de salida (LEDs)
  pinMode(27, OUTPUT);  //Led Verde
  pinMode(14, OUTPUT);  //Led Amarillo
  pinMode(12, OUTPUT);  //Led Rojo

  // Realiza una primera lectura y guarda su valor como promedio inicial
  Lecturas();
  PromTotal = LM35;
}

void loop() {
  if (Fin != 1) {
    Lecturas();

    // Muestra en la consola los valores actuales
    Serial.print("B1: ");
    Serial.print(BotonVerde);
    Serial.print(" - B2: ");
    Serial.print(BotonRojo);
    Serial.print(" - T: ");
    Serial.print(LM35);
    Serial.println("°C (Lectura Sensor Simulación)");

    EstadoLeds();

    // Si se presiona el botón verde, calcula un promedio de 5 lecturas
    if (BotonVerde == HIGH) {
      Promedio();
    }

    // Calcula un promedio acumulado entre la temperatura actual y la anterior
    PromTotal = (PromTotal + LM35) / 2;

    // Si se presiona el botón rojo, finaliza el programa y muestra el promedio final
    if (BotonRojo != 0) {
      Finalizacion();
      Fin = 1;
    }

    // Llamada a la lectura del Serial
    LecturaSerial();

    delay(1000);
  }
}

// Antirebote por software del botón verde
int leerBotonVerde() {
  int lectura = digitalRead(35);

  // Si el estado cambió desde la última lectura
  if (lectura != estadoAnteriorVerde) {
    tiempoUltimoCambio = millis();  // Reinicia el contador
    estadoAnteriorVerde = lectura;
  }

  // Solo actualiza el estado estable si pasó el tiempo del retardo
  if ((millis() - tiempoUltimoCambio) > retardoAntirebote) {
    estadoEstableVerde = lectura;
  }

  return estadoEstableVerde;
}

// Muestra el promedio total de todas las lecturas antes de finalizar
void Finalizacion() {
  Serial.print("El promedio total de las lecturas es: ");
  Serial.println(PromTotal);
  Serial.println("Lectura Finalizada");
}

// Lee el estado de los botones y el valor analógico del sensor LM35
void Lecturas() {
  BotonVerde = leerBotonVerde();  // ← usa la función con antirebote
  BotonRojo = digitalRead(32);
  LM35 = analogRead(34);
  LM35 = LM35 / 40.95;
  /* Se dividió 4095 (valor máximo de lectura analógica)
     multiplicado por 0.010V (10 mV/°C del LM35)
     para convertir a grados Celsius. */
}

// Enciende el LED según el rango de temperatura detectado
void EstadoLeds() {
  if (LM35 <= 25) {
    Serial.println("Temperatura baja. Activando calefacción.");
    digitalWrite(27, HIGH);  //Led Verde
    digitalWrite(14, LOW);   //Led Amarillo
    digitalWrite(12, LOW);   //Led Rojo
  } else if (LM35 >= 26 && LM35 <= 50) {
    Serial.println("Temperatura óptima. Sistema en espera.");
    digitalWrite(27, LOW);   //Led Verde
    digitalWrite(14, HIGH);  //Led Amarillo
    digitalWrite(12, LOW);   //Led Rojo
  } else {
    Serial.println("Temperatura alta. Desactivando calefacción.");
    digitalWrite(27, LOW);   //Led Verde
    digitalWrite(14, LOW);   //Led Amarillo
    digitalWrite(12, HIGH);  //Led Rojo
  }
}

// Calcula el promedio de 5 lecturas seguidas del sensor LM35
void Promedio() {
  int LecturaProm = 0;
  int PromTemp = LM35;

  while (LecturaProm < 5) {
    LecturaProm++;
    Lecturas();  // Toma una nueva lectura
    PromTemp = (PromTemp + LM35) / 2;
    delay(500);
  }

  // Muestra el valor promedio obtenido
  Serial.print("Valor Promedio: ");
  Serial.println(PromTemp);
}

// Función para lectura del Serial
void LecturaSerial() {
  if (Serial.available() > 0) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();

    if (comando == "T") {
      Serial.print("T °C (Lectura Sensor Simulación): ");
      Serial.println(LM35);
    } else if (comando == "B1") {
      Serial.print("B1: ");
      Serial.println(BotonVerde);
    } else if (comando == "B2") {
      Serial.print("B2: ");
      Serial.println(BotonRojo);
    }
  }
}
