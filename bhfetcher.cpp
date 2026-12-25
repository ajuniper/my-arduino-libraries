#include <Arduino.h>
#include <my_secrets.h>
#include <mysyslog.h>
#ifdef ESP8266
#include <WiFiClientSecureBearSSL.h>
#include <ESP8266HTTPClient.h>
#define SECURE_CLIENT BearSSL::WiFiClientSecure
#else
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#define SECURE_CLIENT WiFiClientSecure
#endif
#include <ArduinoStreamParser.h>

// https://date.nager.at/Api/v3/IsTodayPublicHoliday/GB?countyCode=ENG
//const String bh_url = "https://date.nager.at/Api/v3/IsTodayPublicHoliday/" MY_COUNTRY "?countyCode=" MY_REGION;
//const String bh_url = "https://nagerholidays.com/api/v3/istodaypublicholiday/" MY_COUNTRY "?countyCode=" MY_REGION;
const String bh_url = "https://nagerholidays.com/api/v4/IotHolidays/" MY_COUNTRY "/IsToday/0";

// was it a BH today last time we checked?
static bool is_bh = false;

// go and read the forecast temperature
bool BHupdateToday()
{
    bool ret = false;
    is_bh = false;
    HTTPClient http;
    std::unique_ptr<SECURE_CLIENT>client(new SECURE_CLIENT);
    client->setInsecure();
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.begin(*client, bh_url);
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK)
    {
        // 200 response means is bh
        is_bh = true;
        ret = true;
        syslogf("Today is a public holiday");
    } else if (httpCode == HTTP_CODE_NO_CONTENT) {
        // 204 means not a bh
        ret = true;
    } else {
        syslogf("Failed to retrieve BH data, status %d url %s",httpCode,bh_url.c_str());
    }
    http.end();
    return ret;
}

bool BHtoday() {
    // return previously cached value
    return is_bh;
}

void BH_init() {
}
