#include<Arduino.h>
#include<SoftwareSerial.h>
#include <SPI.h>
#include <MFRC522.h>
#include<string.h>

#define RST_PIN         9         
#define SS_PIN          10        

byte readCard[4];
String tagID = "";
String gambiarra = "0";
SoftwareSerial espinha(2,3); // RX-TX
MFRC522 mfrc522(SS_PIN, RST_PIN); 

void setup(){
	Serial.begin(9600);
	espinha.begin(9600);
	while (!Serial);

	SPI.begin();			
	mfrc522.PCD_Init();		

	delay(10);
		comunica("AT",500);	
		comunica("AT+CWMODE=1", 2000);
		comunica("AT+CWJAP=\"RAITEC - LATIN 2.4G\",\"Raitecos$2026\"",6000);
		comunica("AT+CIFSR",500);
	delay(100);
	
	mfrc522.PCD_DumpVersionToSerial();	// Show details of PCD - MFRC522 Card Reader details
	Serial.println(F("Sensor RFID supostamente ligado\n"));
		
}

// void loop(){
// 	while(getID()){
// 		comunica("AT+CIPMUX=0", 500);

// 		espinha.println("AT+CIPSTART=\"TCP\",\"api.pushingbox.com\",80");
//     delay(3000); // 3 segundos são suficientes para conectar
// 		String req = "GET /pushingbox?devid=vF876936026CC588&cartao=" + tagID + " HTTP/1.1\r\nHost: api.pushingbox.com\r\nConnection: close\r\n\r\n";
		
// 		//comunica("AT+CIPSEND=110", 500);
// 		espinha.println("AT+CIPSEND=" + String(req.length()));
//     delay(500); // Apenas meio segundo para o ESP liberar o sinal de '>'
// 		Serial.println("Enviando requisicao HTTP limpa...");
//     espinha.print(req);
    
//     // 3. Espera o PushingBox processar e responder
//     delay(3000); 
    
//     // 4. Lê o que o ESP8266 recebeu de volta e mostra no monitor
//     Serial.println("Resposta do Servidor:");
//     while(espinha.available()){
//       Serial.write(espinha.read());
//     }
    
// 		// A CEREJA DO BOLO: Força o encerramento da conexão para não acumular lixo
//     espinha.println("AT+CIPCLOSE");
//     delay(500);
//     Serial.println("Pronto para o proximo cartao!\n-------------------");
	
// 	}

// }

void loop(){
  while(getID()){
    // Limpa o buffer para evitar lixo de conexões anteriores
    while(espinha.available()) espinha.read();

    comunica("AT+CIPMUX=0", 500);

    Serial.println("Abrindo conexao...");
    // Usando espinha.println direto para não travar nos delays da função comunica
    espinha.println("AT+CIPSTART=\"TCP\",\"api.pushingbox.com\",80");
    delay(3000); // 3 segundos são suficientes para conectar
    while(espinha.available()) Serial.write(espinha.read());

    String req = "GET /pushingbox?devid=vF876936026CC588&cartao=" + tagID + " HTTP/1.1\r\nHost: api.pushingbox.com\r\nConnection: close\r\n\r\n";

    Serial.println("Avisando o tamanho...");
    espinha.println("AT+CIPSEND=" + String(req.length()));
    delay(500); // Apenas meio segundo para o ESP liberar o sinal de '>'
    while(espinha.available()) Serial.write(espinha.read());

    // FOGO! Dispara a requisição sem NENHUM delay entre abrir a porta e enviar os dados
    Serial.println("Enviando dados da requisicao...");
    espinha.print(req);

    // Espera o PushingBox processar (agora sim damos um delay)
    delay(3000); 
    
    Serial.println("\n--- Resposta do Servidor ---");
    while(espinha.available()){
      Serial.write(espinha.read()); // Deve aparecer 200 OK aqui!
    }
    Serial.println("\n----------------------------");

    // Fecha a conexão
    espinha.println("AT+CIPCLOSE");
    delay(1000); // Dá 1 segundo inteiro para o ESP fechar a porta com calma
    
    // Limpeza agressiva do buffer: suga qualquer caractere perdido para não travar a próxima leitura
    while(espinha.available()){
      espinha.read();
    }

    Serial.println("Pronto para o proximo cartao!\n");
  }
}

void comunica(String comando, int espera){
	
	Serial.println(comando);

	espinha.print(comando + "\r\n");
	delay(espera);

	Serial.println(espinha.readString());
	delay(1000);
}


boolean getID(){
	if ( ! mfrc522.PICC_IsNewCardPresent()) {
		return false;
	}

	// Select one of the cards
	if ( ! mfrc522.PICC_ReadCardSerial()) {
		return false;
	}

	tagID = "";
	for(uint8_t i=0;i<4;i++){
		String pre = String(mfrc522.uid.uidByte[i],HEX);
		gambiarra = "0";
		if(pre.length() == 1){
			gambiarra += pre;
		}
		else{
			gambiarra = pre;
		}
		tagID.concat(gambiarra);	
	}	
	tagID.toUpperCase();
	mfrc522.PICC_HaltA();
	Serial.print("Cartão Lido " + tagID + "\n");
	return true;
}
