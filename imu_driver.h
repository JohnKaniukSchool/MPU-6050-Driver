//Header file


//Addresses of the registers well be using so we can just reference them
//Structs of the information we'll be getting from the IMU: 
//Maybe we can add the BitMasks for Specific registers so the code is easier to read and understand


//I2C Read/Write Routines
//Either DMA or LL drivers

//Logic adressing the bitmasks in the header so we can just use the variables



//REGISTERS
//READ - WHOAMI Register (0x75)
//WRITE - Power management Register (0x6B) - DATA: All zeros (0x00) written to bitfields for sensor wakeup
//WRITE - SMPLRT_DIV Register (0x19)  - DATA: (0x07) Sample Rate = Gyroscope Output Rate / (1 + SMPLRT_DIV) 
//WRITE - ACCEL_CONFIG Register (0x1C) - DATA: (0x00) XA_ST=0,YA_ST=0,ZA_ST=0, FS_SEL=0 -> 2g
//WRITE - GYRO_CONFIG Register (0X1B) - DATA: (0x00) XG_ST=0,YG_ST=0,ZG_ST=0, FS_SEL=0 -> 250 ̐/s

 //With these configured range values (0x00) our IMU has a full scale range of +-2g and 250(degrees/sec) 

 //Using #define for zero overhaed;

#define WHO_AM_I_REG = 0x75;
#define POW_MANAGE_REG = 0x6B;
#define SAMPLE_RATE_REG = 0x19;
#define ACCEL_CONFIG_REG = 0x1C;
#define GYRO_CONFIG_REG = 0x1B;

#define POW_MANAGE_CONFIG_DATA = 0x00;
#define SAMPLE_RATE_CONFIG_DATA = 0x07;
#define ACCEL_CONFIG_DATA = 0x00; 
#define GYRO_CONFIG_DATA = 0x00;







//BITMASKS 