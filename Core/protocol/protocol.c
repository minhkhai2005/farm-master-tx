/*
 * protocol.c
 *
 *  Created on: Nov 27, 2025
 *      Author: Vy Khang
 */
#include "protocol.h"
#include "nrf24l01.h"
#include "string.h"

void Protocol_Assemble_Sensor_Packet(SensorPacket* pkt, float temp, float moist, float humid, uint8_t m_status) {
	pkt->temperature = temp;
	pkt->moisture = moist;
	pkt->humidity = humid;
	pkt->motor_status = m_status;
}


void Protocol_Assemble_Control_Packet(ControlPacket *pkt, uint8_t command){
	pkt->command = command;
}

void serialize_sensor_packet(const SensorPacket *pkt, uint8_t *buffer) {
	// A. Handle Floats (Temperature, Humidity, Moisture)
	// We use memcpy to copy the raw IEEE 754 byte representation.
	memcpy(&buffer[0], &pkt->temperature, sizeof(float));
	memcpy(&buffer[4], &pkt->humidity, sizeof(float));
	memcpy(&buffer[8], &pkt->moisture, sizeof(float));

	// B. Handle uint8_t (Motor Status)
	buffer[12] = pkt->motor_status;
}

void deserialize_sensor_packet(const uint8_t *buffer, SensorPacket *pkt) {
	// A. Read Floats
	memcpy(&pkt->temperature, &buffer[0], sizeof(float));
	memcpy(&pkt->humidity, &buffer[4], sizeof(float));
	memcpy(&pkt->moisture, &buffer[8], sizeof(float));

	// B. Read uint8_t
	pkt->motor_status = buffer[12];
}

void serialize_control_packet(const ControlPacket *pkt, uint8_t* buffer){
	buffer[0] = pkt->command;
}

void deserialize_control_packet(const uint8_t* buffer, ControlPacket* pkt){
	pkt->command = buffer[0];
}



