#include "can_receiver.hpp"
#include "mqtt_client.hpp"

void CANTask(void*)
{
    uint16_t ppm;

    while(true)
    {
        if(CANReceiver::Read(ppm))
        {
            MQTTClient::PublishCO2(ppm);
        }
    }
}