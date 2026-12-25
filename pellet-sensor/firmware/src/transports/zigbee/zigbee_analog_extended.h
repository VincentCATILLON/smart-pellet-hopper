#pragma once
#include "Zigbee.h"
#include "ezbee/zcl/cluster/basic_desc.h"
#include "ezbee/zcl/cluster/analog_input_desc.h"

class ZigbeeAnalogExtended : public ZigbeeAnalog {
public:
    using ZigbeeAnalog::ZigbeeAnalog;

    bool setDeviceInfo(const char* version, uint32_t fileVersion, uint8_t hardware) {
        setHardwareVersion(hardware);
        if (fileVersion <= UINT8_MAX) setVersion(fileVersion);

        // Zigbee character strings have a one-byte length prefix.
        const size_t length = strlen(version);
        if (!length || length > sizeof(buildId) - 1) return false;
        buildId[0] = length;
        memcpy(buildId + 1, version, length);
        const char* months = "JanFebMarAprMayJunJulAugSepOctNovDec";
        const char monthName[] = {__DATE__[0], __DATE__[1], __DATE__[2], 0};
        const char* month = strstr(months, monthName);
        if (!month) return false;
        dateCode[0] = snprintf(dateCode + 1, sizeof(dateCode) - 1, "%.4s%02d%02d",
                               __DATE__ + 7, int(month - months) / 3 + 1, atoi(__DATE__ + 4));
        return setBasicAttribute(EZB_ZCL_ATTR_BASIC_SW_BUILD_ID_ID, buildId) &&
               setBasicAttribute(EZB_ZCL_ATTR_BASIC_DATE_CODE_ID, dateCode) &&
               setBasicAttribute(EZB_ZCL_ATTR_BASIC_POWER_SOURCE_ID, &powerSource);
    }

    bool reportAnalogInputToCoordinator() {
        ezb_zcl_report_attr_cmd_t report{};
        // Zigbee2MQTT receives reports on endpoint 1 of the coordinator (0x0000).
        ezb_address_set_short(&report.cmd_ctrl.dst_addr, 0x0000);
        report.cmd_ctrl.dst_ep = 1;
        report.cmd_ctrl.src_ep = getEndpoint();
        report.cmd_ctrl.cluster_id = EZB_ZCL_CLUSTER_ID_ANALOG_INPUT;
        report.cmd_ctrl.manuf_code = EZB_ZCL_STD_MANUF_CODE;
        report.cmd_ctrl.fc.direction = EZB_ZCL_CMD_DIRECTION_TO_CLI;
        report.payload.attr_id = EZB_ZCL_ATTR_ANALOG_INPUT_PRESENT_VALUE_ID;
        return reportClusterAttribute(&report);
    }

    bool setAnalogInputEngineeringUnits(uint16_t units) {
        engineeringUnits = units;
        return configureEpClusterAttr(
            "setAnalogInputEngineeringUnits",
            EZB_ZCL_CLUSTER_ID_ANALOG_INPUT,
            EZB_ZCL_CLUSTER_SERVER,
            EZB_ZCL_ATTR_ANALOG_INPUT_ENGINEERING_UNITS_ID,
            &engineeringUnits,
            ezb_zcl_analog_input_cluster_desc_add_attr
        );
    }
private:
    bool setBasicAttribute(uint16_t id, void* value) {
        return configureEpClusterAttr("setDeviceInfo", EZB_ZCL_CLUSTER_ID_BASIC,
                                      EZB_ZCL_CLUSTER_SERVER, id, value,
                                      ezb_zcl_basic_cluster_desc_add_attr);
    }

    char buildId[17]{};
    char dateCode[10]{};
    uint8_t powerSource = EZB_ZCL_BASIC_POWER_SOURCE_DC_SOURCE;
    uint16_t engineeringUnits = 0;
};
