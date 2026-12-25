import {numeric} from 'zigbee-herdsman-converters/lib/modernExtend';

export default {
    zigbeeModel: ['HOPPER-TOF-DEV-V2'],
    model: 'HOPPER-TOF-DEV-V2',
    vendor: 'mock3t',
    description: 'Capteur de niveau de granulés pour trémie',
    ota: true,
    async configure(device, coordinatorEndpoint) {
        // The firmware sends a report every five seconds, even for a steady level.
        await device.getEndpoint(1).bind('genAnalogInput', coordinatorEndpoint);
    },
    extend: [
        numeric({
            name: 'pellet_distance',
            label: 'Distance aux granulés',
            cluster: 'genAnalogInput',
            attribute: 'presentValue',
            scale: Math.floor,
            unit: 'mm',
            description: 'Distance moyenne des zones valides de la grille centrale 4 × 4. Une distance plus grande indique un niveau plus bas.',
            access: 'STATE_GET',
        }),
    ],
};
