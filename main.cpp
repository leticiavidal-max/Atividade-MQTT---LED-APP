#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include "internet.h"
#include <ezTime.h>

#define pinLed 2

const char *mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char *mqtt_client_id = "senai134_esp_leticia";
const char *mqtt_topic_sub = "senai134/led/pub";
const char *mqtt_topic_pub = "senai134/vai/pub";

void conectaMqtt();
void retornoMqtt(char *topic, byte *payload, unsigned int lenght);

WiFiClient espClient;
PubSubClient client(espClient);

Timezone sp;

String mes;
String dia;
String hora;
String ano;

bool estadoLed = false;

void setup()
{
    Serial.begin(115200);
    Serial.setTimeout(5000);

    conexaoWifi();

    waitForSync();

    client.setServer(mqtt_server, mqtt_port);
    client.setCallback(retornoMqtt);

    pinMode(pinLed, OUTPUT);
}

void loop()
{
    reconexaoWifi();

    client.loop();

    if (!client.connected())
    {
        conectaMqtt();
    }

    // //-------------------- Le da Serial -----------------------

    // if (Serial.available() > 0)
    // {
    //     String textoDigitado = Serial.readStringUntil('\n');
    //     textoDigitado.trim();

    //     if (textoDigitado.length() == 0)
    //     {
    //         Serial.println("Msg vazia");
    //         return;
    //     }

        // montar json
        // JsonDocument doc;
        // doc["disp"] = "Esp-leticia";
        // doc["msg"] = textoDigitado;

    //     sp.setLocation ("America/Sao_Paulo");

    //     mes = (sp.dateTime("m"));
    //     dia = (sp.dateTime("d"));
    //     ano = (sp.dateTime("Y"));
    //     hora = (sp.dateTime("H:i:s"));

    //     doc["D"] = dia;
    //     doc["M"] = mes;
    //     doc["A"] = ano;
    //     doc["H"] = hora;

    //     String stringJson;
    //     serializeJson(doc, stringJson);

    //     // pubica no mqtt
    //     client.publish(mqtt_topic_pub, stringJson.c_str());

    //     Serial.print("Enviado: ");
    //     Serial.println(stringJson);

    digitalWrite(pinLed, estadoLed);

     }

    void conectaMqtt()
    {
        while (!client.connected())
        {
            Serial.println("Conectando ao mqtt");
            if (client.connect(mqtt_client_id))
            {
                Serial.println("Conectado");
                client.subscribe(mqtt_topic_sub);
            }

            else
            {
                Serial.println("Falha ao se conectar");
                Serial.println(client.state());
                Serial.println("Tentando novamente");
                delay(5000);
            }
        }
    }

    void retornoMqtt(char *topic, byte *payload, unsigned int lenght)
    {

        Serial.print("Mensagem recebida em ");
        Serial.print(topic);
        Serial.print(": ");

        String msgRecebida = "";

        for (int i = 0; i < lenght; i++)
        {
            msgRecebida += (char)payload[i];
        }

        Serial.println(msgRecebida);

        // ------------------ interpretar o json -------------------------

        JsonDocument doc;

        DeserializationError erro = deserializeJson(doc, msgRecebida);

        if (erro)
        {
            Serial.print("Erro ao decodificar o JSON: ");
            Serial.println(erro.c_str());
            return;
        }

        // ------------------- acessar os campos json ----------------------

        const char *dispositivo = doc["disp"];
        int msg = doc["msg"];

        if (msg == 1)
        {
            estadoLed = !estadoLed;
            msg = 0;
        }

        Serial.println("Dados decodificados");
        Serial.print("Esp: ");
        //Serial.println(dispositivo);
        Serial.print("Mensagem: ");
        Serial.println(msg);
        Serial.println(estadoLed);
        // Serial.println(dia);
        // Serial.println(mes);
        // Serial.println(ano);
        // Serial.println(hora);
        Serial.println("---------------------------------------");

        // exercicio 23/11
    }
