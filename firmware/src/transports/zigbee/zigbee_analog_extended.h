#pragma once
#include "Zigbee.h"
#include "ezbee/zcl/cluster/analog_input_desc.h"

class ZigbeeAnalogExtended : public ZigbeeAnalog {
public:
    using ZigbeeAnalog::ZigbeeAnalog;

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
