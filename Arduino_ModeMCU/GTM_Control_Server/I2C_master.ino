/*
    GTM Hob Control

    Created on: May 30, 2021

    Author: Coskun ERGAN

    V1.0
*/
uint8_t Rx_Count = 0;
uint8_t Display_Buffer[6];

Character_t Display_A;
Character_t Display_B;
Character_t Display_C;
Character_t Display_D;

uint32_t SendKey = 0;
uint8_t KeyRetry = 0;

unsigned long DisplayTimePreviousMillis = 0;
unsigned long KeyTimePreviousMillis = 0;

#ifdef ESP32
#define D1   1
#define D2   2
#endif

#define KEY_TIME_TICK_MS  30
#define DISPLAY_TIME_TICK_MS  100
#define KEY_LIST_SIZE 32

uint8_t KeyListStart = 0;
uint8_t KeyListEnd = 0;
uint32_t KeyListBuffer[KEY_LIST_SIZE];
uint8_t KeyTimeListBuffer[KEY_LIST_SIZE];

/******************************************************/
bool KeyListPop(uint32_t *key, uint8_t *time)
{
    if(KeyListEnd - KeyListStart == 0)
    {
        return false;
    }
    *key = KeyListBuffer[KeyListStart];
    *time = KeyTimeListBuffer[KeyListStart];
    if(++KeyListStart >= KEY_LIST_SIZE)
    {
        KeyListStart = 0;
    }
    return true;
}
/******************************************************/
bool KeyListPush(uint32_t key, uint8_t time)
{
    KeyListBuffer[KeyListEnd] = key;
    KeyTimeListBuffer[KeyListEnd] = time;
    if(++KeyListEnd >= KEY_LIST_SIZE)
    {
        KeyListEnd = 0;
    }
    return true;
}
/******************************************************/
Character_t Char_Contert_Of_Display(uint8_t byte)
{
    for(uint8_t i = 0; i < sizeof(Display_Char_Table); i++)
    {
        if(Display_Char_Table[i] == byte)
        {
            return (Character_t)i;
        }
    }
}
/******************************************************/
char Asci_Contert_Of_Char(Character_t character)
{
    char result;
    switch(character)
    {
        case CHAR_0:
        case CHAR_1:
        case CHAR_2:
        case CHAR_3:
        case CHAR_4:
        case CHAR_5:
        case CHAR_6:
        case CHAR_7:
        case CHAR_8:
        case CHAR_9:
            result = '0' + character;
            break;
        case CHAR_A:
        case CHAR_B:
        case CHAR_C:
        case CHAR_D:
        case CHAR_E:
        case CHAR_F:
            result = 'A' + character - CHAR_A;
            break;
        case CHAR_MINUS:
            result = '-';
            break;
        case  CHAR_EQUAL:
            result = '=';
            break;
        case  CHAR_L:
            result = 'L';
            break;
        case  CHAR_o:
            result = 'o';
            break;
        case  CHAR_P:
            result = 'P';
            break;
        case  CHAR_R:
            result = 'R';
            break;
        case  CHAR_U:
            result = 'U';
            break;
        case  CHAR__:
            result = '_';
            break;
        case  CHAR_H:
            result = 'H';
            break;
        case  CHAR_BRIDGE:
            result = ']';
            break;
        case  CHAR_WARM:
            result = '#';
            break;
        case  CHAR_DUAL:
            result = 'd';
            break;
        default:
            result = ' ';
            break;
    }
    return result;
}
/******************************************************/
void Send_TouchKey(uint32_t keys)
{
    uint8_t buffer[4];
    Wire.beginTransmission(0x60);
    buffer[0] = keys;
    buffer[1] = keys >> 8;
    buffer[2] = keys >> 16;
    buffer[3] = keys >> 24;
    Wire.write(buffer, 4);
    Wire.endTransmission();  
}
/******************************************************/
void Get_Display(void)
{
    Serial.print("Display=");
    Rx_Count = 0;
    Wire.requestFrom(0x60, 6); 
}
/******************************************************/
void I2C_Key_Time(void)
{
    if(KeyRetry)
    {
        Send_TouchKey(SendKey);
        Serial.println("Send Key");
        if(--KeyRetry == 0)
        {
            KeyRetry = 0;
            SendKey = 0;
        }
        else if(KeyRetry == 3)
        {
            SendKey = 0;
        }
    }
    else
    {
        KeyListPop(&SendKey, &KeyRetry);
    }
}
/******************************************************/
void Send_PowerOn(void)
{
    KeyListPush(KEY_BITS(KEY_ON_OFF) | KEY_BITS(KEY_LONG), KEY_TIME_MS(300));
}
/******************************************************/
void Send_PowerOff(void)
{
    KeyListPush(KEY_BITS(KEY_ON_OFF), KEY_TIME_MS(150));
}
/******************************************************/
void Send_SelectZone(uint8_t sel)
{
    switch(sel)
    {
        case 1:
            KeyListPush(KEY_BITS(KEY_ZONE1), KEY_TIME_MS(150));
            break;
        case 2:
            KeyListPush(KEY_BITS(KEY_ZONE2), KEY_TIME_MS(150));
            break;
        case 3:
            KeyListPush(KEY_BITS(KEY_ZONE3), KEY_TIME_MS(150));
            break;
        case 4:
            KeyListPush(KEY_BITS(KEY_ZONE4), KEY_TIME_MS(150));
            break;
    }
}
/******************************************************/
void Send_Slider(uint8_t value)
{
    switch(value)
    {
        case 0:
            KeyListPush(KEY_BITS(KEY_SA0), KEY_TIME_MS(150));
            break;
        case 1:
            KeyListPush(KEY_BITS(KEY_SA1), KEY_TIME_MS(150));
            break;
        case 2:
            KeyListPush(KEY_BITS(KEY_SA1) | KEY_BITS(KEY_SA3), KEY_TIME_MS(150));
            break;
        case 3:
            KeyListPush(KEY_BITS(KEY_SA3), KEY_TIME_MS(150));
            break;
        case 4:
            KeyListPush(KEY_BITS(KEY_SA3) | KEY_BITS(KEY_SA5), KEY_TIME_MS(150));
            break;
        case 5:
            KeyListPush(KEY_BITS(KEY_SA5), KEY_TIME_MS(150));
            break;
        case 6:
            KeyListPush(KEY_BITS(KEY_SA5) | KEY_BITS(KEY_SA7), KEY_TIME_MS(150));
            break;
        case 7:
            KeyListPush(KEY_BITS(KEY_SA7), KEY_TIME_MS(150));
            break;
        case 8:
            KeyListPush(KEY_BITS(KEY_SA7) | KEY_BITS(KEY_SA9), KEY_TIME_MS(150));
            break;
        case 9:
            KeyListPush(KEY_BITS(KEY_SA9), KEY_TIME_MS(150));
            break;
        case 10:
            KeyListPush(KEY_BITS(KEY_BOOST), KEY_TIME_MS(150));
            break;
    }
}
/******************************************************/
void I2C_Procces(void)
{
    while(0 < Wire.available())
    {
        Display_Buffer[Rx_Count] = Wire.read();
        Serial.print("(");
        Serial.print(Asci_Contert_Of_Char(Char_Contert_Of_Display(Display_Buffer[Rx_Count])));
        Serial.print(")");
        Rx_Count++;
        if(Rx_Count >= 6)
        {
            Serial.println();   
        }
    }
    //----------------------
    unsigned long currentMillis = millis();
    if(currentMillis - KeyTimePreviousMillis >= KEY_TIME_TICK_MS)
    {
        KeyTimePreviousMillis = currentMillis;
        I2C_Key_Time();
    }
    if(currentMillis - DisplayTimePreviousMillis >= DISPLAY_TIME_TICK_MS)
    {
        DisplayTimePreviousMillis = currentMillis;
        Get_Display(); 
    }
    //----------------------
}
/******************************************************/
void I2C_Setup(void)
{
    Wire.begin(D1, D2); 
}
/******************************************************/
/******************************************************/
/******************************************************/
