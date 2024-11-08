#ifndef RFID_H
#define RFID_H

#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>


class RFID {
    public:
        int SS_PIN;
        int RST_PIN;
        int BTN_PIN;
        const char* ssid;
        const char* password;
        String Web_App_URL;
        String reg_Info;
        String atc_Info;
        String atc_Name;
        String atc_Date;
        String atc_Time_In;
        String atc_Time_Out;
        int readsuccess;
        char str[32] = "";
        String UID_Result;
        String modes;
        int lcdColumns;
        int lcdRows;
        MFRC522 mfrc522;
        LiquidCrystal_I2C lcd;
    public:
        RFID(int ssPin, int rstPin, int btnPin);
        void http_Req(String str_modes, String str_uid);
        String getValue(String data, char separator, int index);
        int getUID();
        void byteArray_to_string(byte array[], unsigned int len, char buffer[]);
        void RFIDBegin();
        void checkRFID();   
};

#endif
