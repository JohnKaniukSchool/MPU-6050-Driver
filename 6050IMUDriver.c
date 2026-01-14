#include <stdint.h>


//1. Initialization
    //-> WHO_AM_I Register(0x75) - Check the value from 
//2. Configuration
    //-> PWR_MGMT_1(0x6B) Register - Write to bitfield
    //-> SMPLRT_DIV(0x19) Register - Set Gyro output/sample rate
    //-> GYRO_CONFIG(0x1B) Register - Setting full scale range (Degrees/s) data = 0x00
    //-> ACCEL_CONFIG(0x1C) Register - Setting full scale range (g) data = 0x00



const int* MPU_Address = 0x000;


void mpu6050_init(void) {
    uint8_t check;
    uint8_t data;

    //Now we will read the WHOAMI Register address at 0x75
    HAL_I2C_MEM_READ(&hi2c1, MPU_Address, 0x75, 1, &check, 1, 1000);
    if(check == 0x68){
    //Next we must configure the Power management Register // all zeros (0x00) written to bitfields for sensor wakeup

    data = 0x00;
    HAL_I2C_MEM_WRITE(&hi2c1, MPU_Address, 0x6B, 1, &data, 1, 1000);

    
    //Next we have to set the Data output Rate or Sample Rate. 
    //This can be done by writing into “SMPLRT_DIV (0x19)” Register

    //This register specifies the divider from the gyroscope output 
    //rate used to generate the Sample Rate for the MPU6050.

    //Sample Rate = Gyroscope Output Rate / (1 + SMPLRT_DIV)
    //To get the sample rate of 1KHz, we will set the SMPLRT_DIV value to 7.

    //Set data rate to 1kHz by writing to SMPLRT_DIV Register

    data = 0x07;
    HAL_I2C_MEM_WRITE(&hi2c1, MPU_Address, 0x19, 1, &data, 1, 1000)

    // Set accelerometer configuration in ACCEL_CONFIG(0x1C) Register
    data = 0x00; // // XA_ST=0,YA_ST=0,ZA_ST=0, FS_SEL=0 -> <strong>±</strong> 2g
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &Data, 1, 1000);

    //Set gyroscopic configuration in GYRO_CONFIG(0X1B) Register
    data =0x00; // XG_ST=0,YG_ST=0,ZG_ST=0, FS_SEL=0 -> <strong>±</strong> 250 ̐/s
	HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR , GYRO_CONFIG_REG, 1, &Data, 1, 1000);

    //With these configured range values (0x00) our IMU has a full scale range of +-2g and 250(degrees/sec) 

    }

    

}

void readAccel(void){

    //Now we will read the data from the sensor and convert it into the respective formats. 
    //We will use get the acceleration values first

    //NOTE: Each register address equals 1 byte for the 2 hexadecimals (2 (hex) x 4 (bits/hex) stored)
    //They will be in either little or big endian so we have to convert and each axis has 2 registers to read 
    //since we get 16 bit reading

    //We will opt to read all 6 bytes at once and store the data in a REC_DATA buffer to allocate to a recorded variable.
    //We will read 6 bytes starting from the accel_XOUT_H (register address = 0x3B)

    uint8_t Rec_Data[6]; // unsigned 8 bit integer


    // Read 6 BYTES of data starting from ACCEL_XOUT_H (0x3B) register
	HAL_I2C_Mem_Read (&hi2c1, MPU6050_ADDR, 0x3B, 1, Rec_Data, 6, 1000);

    //Accel_XOUT_H (0x3B) Register stores the higher byte for the acceleration 
    //data in the X-axis and lower byte in next register ACCEL_XOUT_L (0x3C)

    //We now need to combine these two bytes into a 16 bit Integer
    //To do this we LSB left shift byte << or Left shift by 8 bits and OR Lower Register Bits

    //uint16_t ACCEL_OUT_X = ((ACCEL_XOUT_H << 8) | (ACCEL_XOUT_L) );
    Accel_X_RAW = (uint16_t)(Rec_Data[0] << 8 | Rec_Data[1]);
    Accel_Y_RAW = (int16_t)(Rec_Data[2] << 8 | Rec_Data[3]);
    Accel_Z_RAW = (int16_t)(Rec_Data[4] << 8 | Rec_Data[5]);

    //Since these accel values are RAW we need to convert them into proper 'g' format.
    //Full scale range of +-2g in the range diagram shows us that the sensitivity is 
    // 16384 LSB/g. So we need to divide raw by 16384.0

    Ax = (float)Accel_X_RAW/16384.0;
    Ay = (float)Accel_Y_RAW/16384.0;
    Az = (float)Accel_Y_RAW/16384.0;

}

void readGyro(void){
    //create a buffer or struct
    //HAL MEMRead at specific address, 6 bytes of data

    //each gyro axis reading is 16 bits long, each address holds 2 hex Chars so 8 bits, so each gyro axis reading is 2 registers
    //We need to convert to 16bit int so we have to cast it and do some bitwise operations.

    //The Bitwise operations will shift 8 bits into the new 16 bit number by shifting first 8 bits to the left and then OR'ing the 
    //2nd byte of data with the new 16 bit numbers first 8 bits

    uint8_t RecData[6];

    GyroXRAW = (int16_t)(RecData[0] << 8 | RecData[1]);
    GyroYRAW = (int16_t)(RecData[2] << 8 | RecData[3]);
    GyroZRAW = (int16_t)(RecData[4] << 8 | RecData[5]);

    gyroX = GyroXRAW
    gyroY = GyroYRAW
    gyroZ = GyroZRAW

}






