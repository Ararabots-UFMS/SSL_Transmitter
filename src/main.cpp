#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define LED_COUNT_BLINK 20

const byte slaveAddress[5] = {'R','x','A','A','A'};
SPIClass SPI_2(PE14, PE13, PE12);

RF24 radio(PB10, PB11); // CE, CSN
char dataToSend[11];


void setup() {
  Serial.begin(230400);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // LED

  SPI_2.begin();
  radio.begin(&SPI_2);
  radio.setDataRate( RF24_2MBPS );
  radio.setChannel(120);
  radio.setPALevel(RF24_PA_MAX);
  radio.setRetries(3,5); // delay, count
  radio.openWritingPipe(slaveAddress);

}

bool receiveAndTrasmitSerialData() {
    const size_t bufferSize = 11; // 112 bits = 14 bytes
    static uint8_t serialBuffer[bufferSize];
    static size_t bytesRead = 0;

    // Ler bytes da serial até completar o buffer
    while (Serial.available() && bytesRead < bufferSize) {
     

      serialBuffer[bytesRead++] = Serial.read();
    }
    
    // Quando buffer estiver cheio, envia via rádio
    if (bytesRead == bufferSize) {

      // Copia para dataToSend (ajuste se precisar de outro buffer)
      memcpy(dataToSend, serialBuffer, bufferSize);
      
      // Envia via rádio
      radio.write(&dataToSend, bufferSize);
      
      // Limpa buffer
      memset(serialBuffer, 0, bufferSize);
      bytesRead = 0;
      
      return true;
    }
    return false;
}

static uint8_t msg_count = 0;
static uint8_t led_state = LOW;

void loop() {

  if(msg_count >= LED_COUNT_BLINK){
    
    if(led_state == LOW){
      led_state = HIGH;
    }
    else {
      led_state = LOW;
    }

    digitalWrite(LED_BUILTIN, led_state);
    msg_count = 0;
  }

  bool is_received = receiveAndTrasmitSerialData();

  if(is_received){
    msg_count++;
  }

}