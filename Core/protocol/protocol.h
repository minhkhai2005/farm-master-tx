/*
 * protocol.h
 *
 *  Created on: Nov 27, 2025
 *      Author: Vy Khang
 */

#ifndef INC_PROTOCOL_H_
#define INC_PROTOCOL_H_

#include <stdint.h>

#define PIPE_DATA 1
#define SERIALIZED_SIZE 13

typedef enum{
		CMD_NODE = 0,
		CMD_MOTOR_RUN,
		CMD_MOTOR_STOP,
}CommandType;

#pragma pack(push, 1)

typedef struct{
		float temperature;
		float humidity;
		float moisture;
		uint8_t motor_status;
}SensorPacket;

typedef struct{
		uint8_t command;
}ControlPacket;

#pragma pack(pop)

//Sensor node
void Protocol_Assemble_Sensor_Packet(SensorPacket *, float , float , float, uint8_t );
//Control node
void Protocol_Assemble_Control_Packet(ControlPacket *pkt, uint8_t command);
void serialize_sensor_packet(const SensorPacket *pkt, uint8_t *buffer);
void deserialize_sensor_packet(const uint8_t *buffer, SensorPacket *pkt);
void serialize_control_packet(const ControlPacket *pkt, uint8_t* buffer);
void deserialize_control_packet(const uint8_t* buffer, ControlPacket* pkt);

#endif /* INC_PROTOCOL_H_ */
