#pragma once
#include "Zigbee.h"
#include "ezbee/zcl/cluster/analog_input_desc.h"

class ZigbeeAnalogExtended : public ZigbeeAnalog {
public:
    using ZigbeeAnalog::ZigbeeAnalog;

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
    uint16_t engineeringUnits = 0;
};
