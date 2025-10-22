
#include "stm32f4xx_hal.h"
#include <string.h>



#define  BMI_ADDRESS_SLAVE_ONE	0x68<<1//gnd
#define BMI_ADDRESS_SLAVE_TWO 	0x69<<1//vdd
#define BMI_ADDRESS_RESET 		0x7E
#define BMI_ADDRESS_CHIPID 		0x00
#define BMI_ADDRESS_PWR_CONFIG 	0x7C
#define BMI_ADDRESS_INIT_CTRL 	0x59
#define BMI_ADDRESS_INIT_DATA 	0x5E
#define BMI_ADDRESS_INIT_STATUS 0x21
#define BMI_ADDRESS_PWR_CTRL 	0x7D
#define BMI_ADDRESS_ACC_CONF 	0x40
#define BMI_ADDRESS_GYR_CONF 	0x42
#define BMI_ADDRESS_SENS_BEGN 	0x0C




#define BMI_VALUE_SOFT_RESET 	0xB6
#define BMI_VALUE_CHIPID 		0x24
#define BMI_VALUE_PWR_CTRL		0x0E
#define BMI_VALUE_ACC_CONF 		0xA8
#define BMI_VALUE_GYR_CONF 		0xA9
#define BMI_VALUE_PWR_CONF_DISABLE 0x02

#define ACCEL_RANGE				16384
#define GYRO_RANGE				16.384



extern UART_HandleTypeDef huart2;



/*
 *
 * STRUCTURE FOR IMUS DATA TYPE
 */
typedef struct{

	uint16_t ax;
	uint16_t ay;
	uint16_t az;
	uint16_t gx;
	uint16_t gy;
	uint16_t gz;

} imuSensorDataTypeDef;

//maybe add bmi address?
typedef struct{
	const uint8_t I2C_SlaveAddress;
	I2C_HandleTypeDef *bmi_I2C;
	imuSensorDataTypeDef imu_data;
} bmi270TypeDef;



typedef enum{
	BMI_GOOD=0,
	BMI_I2C_ERROR,
	BMI_CONFIG_FILE_ERROR
} bmi270_StatusTypeDef;


bmi270_StatusTypeDef bmi270_read_IMU_data(bmi270TypeDef *sensor);
bmi270_StatusTypeDef bmi270_Init(bmi270TypeDef *sensor);



