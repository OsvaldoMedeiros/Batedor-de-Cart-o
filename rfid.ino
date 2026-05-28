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

void loop(){
	while(getID()){
		comunica("AT+CIPMUX=0", 500);
		comunica("AT+CIPSTART=\"SSL\",\"script.google.com\",443", 6000);
		String req = "GET /macros/s/AKfycbwHtaXgvWzm4zedcDT7_uBdoLzOoBqWZ4ggLNGFFDYM0d3okHj2WMDc1e544Snp5vcN/exec?cartao=" + tagID + " HTTP/1.1\r\nHost: script.google.com\r\nConnection: close\r\n\r\n";
		
		comunica("AT+CIPSEND=" + String(req.length()), 500);
		comunica(req, 6000);
	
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
