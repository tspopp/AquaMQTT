#ifndef AQUAMQTT_MQTTTASK_H
#define AQUAMQTT_MQTTTASK_H

#include <MQTT.h>
#include <WiFiClient.h>

#include "SimpleKalmanFilter.h"
#include "config/Configuration.h"
#include "message/IMainMessage.h"
#include "message/MessageConstants.h"

namespace aquamqtt
{
class MQTTTask final
{
public:
    MQTTTask();

    ~MQTTTask();

    void spawn();

private:
    [[noreturn]] static void innerTask(void* pvParameters);

    void setup();

    void loop();

    void check_mqtt_connection();

    static void messageReceived(const String& topic, const String& payload);

    void updateMainStatus(bool triggerFullUpdate, message::ProtocolVersion& version);

    void updateMainTemperatures(const std::unique_ptr<message::IMainMessage>& message, bool triggerFullUpdate);

    void updateHMIStatus(bool triggerFullUpdate, message::ProtocolVersion& version);

    void updateEnergyStats(bool triggerFullUpdate, message::ProtocolVersion& version);

    void updateExtraStatus(bool triggerFullUpdate, message::ProtocolVersion& version);

    void updateErrorStatus(message::ProtocolVersion& version);

    void updateStats();

private:
    uint8_t       mTransferBuffer[message::HEATPUMP_MAX_FRAME_LENGTH];
    uint8_t       mTopicBuffer[config::MQTT_MAX_TOPIC_SIZE];
    uint8_t       mPayloadBuffer[config::MQTT_MAX_PAYLOAD_SIZE];
    unsigned long mLastStatsUpdate;
    unsigned long mLastFullUpdate;
    unsigned long mLastFilterUpdate;
    WiFiClient    mWiFiClient;
    MQTTClient    mMQTTClient;
    TaskHandle_t  mTaskHandle;
    bool          mPublishedDiscovery;

    uint8_t* mLastProcessedHMIMessage;
    uint8_t* mLastProcessedEnergyMessage;
    uint8_t* mLastProcessedMainMessage;
    uint8_t* mLastProcessedExtraMessage;

    SimpleKalmanFilter mEvaporatorLowerAirTempFilter;
    float              mEvaporatorLowerAirTempFiltered;
    SimpleKalmanFilter mEvaporatorUpperAirTempFilter;
    float              mEvaporatorUpperAirTempFiltered;
    SimpleKalmanFilter mAirTempFilter;
    float              mAirTempFiltered;
    SimpleKalmanFilter mHotWaterTempFilter;
    float              mHotWaterTempFiltered;
    SimpleKalmanFilter mCompressorTempFilter;
    float              mCompressorTempFiltered;
    SimpleKalmanFilter mHotWaterTempUpperFilter;
    float              mHotWaterTempUpperFiltered;
    SimpleKalmanFilter mHotWaterTempLowerFilter;
    float              mHotWaterTempLowerFiltered;

    // helper to avoid code duplication
    void publishFloat(const char* subtopic, const char* topic, float value, bool retained = false);

    void publishString(const char* subtopic, const char* topic, const char* value, bool retained = false);

    void publishi(const char* subtopic, const char* topic, int value, bool retained = false);

    void publishul(const char* subtopic, const char* topic, unsigned long value, bool retained = false);

    void publishul(
            const char*   subtopic_1,
            const char*   subtopic_2,
            const char*   topic,
            unsigned long value,
            bool          retained = false);

    void sendHomeassistantDiscovery();

    template <typename T>
    void publishDiscovery(
            uint16_t                           identifier,
            aquamqtt::message::ProtocolVersion protocolVersion,
            const char*                        haCategory,
            T                                  enumClass);

    void publishFiltered(
            const std::unique_ptr<aquamqtt::message::IMainMessage>& message,
            aquamqtt::message::MAIN_ATTR_FLOAT                      attribute,
            SimpleKalmanFilter&                                     filter,
            float&                                                  mFilteredValue,
            const char*                                             topic,
            bool                                                    fullUpdate);
};
}  // namespace aquamqtt

#endif  // AQUAMQTT_MQTTTASK_H
