//*****************************************************************************
//
// exosite.h - Prototypes for the Exosite Cloud API
//
// Copyright (c) 2026 Exosite LLC.  All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:

//  * Redistributions of source code must retain the above copyright notice,
//    this list of conditions and the following disclaimer.
//  * Redistributions in binary form must reproduce the above copyright
//    notice, this list of conditions and the following disclaimer in the
//    documentation and/or other materials provided with the distribution.
//  * Neither the name of Exosite LLC nor the names of its contributors may
//    be used to endorse or promote products derived from this software
//    without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED "AS IS" AND WITH ALL FAULTS.
// NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT
// NOT LIMITED TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE. TI SHALL NOT, UNDER ANY
// CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL, OR CONSEQUENTIAL
// DAMAGES, FOR ANY REASON WHATSOEVER.
//
//*****************************************************************************

#ifndef Exosite_h
#define Exosite_h
#include <MQTT-TLS.h>

#define ACTIVATOR_VERSION   F("1.1.0")


#define EXOSITE_ROOT_CA_RSA_2048_PEM                                      \
"-----BEGIN CERTIFICATE-----\r\n"                                         \
"MIIDwDCCAqigAwIBAgIJAPoo0klmSCCrMA0GCSqGSIb3DQEBCwUAMGwxCzAJBgNV\r\n"    \
"BAYTAlVTMRIwEAYDVQQIDAlNaW5uZXNvdGExFDASBgNVBAcMC01pbm5lYXBvbGlz\r\n"    \
"MRAwDgYDVQQKDAdFeG9zaXRlMSEwHwYDVQQDDBhFeG9zaXRlIFJvb3QgQ0EgUlNB\r\n"    \
"IDIwNDgwIBcNMTgwNjEzMTkxMzE2WhgPMjA1ODA2MTMxOTEzMTZaMGwxCzAJBgNV\r\n"    \
"BAYTAlVTMRIwEAYDVQQIDAlNaW5uZXNvdGExFDASBgNVBAcMC01pbm5lYXBvbGlz\r\n"    \
"MRAwDgYDVQQKDAdFeG9zaXRlMSEwHwYDVQQDDBhFeG9zaXRlIFJvb3QgQ0EgUlNB\r\n"    \
"IDIwNDgwggEiMA0GCSqGSIb3DQEBAQUAA4IBDwAwggEKAoIBAQD1DuFFh2H62Pq1\r\n"    \
"ZrK5Um+NMzxbgEsq5QEancDaVLyax9tMLUiwWY0CLoZVaKEyNcEwAfMYlKmq0Pg3\r\n"    \
"/Vmd8HOwYp96fZlSQz8GomJ6108PhL2BXNCnuojswHwx5NehjapNQm/i95fWN9nh\r\n"    \
"yOapnDPDJkuQT/eZXbREGjQ895aZWeSUqWuZL16jqCul39yXxBbu9YzDoXyYcmwh\r\n"    \
"wDIlhm0OSRVlDqcN3kL+MIyKtT46rE6UmAMKWF3W2IXh87vA4o9l1x8R5bcrxM67\r\n"    \
"NWY3/HIVhvHtJIek6+r44Y9aidaY0gS3cKRRdTJTO80SoE28AXoW8T9gc5vM1slJ\r\n"    \
"VvJlH2bLAgMBAAGjYzBhMB0GA1UdDgQWBBSOY9zeGafaCx4hh1fezRJVwp0HpjAf\r\n"    \
"BgNVHSMEGDAWgBSOY9zeGafaCx4hh1fezRJVwp0HpjAPBgNVHRMBAf8EBTADAQH/\r\n"    \
"MA4GA1UdDwEB/wQEAwIBhjANBgkqhkiG9w0BAQsFAAOCAQEAl4/MNp1YtAGktQQl\r\n"    \
"P6gZb34R4aSAsWsBC7sqR7E2gr7TqwI9E8FQATef+RPQLMuYF46pB/+LbFEAOZid\r\n"    \
"lHFPWQDKzjAXM58Yx2JTdylq5Mn30gZn2zhvh0QQQO++9J9xXXSX1J9xHFJCSB7v\r\n"    \
"9dRH+bWKM9tgdrV6wHHNyWKygyQEofJ/iphMlgfD6+gWamFThrKNxZzbBL/eOVTl\r\n"    \
"VjApfwjnV3gtievr6T6ofujCcjf+HhdVeNlFyZkloNj+MiI0rUOwenLWAbAqiWMy\r\n"    \
"oIHddF0u1T3oWga4nDbqjgebMpQkkQbciVcjnvPAPq4tQkUpJg7IljzV1SIz62tV\r\n"    \
"+EkRKQ==\r\n"                                                            \
"-----END CERTIFICATE-----"

#define DIGICERT_TLS_RSA4096_ROOT_G5                                     \
"-----BEGIN CERTIFICATE-----\r\n"                                        \
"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\r\n"           \
"-----END CERTIFICATE-----"


//DEPRECATED_DO_NOT_USE
#define DIGICERT_GLOBAL_ROOT_CA_PEM                                     \
"-----BEGIN CERTIFICATE-----\r\n"                                       \
"MIIDrzCCApegAwIBAgIQCDvgVpBCRrGhdWrJWZHHSjANBgkqhkiG9w0BAQUFADBh\r\n"  \
"MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3\r\n"  \
"d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBD\r\n"  \
"QTAeFw0wNjExMTAwMDAwMDBaFw0zMTExMTAwMDAwMDBaMGExCzAJBgNVBAYTAlVT\r\n"  \
"MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j\r\n"  \
"b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IENBMIIBIjANBgkqhkiG\r\n"  \
"9w0BAQEFAAOCAQ8AMIIBCgKCAQEA4jvhEXLeqKTTo1eqUKKPC3eQyaKl7hLOllsB\r\n"  \
"CSDMAZOnTjC3U/dDxGkAV53ijSLdhwZAAIEJzs4bg7/fzTtxRuLWZscFs3YnFo97\r\n"  \
"nh6Vfe63SKMI2tavegw5BmV/Sl0fvBf4q77uKNd0f3p4mVmFaG5cIzJLv07A6Fpt\r\n"  \
"43C/dxC//AH2hdmoRBBYMql1GNXRor5H4idq9Joz+EkIYIvUX7Q6hL+hqkpMfT7P\r\n"  \
"T19sdl6gSzeRntwi5m3OFBqOasv+zbMUZBfHWymeMr/y7vrTC0LUq7dBMtoM1O/4\r\n"  \
"gdW7jVg/tRvoSSiicNoxBN33shbyTApOB6jtSj1etX+jkMOvJwIDAQABo2MwYTAO\r\n"  \
"BgNVHQ8BAf8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAdBgNVHQ4EFgQUA95QNVbR\r\n"  \
"TLtm8KPiGxvDl7I90VUwHwYDVR0jBBgwFoAUA95QNVbRTLtm8KPiGxvDl7I90VUw\r\n"  \
"DQYJKoZIhvcNAQEFBQADggEBAMucN6pIExIK+t1EnE9SsPTfrgT1eXkIoyQY/Esr\r\n"  \
"hMAtudXH/vTBH1jLuG2cenTnmCmrEbXjcKChzUyImZOMkXDiqw8cvpOp/2PV5Adg\r\n"  \
"06O/nVsJ8dWO41P0jmP6P6fbtGbfYmbW0W5BjfIttep3Sp+dWOIrWcBAI+0tKIJF\r\n"  \
"PnlUkiaY4IBIqDfv8NZ5YBberOgOzW6sRBc4L0na4UU+Krk2U886UAb3LujEV0ls\r\n"  \
"YSEY1QSteDwsOoBrp+uvFRTp2InBuThs4pFsiv9kuXclVzDAGySj4dzp30d8tbQk\r\n"  \
"CAUw7C29C79Fv1C5qfPrmAESrciIxpg0X40KPMbp1ZWVbd4=\r\n"                  \
"-----END CERTIFICATE-----"


// Toggle DEBUG (comment/un-comment):
#define EXOSITEDEBUG

#ifndef TOKEN_EEPROM_ADDRESS
  #define TOKEN_EEPROM_ADDRESS 0 //Takes Addresses 0 - 39 (dec)
#endif

class Exosite
{
  private:
    MQTT *client;
    const char *cert;
    char token[41];
    unsigned long timeout_time;
    unsigned long time_now;
    unsigned long timeout;
    bool fetchNVCIK();
    bool saveNVCIK();


  public:
    // Constructor
    Exosite(MQTT *client_ref);
    Exosite(MQTT *client_ref, const char *cert_pem);
    Exosite(MQTT *client_ref, char *token_ref);
    Exosite(MQTT *client_ref, char *token_ref, const char *cert_pem);

    bool connect();
    bool provision(const char *idString);
    bool publish(const char *topic, const char *payload);
    void checkForMessage();

    bool isProvisioned();
    bool isConnected();
    bool isToken(char *val);
    bool useAuth(char auth[41]);
    void clearAuth();
};

#endif
