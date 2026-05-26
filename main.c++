#include "mbedtls/aes.h"
#include "DHT.h"

#define DHTPIN 4          
#define DHTTYPE DHT22     // Wokwi default is DHT22

DHT dht(DHTPIN, DHTTYPE);
QueueHandle_t dataQueue;

// Matching 16-byte Secret Key
const unsigned char aes_key[16] = {
    0x2B, 0x7E, 0x15, 0x16, 0x28, 0xAE, 0xD2, 0xA6,
    0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C
};

struct DataPacket {
    unsigned char cipherText[16];
};

void vSensorEncryptionTask(void *pvParameters);
void vTransmissionTask(void *pvParameters);

void setup() {
    Serial.begin(115200);
    dht.begin();
    
    Serial.println("--- Online FreeRTOS Simulator Started ---");

    dataQueue = xQueueCreate(5, sizeof(struct DataPacket));

    if (dataQueue != NULL) {
        xTaskCreate(vSensorEncryptionTask, "Sensor Encrypt Task", 3072, NULL, 1, NULL);
        xTaskCreate(vTransmissionTask, "Transmission Task", 2048, NULL, 2, NULL);
    } else {
        Serial.println("Queue creation error!");
    }
}

void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}

void vSensorEncryptionTask(void *pvParameters) {
    struct DataPacket txPacket;
    mbedtls_aes_context aes;
    char plainText[16]; 

    while(1) {
        float humidity = dht.readHumidity();
        float temperature = dht.readTemperature();

        if (isnan(humidity) || isnan(temperature)) {
            Serial.println("[Sensor Task] Error reading DHT sensor values!");
        } else {
            // Package values into a string
            snprintf(plainText, sizeof(plainText), "T:%.1fC|H:%.1f%%", temperature, humidity);

            // Zero-padding for exact 16 bytes
            for(int i = strlen(plainText); i < 16; i++) {
                plainText[i] = '\0';
            }

            // Encrypt using mbedtls
            mbedtls_aes_init(&aes);
            mbedtls_aes_setkey_enc(&aes, aes_key, 128);
            mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_ENCRYPT, (unsigned char*)plainText, txPacket.cipherText);
            mbedtls_aes_free(&aes);

            if (xQueueSend(dataQueue, &txPacket, pdMS_TO_TICKS(10)) != pdPASS) {
                Serial.println("[Sensor Task] Queue full!");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void vTransmissionTask(void *pvParameters) {
    struct DataPacket rxPacket;
    mbedtls_aes_context aes;
    unsigned char decryptedText[16];

    while(1) {
        if (xQueueReceive(dataQueue, &rxPacket, portMAX_DELAY) == pdPASS) {
            
            // 1. Simulate the "Intercepted" Raw Data (What an attacker sees)
            Serial.print("\n[Simulated Airwaves] Scrambled Ciphertext (Hex): ");
            for(int i = 0; i < 16; i++) {
                if(rxPacket.cipherText[i] < 0x10) Serial.print("0");
                Serial.print(rxPacket.cipherText[i], HEX);
                Serial.print(" ");
            }
            Serial.println();

            // 2. Simulate the Receiver decrypting it locally on the other side
            mbedtls_aes_init(&aes);
            mbedtls_aes_setkey_dec(&aes, aes_key, 128);
            mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_DECRYPT, rxPacket.cipherText, decryptedText);
            mbedtls_aes_free(&aes);

            // Print the final result safely
            Serial.print("[Simulated Receiver] Successfully Decrypted Data: ");
            for(int i = 0; i < 16; i++) {
                if(decryptedText[i] != '\0') {
                    Serial.print((char)decryptedText[i]);
                }
            }
            Serial.println("\n------------------------------------------------");
        }
    }
}
