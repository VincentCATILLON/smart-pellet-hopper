import {numeric} from 'zigbee-herdsman-converters/lib/modernExtend';

export default {
    zigbeeModel: ['HOPPER-TOF-DEV-V2'],
    model: 'HOPPER-TOF-DEV-V2',
    vendor: 'mock3t',
    description: 'Pellet hopper level sensor',
    ota: true,
    async configure(device, coordinatorEndpoint) {
        // The firmware sends a report every five seconds, even for a steady level.
        await device.getEndpoint(1).bind('genAnalogInput', coordinatorEndpoint);
    },
    extend: [
        numeric({
            name: 'pellet_distance',
            label: 'Distance to pellets',
            cluster: 'genAnalogInput',
            attribute: 'presentValue',
            scale: Math.floor,
            unit: 'mm',
            description: 'Average distance to the pellets across valid zones in the central 4 × 4 grid. A greater distance means a lower pellet level.',
            access: 'STATE_GET',
        }),
    ],
};
