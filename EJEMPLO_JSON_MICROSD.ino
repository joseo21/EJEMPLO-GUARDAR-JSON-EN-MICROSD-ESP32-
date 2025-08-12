#include <SPI.h>
#include <SD.h>
#include <ArduinoJson.h>

#define SD_CS 13  // Pin CS
#define SPI_MOSI 15
#define SPI_MISO 2
#define SPI_SCLK 14

void setup() {
  // Iniciar comunicación serial para ver los mensajes de depuración
  Serial.begin(115200);

  while (!Serial) {
    ;  // Esperar a que el puerto serial se conecte
  }
  // Crear un objeto SPI personalizado
  SPIClass spi = SPIClass(VSPI);

  spi.begin(SPI_SCLK, SPI_MISO, SPI_MOSI, SD_CS);

  // 3. Inicializar la tarjeta SD

  Serial.println("Inicializando la tarjeta SD...");

  // Pasamos el pin CS y el objeto SPI al método begin()

  if (!SD.begin(SD_CS, spi)) {

    Serial.println("¡Error al inicializar la tarjeta SD! Revisa las conexiones o el formato de la tarjeta.");

    return;  // Detener la ejecución si falla
  }

  Serial.println("Tarjeta SD inicializada correctamente.");

  // 4. Crear el objeto JSON

  // Usamos un JsonDocument. El número entre paréntesis es la capacidad en bytes.

  // Ajústalo según la complejidad de tu JSON. Puedes usar el Asistente de ArduinoJson para calcularlo.

  JsonDocument doc;

  doc["sensor"] = "SIM7000G";

  doc["activo"] = true;

  doc["id_dispositivo"] = "ESP32-001";

  JsonArray lecturas = doc["lecturas"].to<JsonArray>();

  lecturas.add(10);

  lecturas.add(25);

  lecturas.add(52.5);

  File file = SD.open("/datos_prueba222222.json", FILE_WRITE);

  if (!file) {

    Serial.println("Error al abrir el archivo para escritura.");

    return;
  }

  Serial.println("Escribiendo datos en el archivo /datos_prueba2222.json...");

  if (serializeJson(doc, file) == 0) {

    Serial.println("Error al escribir en el archivo.");

  } else {

    Serial.println("¡Archivo JSON guardado con éxito!");
  }

  file.close();

  Serial.println("\nVerificando el archivo guardado...");

  file = SD.open("/datos_prueba.json", FILE_READ);

  if (!file) {

    Serial.println("Error al abrir el archivo para lectura.");

    return;
  }

  JsonDocument doc_leido;

  DeserializationError error = deserializeJson(doc_leido, file);

  if (error) {

    Serial.print("Error al leer (deserializar) el archivo JSON: ");

    Serial.println(error.c_str());

    return;
  }

  Serial.println("Contenido leído del archivo:");

  serializeJsonPretty(doc_leido, Serial);

  Serial.println();
  const char* id = doc_leido["id_dispositivo"];

  if (strcmp(id, "ESP32-001") == 0) {

    Serial.println("\n✅ ¡Verificación exitosa! Los datos son correctos.");

  } else {
    Serial.println("\n❌ ¡Error! Los datos leídos no coinciden.");
  }

  file.close();
}
void loop() {
}